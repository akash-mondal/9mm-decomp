// vox/VoxNativeSubDecoder.cpp
// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "vox/VoxNativeSubDecoder.h"
#include "vox/AudioSegments.h"
#include "vox/NativeChunks.h"
#include "vox/NativePlaylistsManager.h"
#include "vox/NativeSubDecoderState.h"
#include "vox/States.h"
#include "vox/StreamCursorInterface.h"
#include "vox/TransitionParams.h"
#include "vox/TransitionRules.h"
#include "functions.h"
#include "vox/VoxNew.h"

namespace vox {

namespace {
const int UNITY_GAIN = 0x40000000;
const int DEFAULT_DYING_FADE = 256;
}

int *VoxNativeSubDecoder::s_pMixingBuffer = 0;
int VoxNativeSubDecoder::s_nbMixingBufferBytes = 0;

int VoxNativeSubDecoder::Decode(void *out, int size)
{
    int frameSize = (m_format.m_bitsPerSample >> 3) * m_format.m_channels;
    int bytes = size - size % frameSize;
    if (m_nextUpdatePosition >= 0) {
        int position = m_currentSegment.m_samplePosition;
        if (m_nextUpdatePosition <= bytes / frameSize + position) {
            m_updateOffset = m_nextUpdatePosition - position;
            UpdateSegmentsStates();
        }
    }

    int decoded;
    if (m_activeSegmentCount > 1 || (m_activeSegmentCount == 1 && m_currentSegment.m_fadeSamplesLeft > 0)) {
        decoded = MixMultipleSegments(static_cast<short *>(out), bytes);
    } else if (m_activeSegmentCount == 1) {
        decoded = DecodeSegment(out, bytes, &m_currentSegment);
    }

    if (m_dyingSegment.m_state <= SegmentState::STATE_STOPPING)
        StopSegment(&m_dyingSegment);
    if (m_oldSegment.m_state <= SegmentState::STATE_STOPPING)
        StopSegment(&m_oldSegment);
    if (m_currentSegment.m_state <= SegmentState::STATE_STOPPING)
        StopSegment(&m_currentSegment);
    return decoded;
}

int VoxNativeSubDecoder::EmulateDecode(int size)
{
    short formatTag = m_format.m_formatTag;
    int frameSize = (m_format.m_bitsPerSample >> 3) * m_format.m_channels;
    int bytes = size - size % frameSize;
    if (m_nextUpdatePosition >= 0) {
        int position = m_currentSegment.m_samplePosition;
        if (m_nextUpdatePosition <= bytes / frameSize + position) {
            m_updateOffset = m_nextUpdatePosition - position;
            UpdateSegmentsStates();
        }
    }

    int decoded;
    if (m_activeSegmentCount == 1) {
        if (m_currentSegment.m_fadeSamplesLeft > 0)
            decoded = EmulateMixMultipleSegments(bytes);
        else
            decoded = EmulateDecodeSegment(bytes, &m_currentSegment);
    } else if (m_activeSegmentCount > 1) {
        decoded = EmulateMixMultipleSegments(bytes);
    }

    if (m_dyingSegment.m_state <= SegmentState::STATE_STOPPING)
        StopSegment(&m_dyingSegment);
    if (m_oldSegment.m_state <= SegmentState::STATE_STOPPING)
        StopSegment(&m_oldSegment);
    if (m_currentSegment.m_state <= SegmentState::STATE_STOPPING)
        StopSegment(&m_currentSegment);

    if (formatTag == NativeFormat::FORMAT_IMA_ADPCM || formatTag == NativeFormat::FORMAT_MS_ADPCM) {
        if (m_dyingSegment.m_state == SegmentState::STATE_LOOPING)
            m_dyingSegment.m_needsSeek = true;
        if (m_oldSegment.m_state == SegmentState::STATE_LOOPING)
            m_oldSegment.m_needsSeek = true;
        if (m_currentSegment.m_state == SegmentState::STATE_LOOPING)
            m_currentSegment.m_needsSeek = true;
    }
    return decoded;
}

void VoxNativeSubDecoder::SetState(int state)
{
    m_currentState = state;
    if (m_previousState >= 0) {
        m_currentRule = (*m_transitions)[m_previousState][state].m_ruleIndex;
        m_resetPlaylist = (*m_transitions)[m_previousState][m_currentState].m_resetPlaylist != 0;
    }
    m_currentPlaylist = m_states->m_playlists[m_currentState];
    if (m_currentRule >= 0)
        InterpretTransitionRule(m_currentRule);
    else if (m_previousState == -1)
        UpdateSegmentsStates();
}

void VoxNativeSubDecoder::InterpretTransitionRule(int index)
{
    if (!(m_transitionRules->m_rules[index].m_type != 0)) {
        UpdateSegmentsStates();
    } else {
        PlaylistElement *next = m_playlistsManager->PeekAtNextPlaylistElement(m_states->m_playlists[m_currentState]);
        if (next) {
            if (next->m_unk_8 == 1)
                m_nextUpdatePosition = (*m_segmentCues)[m_currentSegment.m_segmentIndex][2] - (*m_segmentCues)[next->m_unk_0][1];
            else
                m_nextUpdatePosition = (*m_segmentCues)[m_currentSegment.m_segmentIndex][2];
        } else {
            UpdateSegmentsStates();
        }
    }
}


inline bool VoxNativeSubDecoder::IsExtraSegmentNeeded(TransitionRule *rule)
{
    if (m_activeSegmentCount > 0) {
        if (rule)
            return rule->m_type != 0 || rule->m_fadeOutLength > 0.0f;
        return m_previousElement.m_unk_C == 1 || m_currentElement.m_unk_8 == 1;
    }
    return m_activeSegmentCount == 0;
}

void VoxNativeSubDecoder::UpdateSegmentsStates()
{
    int playlist = m_states->m_playlists[m_currentState];
    TransitionRule *rule = 0;
    if (m_currentState != m_previousState && m_previousState >= 0) {
        rule = &m_transitionRules->m_rules[m_currentRule];
        ApplyTransitionRule(rule);
    } else {
        PlaylistElement *element = m_playlistsManager->GetPlaylistElement(playlist, 0, -1);
        if (element)
            m_currentElement = *element;
        else
            m_currentElement.m_unk_0 = -1;
    }

    if (m_currentElement.m_unk_0 >= 0) {
        bool isExtraSegment = false;
        if (m_activeSegmentCount > 0) {
            if (!(rule == 0)) {
                if (rule->m_type != 0)
                    isExtraSegment = true;
                else if (rule->m_fadeOutLength > 0.0f)
                    isExtraSegment = true;
            } else {
                if (m_previousElement.m_unk_C == 1)
                    isExtraSegment = true;
                else if (m_currentElement.m_unk_8 == 1)
                    isExtraSegment = true;
            }
        } else if (m_activeSegmentCount == 0) {
            isExtraSegment = true;
        }
        if (isExtraSegment && m_activeSegmentCount <= 2)
            ++m_activeSegmentCount;

        if (m_activeSegmentCount > 2) {
            UpdateDyingSegmentState(rule);
            UpdateOldSegmentState(rule);
        } else if (m_activeSegmentCount == 2) {
            UpdateOldSegmentState(rule);
        }
        UpdateCurrentSegmentState(rule, isExtraSegment);

        if (m_currentSegment.m_samplePosition != 0)
            m_currentSegment.m_needsSeek = true;

        PlaylistElement *next;
        if (!(!(m_currentSegment.m_loopsLeft == 1 && (next = m_playlistsManager->PeekAtNextPlaylistElement(playlist)) != 0))) {
            if (next->m_unk_8 == 1)
                m_nextUpdatePosition = (*m_segmentCues)[m_currentSegment.m_segmentIndex][2] - (*m_segmentCues)[next->m_unk_0][1];
            else if (m_currentElement.m_unk_C == 1)
                m_nextUpdatePosition = (*m_segmentCues)[m_currentSegment.m_segmentIndex][2];
        } else {
            m_nextUpdatePosition = -1;
        }
    } else if (m_currentElement.m_unk_0 == -1) {
        UpdateCurrentSegmentState(rule, false);
    }

    m_olderState = m_previousState;
    m_previousState = m_currentState;
    m_olderPlaylist = m_previousPlaylist;
    m_previousPlaylist = m_currentPlaylist;
    m_olderElement = m_previousElement;
    m_previousElement = m_currentElement;
    m_previousRule = m_currentRule;
}

inline int VoxNativeSubDecoder::GetNextDyingSegmentLifeState()
{
    int lifeState = SegmentState::STATE_STOPPED;
    if (m_activeSegmentCount > 1) {
        if (m_previousElement.m_unk_4 == 1) {
            if (m_currentState != m_previousState && m_currentSegment.m_gain < m_oldSegment.m_gain)
                lifeState = SegmentState::STATE_STOPPING;
        } else if (m_previousElement.m_unk_8 == 1) {
            int position = m_currentSegment.m_samplePosition;
            if (position < (*m_segmentCues)[m_currentSegment.m_segmentIndex][1])
                lifeState = SegmentState::STATE_STOPPING;
        }
    }
    return lifeState;
}

void VoxNativeSubDecoder::ApplyTransitionRule(TransitionRule *rule)
{
    int lifeState = GetNextDyingSegmentLifeState();
    PlaylistElement *element;
    if (rule->m_playlistMode == 1) {
        if (lifeState == SegmentState::STATE_STOPPED) {
            m_playlistsManager->TransposePlaylistParameters(m_previousPlaylist, m_currentPlaylist);
        } else {
            if (m_previousPlaylist == m_olderPlaylist)
                m_playlistsManager->SetPlaylistToPreviousState(m_previousPlaylist);
            m_playlistsManager->TransposePlaylistParameters(m_olderPlaylist, m_currentPlaylist);
            SwapOldAndCurrentSegments();
        }
        element = m_playlistsManager->GetPlaylistElement(m_currentPlaylist, 1, -1);

        int fadeOutSamples = static_cast<int>(static_cast<float>(m_format.m_samplingRate) * rule->m_fadeOutLength);
        if (fadeOutSamples <= 0) {
            if (m_oldSegment.m_state > SegmentState::STATE_STOPPED) {
                m_oldSegment.m_state = 0;
                --m_activeSegmentCount;
            }
            if (m_dyingSegment.m_state > SegmentState::STATE_STOPPED) {
                m_dyingSegment.m_state = 0;
                --m_activeSegmentCount;
            }
        }
    } else {
        if (m_resetPlaylist) {
            m_playlistsManager->ResetPlaylist(m_currentPlaylist);
            m_resetPlaylist = false;
        }
        element = m_playlistsManager->GetPlaylistElement(m_currentPlaylist, 0, -1);
    }

    if (element) {
        m_currentElement = *element;
        m_currentElement.m_unk_4 = rule->m_playlistMode;
        m_currentElement.m_unk_8 = rule->m_entryPoint;
    } else {
        m_currentElement.m_unk_0 = -1;
    }
}

void VoxNativeSubDecoder::UpdateOldSegmentState(TransitionRule *rule)
{
    m_oldSegment = m_currentSegment;
    m_oldSegment.m_role = SegmentState::ROLE_OLD;

    bool isEnding = true;
    if (rule) {
        m_oldSegment.m_playToEnd = rule->m_exitPoint;
        int previousFadeLength = m_oldSegment.m_fadeLength;
        float samplingRate = static_cast<float>(m_format.m_samplingRate);
        m_oldSegment.m_fadeLength = static_cast<int>(samplingRate * rule->m_fadeOutLength);
        if (m_oldSegment.m_fadeLength > 0) {
            int fadeDelay = static_cast<int>(samplingRate * rule->m_fadeOutDelay);
            std::vector<int, SAllocator<int> > cues = (*m_segmentCues)[m_oldSegment.m_segmentIndex];
            int cueCount = cues.size();
            int position;
            if (rule->m_type == 0) {
                m_oldSegment.m_fadeDelay = fadeDelay;
                position = m_oldSegment.m_samplePosition;
                isEnding = m_oldSegment.m_loopsLeft == 1;
            } else {
                switch (rule->m_type) {
                case 6:
                    position = (*m_segmentCues)[m_oldSegment.m_segmentIndex][2];
                    break;
                case 4:
                    position = m_oldSegment.m_samplePosition;
                    for (int i = 0; i < cueCount; ++i) {
                        if (cues[i] > static_cast<unsigned int>(position)) {
                            position = cues[i];
                            break;
                        }
                    }
                    break;
                case 5:
                    position = m_oldSegment.m_samplePosition;
                    for (int i = 3; i < cueCount; ++i) {
                        if (cues[i] > static_cast<unsigned int>(position)) {
                            position = cues[i];
                            break;
                        }
                    }
                    break;
                }
                m_oldSegment.m_fadeDelay = fadeDelay - m_oldSegment.m_samplePosition + position;
                isEnding = true;
            }

            if (m_oldSegment.m_fadeDelay < 0) {
                m_oldSegment.m_fadeLength += m_oldSegment.m_fadeDelay;
                m_oldSegment.m_fadeDelay = 0;
                if (m_oldSegment.m_fadeLength < 0)
                    m_oldSegment.m_fadeLength = 0;
            }
            if (isEnding) {
                int end;
                if (rule->m_exitPoint == 1)
                    end = (*m_segmentCues)[m_oldSegment.m_segmentIndex][cueCount - 1];
                else
                    end = (*m_segmentCues)[m_oldSegment.m_segmentIndex][2];
                int samplesLeft = end - position + 1;
                if (samplesLeft < m_oldSegment.m_fadeLength)
                    m_oldSegment.m_fadeLength = samplesLeft;
            }
            m_oldSegment.m_fadeSamplesLeft = m_oldSegment.m_fadeLength;
            if (previousFadeLength > 0)
                m_oldSegment.m_gain = m_currentSegment.m_gain;
            else
                m_oldSegment.m_gain = UNITY_GAIN;
            m_oldSegment.m_gainStep = -m_oldSegment.m_gain / m_oldSegment.m_fadeLength;
        } else {
            m_oldSegment.m_fadeDelay = 0;
            m_oldSegment.m_fadeLength = 0;
            m_oldSegment.m_fadeSamplesLeft = 0;
            m_oldSegment.m_gainStep = 0;
            m_oldSegment.m_gain = 0;
        }
    } else {
        m_oldSegment.m_fadeDelay = 0;
        m_oldSegment.m_fadeLength = 0;
        m_oldSegment.m_fadeSamplesLeft = 0;
        m_oldSegment.m_gainStep = 0;
        m_oldSegment.m_gain = 0;
    }

    if (isEnding) {
        m_oldSegment.m_state = SegmentState::STATE_ENDING;
        m_oldSegment.m_loopCount = 1;
        m_oldSegment.m_loopsLeft = 1;
    }
}

void VoxNativeSubDecoder::UpdateCurrentSegmentState(TransitionRule *rule, bool isExtraSegment)
{
    int segment = m_currentElement.m_unk_0;
    if (segment == -1) {
        m_currentSegment.m_loopCount = 1;
        m_currentSegment.m_loopsLeft = 1;
        m_currentSegment.m_state = SegmentState::STATE_ENDING;
        m_nextUpdatePosition = -1;
    } else {
        if (m_currentElement.m_unk_4 == 1) {
            m_currentSegment.m_segmentIndex = segment;
            m_currentSegment.m_bytePosition = GetBytePositionFromSampleOffset(m_currentSegment.m_samplePosition);
        } else {
            int startCue = m_currentElement.m_unk_8 != 1;
            m_currentSegment.m_segmentIndex = segment;
            const int loopStart = (*m_segmentCues)[segment][startCue];
            m_currentSegment.m_loopStart = loopStart;
            m_currentSegment.m_loopEnd = (*m_segmentCues)[segment][2];
            m_currentSegment.m_loopCount = m_currentElement.m_unk_10;
            m_currentSegment.m_loopsLeft = m_currentElement.m_unk_10;
            m_currentSegment.m_playToEnd = m_currentElement.m_unk_C;
            if (m_updateOffset >= 0)
                m_currentSegment.m_samplePosition = loopStart;
            else
                m_currentSegment.m_samplePosition = -m_updateOffset;
            m_currentSegment.m_bytePosition = GetBytePositionFromSampleOffset(m_currentSegment.m_samplePosition);
            m_currentSegment.m_state = SegmentState::STATE_LOOPING;
        }
        if (isExtraSegment && (m_format.m_formatTag == NativeFormat::FORMAT_IMA_ADPCM || m_format.m_formatTag == NativeFormat::FORMAT_MS_ADPCM)) {
            m_currentSegment.m_decodingBuffer = GetDecodingBuffer();
            m_currentSegment.m_needsSeek = false;
        }
    }

    if (rule) {
        float samplingRate = static_cast<float>(m_format.m_samplingRate);
        int fadeStart = static_cast<int>(samplingRate * rule->m_fadeInStart);
        m_currentSegment.m_fadeLength = fadeStart;
        if (fadeStart > 0) {
            int position = 0;
            switch (rule->m_type) {
            case 0: {
                const float span = rule->m_fadeInEnd - rule->m_fadeInStart;
                m_currentSegment.m_fadeDelay = static_cast<int>(samplingRate * span);
                if (m_currentElement.m_unk_4 == 0) {
                    if (m_currentElement.m_unk_8 == 0)
                        position = (*m_segmentCues)[segment][1];
                } else {
                    position = m_currentSegment.m_samplePosition;
                }
                break;
            }
            case 6:
                if (m_currentElement.m_unk_4 == 0) {
                    int loopStart = (*m_segmentCues)[segment][1];
                    int fadeDelay = static_cast<int>(samplingRate * rule->m_fadeInEnd);
                    if (m_currentElement.m_unk_8 == 1) {
                        fadeDelay = fadeDelay + loopStart - fadeStart;
                    } else {
                        fadeDelay = fadeDelay - fadeStart;
                        position = loopStart;
                    }
                    m_currentSegment.m_fadeDelay = fadeDelay + m_updateOffset;
                }
                break;
            }

            if (m_currentSegment.m_fadeDelay < 0) {
                m_currentSegment.m_fadeLength += m_currentSegment.m_fadeDelay;
                m_currentSegment.m_fadeDelay = 0;
                if (m_currentSegment.m_fadeLength < 0)
                    m_currentSegment.m_fadeLength = 0;
            }
            if (m_currentSegment.m_loopsLeft == 1) {
                std::vector<int, SAllocator<int> > cues = (*m_segmentCues)[m_currentSegment.m_segmentIndex];
                int cueCount = cues.size();
                int end;
                if (rule->m_exitPoint == 1)
                    end = (*m_segmentCues)[m_currentSegment.m_segmentIndex][cueCount - 1];
                else
                    end = (*m_segmentCues)[m_currentSegment.m_segmentIndex][2];
                int samplesLeft = end - position + 1;
                if (samplesLeft < m_currentSegment.m_fadeLength)
                    m_currentSegment.m_fadeLength = samplesLeft;
            }
            m_currentSegment.m_fadeSamplesLeft = m_currentSegment.m_fadeLength;
            m_currentSegment.m_gainStep = UNITY_GAIN / m_currentSegment.m_fadeLength;
            m_currentSegment.m_gain = 0;
        } else {
            m_currentSegment.m_fadeDelay = 0;
            m_currentSegment.m_fadeLength = 0;
            m_currentSegment.m_fadeSamplesLeft = 0;
            m_currentSegment.m_gainStep = 0;
            m_currentSegment.m_gain = 0;
        }
    } else {
        m_currentSegment.m_fadeDelay = 0;
        m_currentSegment.m_fadeLength = 0;
        m_currentSegment.m_fadeSamplesLeft = 0;
        m_currentSegment.m_gainStep = 0;
        m_currentSegment.m_gain = 0;
    }
}

NativeSubDecoderState::NativeSubDecoderState(NativePlaylistsManager *playlistsManager)
{
    m_nativePlaylistsManager = new (static_cast<VoxMemHint>(0), _VoxNewTag()) NativePlaylistsManager(*playlistsManager);
}

NativeSubDecoderState::~NativeSubDecoderState()
{
    if (m_nativePlaylistsManager) {
        m_nativePlaylistsManager->~NativePlaylistsManager();
        VoxFree(m_nativePlaylistsManager);
        m_nativePlaylistsManager = 0;
    }
}

VoxNativeSubDecoder::VoxNativeSubDecoder(StreamCursorInterface *stream, NativeChunks *chunks, States *states, AudioSegments *segments,
                                         std::vector<std::vector<int, SAllocator<int> >, SAllocator<std::vector<int, SAllocator<int> > > > *segmentCues,
                                         TransitionRules *transitionRules,
                                         std::vector<std::vector<TransitionParams, SAllocator<TransitionParams> >, SAllocator<std::vector<TransitionParams, SAllocator<TransitionParams> > > > *transitions,
                                         std::map<std::basic_string<char, std::char_traits<char>, SAllocator<char> >, int, StringCompare, SAllocator<std::pair<const std::basic_string<char, std::char_traits<char>, SAllocator<char> >, int> > > *stateNames,
                                         NativePlaylistsManager *playlistsManager)
    : m_streamCursorInterface(stream),
      m_audioSegments(segments),
      m_transitionRules(transitionRules),
      m_states(states),
      m_transitions(transitions),
      m_stateNames(stateNames),
      m_segmentCues(segmentCues),
      m_playlistsManager(playlistsManager),
      m_olderState(-1),
      m_previousState(-1),
      m_currentState(-1),
      m_olderPlaylist(-1),
      m_previousPlaylist(-1),
      m_currentPlaylist(-1),
      m_resetPlaylist(true),
      m_previousRule(-1),
      m_currentRule(-1),
      m_activeSegmentCount(0),
      m_nextUpdatePosition(-1),
      m_updateOffset(0),
      m_hasData(true)
{
    m_currentSegment.m_segmentIndex = -1;
    m_currentSegment.m_role = SegmentState::ROLE_CURRENT;
    m_currentSegment.m_bytePosition = 0;
    m_oldSegment.m_segmentIndex = -1;
    m_oldSegment.m_role = SegmentState::ROLE_OLD;
    m_oldSegment.m_bytePosition = 0;
    m_dyingSegment.m_segmentIndex = -1;
    m_dyingSegment.m_role = SegmentState::ROLE_DYING;
    m_dyingSegment.m_bytePosition = 0;
    m_format = chunks->m_format;
    m_dataOffset = chunks->m_dataOffset;
}

int VoxNativeSubDecoder::MixMultipleSegments(short *out, int size)
{
    short channels = m_format.m_channels;
    short bitsPerSample = m_format.m_bitsPerSample;
    int mixingBytes = size * 2;
    if (mixingBytes > s_nbMixingBufferBytes) {
        if (s_pMixingBuffer)
            VoxFree(s_pMixingBuffer);
        s_pMixingBuffer = static_cast<int *>(VoxAlloc(static_cast<unsigned long>(mixingBytes)));
        if (s_pMixingBuffer) {
            s_nbMixingBufferBytes = mixingBytes;
        } else {
            s_nbMixingBufferBytes = 0;
            m_dyingSegment.m_state = SegmentState::STATE_STOPPING;
            m_oldSegment.m_state = SegmentState::STATE_STOPPING;
            m_currentSegment.m_state = SegmentState::STATE_STOPPING;
            return 0;
        }
    }
    memset(s_pMixingBuffer, 0, s_nbMixingBufferBytes);

    int longest = 0;
    if (m_dyingSegment.m_state > SegmentState::STATE_STOPPED) {
        int decoded = DecodeSegment(out, size, &m_dyingSegment);
        MixSegmentInBuffer(out, decoded, &m_dyingSegment);
        longest = decoded;
    }
    if (m_oldSegment.m_state > SegmentState::STATE_STOPPED) {
        int decoded = DecodeSegment(out, size, &m_oldSegment);
        longest = longest < decoded ? decoded : longest;
        MixSegmentInBuffer(out, decoded, &m_oldSegment);
    }
    int decoded = DecodeCurrentSegmentWithOffset(out, size);
    MixSegmentInBuffer(out, decoded, &m_currentSegment);

    int *mix = s_pMixingBuffer;
    int sampleCount = size / ((bitsPerSample >> 3) * channels) * m_format.m_channels;
    for (int i = 0; i < sampleCount; ++i) {
        int sample = mix[i];
        if (static_cast<unsigned int>(sample + 0x8000) > 0xFFFF)
            out[i] = sample < 0 ? -32768 : 32767;
        else
            out[i] = sample;
    }
    return decoded >= longest ? decoded : longest;
}

void VoxNativeSubDecoder::Reset()
{
    int playlistCount = m_playlistsManager->GetNbPlaylists();
    for (int i = 0; i < playlistCount; ++i)
        m_playlistsManager->ResetPlaylist(i);

    m_hasData = true;
    m_activeSegmentCount = 0;
    m_nextUpdatePosition = -1;
    m_updateOffset = 0;
    m_previousRule = -1;
    m_currentRule = -1;
    m_olderPlaylist = -1;
    m_previousPlaylist = -1;
    m_currentPlaylist = -1;
    m_resetPlaylist = true;
    m_olderState = -1;
    m_previousState = -1;
    m_currentState = -1;
    m_currentSegment.m_segmentIndex = -1;
    m_currentSegment.m_role = SegmentState::ROLE_CURRENT;
    m_currentSegment.m_bytePosition = 0;
    m_oldSegment.m_segmentIndex = -1;
    m_oldSegment.m_role = SegmentState::ROLE_OLD;
    m_oldSegment.m_bytePosition = 0;
    m_dyingSegment.m_segmentIndex = -1;
    m_dyingSegment.m_role = SegmentState::ROLE_DYING;
    m_dyingSegment.m_bytePosition = 0;
    m_olderElement.Reset();
    m_previousElement.Reset();
    m_currentElement.Reset();
}

void VoxNativeSubDecoder::GetState(NativeSubDecoderState *state)
{
    state->m_nativePlaylistsManager->SetState(*m_playlistsManager);
    state->m_unk_8 = m_olderState;
    state->m_unk_C = m_previousState;
    state->m_unk_10 = m_currentState;
    state->m_unk_14 = m_olderPlaylist;
    state->m_unk_18 = m_previousPlaylist;
    state->m_unk_1C = m_currentPlaylist;
    state->m_unk_20 = m_resetPlaylist;
    state->m_unk_24 = m_olderElement;
    state->m_unk_38 = m_previousElement;
    state->m_unk_4C = m_currentElement;
    state->m_unk_60 = m_previousRule;
    state->m_unk_64 = m_currentRule;
    state->m_unk_68 = m_activeSegmentCount;
    state->m_dyingSegment = m_dyingSegment;
    state->m_oldSegment = m_oldSegment;
    state->m_currentSegment = m_currentSegment;
    state->m_unk_138 = m_nextUpdatePosition;
    state->m_unk_13C = m_updateOffset;
    state->m_unk_140 = m_hasData;
}

void VoxNativeSubDecoder::SetState(NativeSubDecoderState *state)
{
    m_playlistsManager->SetState(*state->m_nativePlaylistsManager);
    m_olderState = state->m_unk_8;
    m_previousState = state->m_unk_C;
    m_currentState = state->m_unk_10;
    m_olderPlaylist = state->m_unk_14;
    m_previousPlaylist = state->m_unk_18;
    m_currentPlaylist = state->m_unk_1C;
    m_resetPlaylist = state->m_unk_20;
    m_olderElement = state->m_unk_24;
    m_previousElement = state->m_unk_38;
    m_currentElement = state->m_unk_4C;
    m_previousRule = state->m_unk_60;
    m_currentRule = state->m_unk_64;
    m_activeSegmentCount = state->m_unk_68;
    m_dyingSegment = state->m_dyingSegment;
    m_oldSegment = state->m_oldSegment;
    m_currentSegment = state->m_currentSegment;
    m_nextUpdatePosition = state->m_unk_138;
    m_updateOffset = state->m_unk_13C;
    m_hasData = state->m_unk_140;
}

void VoxNativeSubDecoder::Clean() throw()
{
    if (s_pMixingBuffer) {
        VoxFree(s_pMixingBuffer);
        s_pMixingBuffer = 0;
        s_nbMixingBufferBytes = 0;
    }
}

void VoxNativeSubDecoder::UpdateDyingSegmentState(TransitionRule *rule)
{
    m_dyingSegment = m_oldSegment;
    m_dyingSegment.m_role = SegmentState::ROLE_DYING;
    m_dyingSegment.m_state = SegmentState::STATE_ENDING;

    std::vector<int, SAllocator<int> > cues = (*m_segmentCues)[m_dyingSegment.m_segmentIndex];
    int cueCount = cues.size();
    int fadeLength;
    if (m_oldSegment.m_fadeLength == 0) {
        m_dyingSegment.m_gain = UNITY_GAIN;
        fadeLength = DEFAULT_DYING_FADE;
    } else {
        fadeLength = m_dyingSegment.m_fadeSamplesLeft;
    }
    if (rule)
        fadeLength = static_cast<int>(static_cast<float>(m_format.m_samplingRate) * rule->m_fadeOutLength);

    int end;
    if (m_dyingSegment.m_playToEnd == 1)
        end = (*m_segmentCues)[m_oldSegment.m_segmentIndex][cueCount - 1];
    else
        end = (*m_segmentCues)[m_oldSegment.m_segmentIndex][2];
    int samplesLeft = end - m_dyingSegment.m_samplePosition + 1;
    if (samplesLeft < fadeLength)
        fadeLength = samplesLeft;
    m_dyingSegment.m_fadeLength = fadeLength;
    m_dyingSegment.m_fadeSamplesLeft = fadeLength;
    if (fadeLength > 0)
        m_dyingSegment.m_gainStep = -m_dyingSegment.m_gain / fadeLength;
}

void VoxNativeSubDecoder::SwapOldAndCurrentSegments()
{
    SegmentState segment;
    segment = m_currentSegment;
    m_currentSegment = m_oldSegment;
    m_currentSegment.m_role = SegmentState::ROLE_CURRENT;
    m_oldSegment = segment;
    m_oldSegment.m_role = SegmentState::ROLE_OLD;
}

void VoxNativeSubDecoder::StopSegment(SegmentState *segment)
{
    if (m_format.m_formatTag == NativeFormat::FORMAT_IMA_ADPCM || m_format.m_formatTag == NativeFormat::FORMAT_MS_ADPCM)
        ReleaseDecodingBuffer(segment->m_decodingBuffer);
    if (segment->m_state == SegmentState::STATE_STOPPING)
        --m_activeSegmentCount;
    if (segment->m_role == SegmentState::ROLE_CURRENT)
        m_hasData = false;

    segment->m_segmentIndex = -1;
    segment->m_role = SegmentState::ROLE_NONE;
    segment->m_bytePosition = 0;
    segment->m_samplePosition = 0;
    segment->m_loopStart = 0;
    segment->m_loopEnd = 0;
    segment->m_loopCount = 1;
    segment->m_loopsLeft = 1;
    segment->m_playToEnd = 0;
    segment->m_state = SegmentState::STATE_STOPPED;
    segment->m_decodingBuffer = -1;
    segment->m_needsSeek = false;
    segment->m_fadeDelay = 0;
    segment->m_fadeLength = 0;
    segment->m_fadeSamplesLeft = 0;
    segment->m_gainStep = 0;
    segment->m_gain = 0;
}

void VoxNativeSubDecoder::MixSegmentInBuffer(short *samples, int size, SegmentState *segment)
{
    int *mix = s_pMixingBuffer;
    int channels = m_format.m_channels;
    int frames = size / ((m_format.m_bitsPerSample >> 3) * channels);
    int gain = segment->m_gain;
    int fadeLength = segment->m_fadeSamplesLeft;
    int gainStep = segment->m_gainStep;
    int delay = segment->m_fadeDelay;
    int delayLeft = delay - frames;
    segment->m_fadeDelay = delayLeft < 0 ? 0 : delayLeft;

    short *source = samples;
    if (delay > 0) {
        if (frames <= delay)
            delay = frames;
        int delaySamples = delay * channels;
        if (gainStep < 0) {
            for (int i = 0; i < delaySamples; ++i)
                *mix++ += *source++;
        } else {
            mix = s_pMixingBuffer + delaySamples;
            source = samples + delaySamples;
        }
        frames = frames - delay;
    }

    int fadeSamples = channels * fadeLength;
    int sampleCount = channels * frames;
    if (fadeLength > 0) {
        int fadedFrames = fadeLength;
        if (frames < fadeLength) {
            fadedFrames = frames;
            fadeSamples = sampleCount;
            if (segment->m_role == SegmentState::ROLE_DYING)
                gainStep = -gain / frames;
        }
        for (int i = 1; i <= fadeSamples; ++i) {
            *mix++ += ((gain >> 15) * *source++) >> 15;
            if (i % channels == 0)
                gain += gainStep;
        }
        int fadeLeft = segment->m_fadeSamplesLeft - fadedFrames;
        if (fadeLeft < 0)
            fadeLeft = 0;
        segment->m_fadeSamplesLeft = fadeLeft;
        segment->m_gain = gain;
    }

    if (segment->m_fadeSamplesLeft == 0) {
        segment->m_fadeDelay = 0;
        segment->m_fadeLength = 0;
        segment->m_fadeSamplesLeft = 0;
        segment->m_gainStep = 0;
        segment->m_gain = 0;
        if (gainStep < 0) {
            segment->m_state = SegmentState::STATE_STOPPING;
        } else {
            for (int i = fadeSamples + 1; i <= sampleCount; ++i)
                *mix++ += *source++;
        }
    }
    if (segment->m_role == SegmentState::ROLE_DYING)
        segment->m_state = SegmentState::STATE_STOPPING;
}

bool VoxNativeSubDecoder::HasData()
{
    return m_hasData;
}

TrackParams VoxNativeSubDecoder::GetTrackParams()
{
    TrackParams params;
    params.m_numChannels = m_format.m_channels;
    params.m_samplingRate = m_format.m_samplingRate;
    params.m_bitsPerSample = m_format.m_bitsPerSample;
    return params;
}

int VoxNativeSubDecoder::EmulateMixMultipleSegments(int size)
{
    int longest = 0;
    if (m_dyingSegment.m_state > SegmentState::STATE_STOPPED) {
        int decoded = EmulateDecodeSegment(size, &m_dyingSegment);
        EmulateMixSegmentInBuffer(decoded, &m_dyingSegment);
        longest = decoded;
    }
    if (m_oldSegment.m_state > SegmentState::STATE_STOPPED) {
        int decoded = EmulateDecodeSegment(size, &m_oldSegment);
        longest = longest < decoded ? decoded : longest;
        EmulateMixSegmentInBuffer(decoded, &m_oldSegment);
    }
    int decoded = EmulateDecodeCurrentSegmentWithOffset(size);
    EmulateMixSegmentInBuffer(decoded, &m_currentSegment);
    return decoded >= longest ? decoded : longest;
}

void VoxNativeSubDecoder::EmulateMixSegmentInBuffer(int size, SegmentState *segment)
{
    int gainStep = segment->m_gainStep;
    int gain = segment->m_gain;
    int fadeLength = segment->m_fadeSamplesLeft;
    int delay = segment->m_fadeDelay;
    int frames = size / ((m_format.m_bitsPerSample >> 3) * m_format.m_channels);
    int delayLeft = delay - frames;
    if (delayLeft < 0)
        delayLeft = 0;
    segment->m_fadeDelay = delayLeft;
    if (delay > 0) {
        if (frames <= delay)
            delay = frames;
        frames -= delay;
    }

    if (fadeLength > 0) {
        int fadedFrames = fadeLength;
        if (frames < fadeLength) {
            fadedFrames = frames;
            if (segment->m_role == SegmentState::ROLE_DYING)
                gainStep = -gain / frames;
        }
        int fadeLeft = segment->m_fadeSamplesLeft - fadedFrames;
        if (fadeLeft < 0)
            fadeLeft = 0;
        segment->m_fadeSamplesLeft = fadeLeft;
        segment->m_gain = gain + fadedFrames * gainStep;
    }

    if (segment->m_fadeSamplesLeft == 0) {
        segment->m_fadeDelay = 0;
        segment->m_fadeLength = 0;
        segment->m_fadeSamplesLeft = 0;
        segment->m_gainStep = 0;
        segment->m_gain = 0;
        if (gainStep < 0)
            segment->m_state = SegmentState::STATE_STOPPING;
    }
    if (segment->m_role == SegmentState::ROLE_DYING)
        segment->m_state = SegmentState::STATE_STOPPING;
}

}
