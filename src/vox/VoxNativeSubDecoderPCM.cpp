// vox/VoxNativeSubDecoderPCM.cpp
// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "vox/VoxNativeSubDecoderPCM.h"
#include "vox/AudioSegments.h"
#include "vox/NativeChunks.h"
#include "vox/NativeSubDecoderPCMState.h"
#include "vox/StreamCursorInterface.h"
#include "vox/TransitionParams.h"
#include "functions.h"

namespace vox {

int VoxNativeSubDecoderPCM::Seek(unsigned int)
{
    return false;
}

int VoxNativeSubDecoderPCM::GetDecodingBuffer()
{
    return -1;
}

void VoxNativeSubDecoderPCM::ReleaseDecodingBuffer(int)
{
}

void VoxNativeSubDecoderPCM::SetDecodingBufferToSegmentPosition(SegmentState *)
{
}

NativeSubDecoderPCMState::NativeSubDecoderPCMState(NativePlaylistsManager *playlistsManager)
    : NativeSubDecoderState(playlistsManager)
{
}

VoxNativeSubDecoderPCM::VoxNativeSubDecoderPCM(StreamCursorInterface *stream, NativeChunks *chunks, States *states, AudioSegments *segments,
                                               std::vector<std::vector<int, SAllocator<int> >, SAllocator<std::vector<int, SAllocator<int> > > > *segmentCues,
                                               TransitionRules *transitionRules,
                                               std::vector<std::vector<TransitionParams, SAllocator<TransitionParams> >, SAllocator<std::vector<TransitionParams, SAllocator<TransitionParams> > > > *transitions,
                                               std::map<std::basic_string<char, std::char_traits<char>, SAllocator<char> >, int, StringCompare, SAllocator<std::pair<const std::basic_string<char, std::char_traits<char>, SAllocator<char> >, int> > > *stateNames,
                                               NativePlaylistsManager *playlistsManager)
    : VoxNativeSubDecoder(stream, chunks, states, segments, segmentCues, transitionRules, transitions, stateNames, playlistsManager)
{
}

int VoxNativeSubDecoderPCM::DecodeSegment(void *out, int size, SegmentState *segment)
{
    unsigned int loopEnd = segment->m_loopEnd;
    int blockAlign = m_format.m_blockAlign;
    int segmentOffset = m_audioSegments->m_segments[segment->m_segmentIndex].m_offset;
    int position = segmentOffset + segment->m_bytePosition + m_dataOffset;
    if (m_streamCursorInterface->Tell() != position)
        m_streamCursorInterface->Seek(position, 0);

    unsigned int endPosition = (loopEnd + 1) * blockAlign;
    int decoded = 0;
    while (decoded < size) {
        int bytes;
        int bytePosition = segment->m_bytePosition;
        if (endPosition >= size - decoded + bytePosition) {
            bytes = m_streamCursorInterface->Read(static_cast<unsigned char *>(out) + decoded, size - decoded);
            segment->m_bytePosition += bytes;
        } else {
            bytes = m_streamCursorInterface->Read(static_cast<unsigned char *>(out) + decoded, endPosition - bytePosition);
            segment->m_bytePosition = endPosition;
        }
        if (bytes == 0) {
            segment->m_state = SegmentState::STATE_STOPPING;
            break;
        }
        decoded += bytes;
        segment->m_samplePosition = segment->m_bytePosition / static_cast<unsigned int>(blockAlign);
        if (segment->m_samplePosition > segment->m_loopEnd) {
            if (segment->m_loopCount >> 1 && segment->m_loopCount == segment->m_loopsLeft)
                segment->m_loopStart = (*m_segmentCues)[segment->m_segmentIndex][1];
            --segment->m_loopsLeft;
            if (segment->m_loopsLeft == 0) {
                if (segment->m_playToEnd == 1) {
                    std::vector<int, SAllocator<int> > &cues = (*m_segmentCues)[segment->m_segmentIndex];
                    const int last = cues[cues.size() - 1];
                    segment->m_loopEnd = last;
                    endPosition = (last + 1) * blockAlign;
                }
                if (segment->m_role == SegmentState::ROLE_CURRENT) {
                    UpdateSegmentsStates();
                    endPosition = (segment->m_loopEnd + 1) * blockAlign;
                }
            }
            if (segment->m_state == SegmentState::STATE_LOOPING) {
                if (segment->m_loopsLeft != 0)
                    Seek(-1, segment);
            } else if (segment->m_state == SegmentState::STATE_ENDING && segment->m_samplePosition > segment->m_loopEnd) {
                segment->m_state = SegmentState::STATE_STOPPING;
                break;
            }
        }
    }
    if (segment->m_role == SegmentState::ROLE_DYING)
        segment->m_state = SegmentState::STATE_STOPPING;
    return decoded;
}

int VoxNativeSubDecoderPCM::EmulateDecodeCurrentSegmentWithOffset(int size)
{
    int decoded = 0;
    unsigned int segmentOffset = m_audioSegments->m_segments[m_currentSegment.m_segmentIndex].m_offset;
    int blockAlign = m_format.m_blockAlign;
    unsigned int loopEnd = m_currentSegment.m_loopEnd;
    int dataOffset = m_dataOffset;
    if (m_updateOffset > 0) {
        decoded = m_updateOffset * blockAlign;
        m_updateOffset = 0;
    }
    int position = segmentOffset + m_currentSegment.m_bytePosition + dataOffset;
    if (m_streamCursorInterface->Tell() != position)
        m_streamCursorInterface->Seek(position, 0);

    unsigned int endPosition = (loopEnd + 1) * blockAlign;
    while (decoded < size) {
        int bytes;
        int bytePosition = m_currentSegment.m_bytePosition;
        if (endPosition >= size - decoded + bytePosition) {
            bytes = size - decoded;
            m_streamCursorInterface->Seek(bytes, 1);
            m_currentSegment.m_bytePosition += bytes;
        } else {
            bytes = endPosition - bytePosition;
            m_streamCursorInterface->Seek(bytes, 1);
            m_currentSegment.m_bytePosition = endPosition;
        }
        if (bytes == 0) {
            m_currentSegment.m_state = SegmentState::STATE_STOPPING;
            break;
        }
        decoded += bytes;
        m_currentSegment.m_samplePosition = m_currentSegment.m_bytePosition / static_cast<unsigned int>(blockAlign);
        if (m_currentSegment.m_samplePosition > m_currentSegment.m_loopEnd) {
            if (m_currentSegment.m_loopCount >> 1 && m_currentSegment.m_loopCount == m_currentSegment.m_loopsLeft)
                m_currentSegment.m_loopStart = (*m_segmentCues)[m_currentSegment.m_segmentIndex][1];
            --m_currentSegment.m_loopsLeft;
            if (m_currentSegment.m_loopsLeft == 0) {
                if (m_currentSegment.m_playToEnd == 1) {
                    std::vector<int, SAllocator<int> > &cues = (*m_segmentCues)[m_currentSegment.m_segmentIndex];
                    m_currentSegment.m_loopEnd = cues[cues.size() - 1];
                }
                UpdateSegmentsStates();
                endPosition = (m_currentSegment.m_loopEnd + 1) * blockAlign;
            }
            if (m_currentSegment.m_state == SegmentState::STATE_LOOPING) {
                if (m_currentSegment.m_loopsLeft != 0)
                    Seek(-1, &m_currentSegment);
            } else if (m_currentSegment.m_state == SegmentState::STATE_ENDING && m_currentSegment.m_samplePosition > m_currentSegment.m_loopEnd) {
                m_currentSegment.m_state = SegmentState::STATE_STOPPING;
                break;
            }
        }
    }
    return decoded;
}

int VoxNativeSubDecoderPCM::EmulateDecodeSegment(int size, SegmentState *segment)
{
    unsigned int loopEnd = segment->m_loopEnd;
    int blockAlign = m_format.m_blockAlign;
    int segmentOffset = m_audioSegments->m_segments[segment->m_segmentIndex].m_offset;
    int position = segmentOffset + segment->m_bytePosition + m_dataOffset;
    if (m_streamCursorInterface->Tell() != position)
        m_streamCursorInterface->Seek(position, 0);

    unsigned int endPosition = (loopEnd + 1) * blockAlign;
    int decoded = 0;
    while (decoded < size) {
        int bytes;
        int bytePosition = segment->m_bytePosition;
        if (endPosition >= size - decoded + bytePosition) {
            bytes = size - decoded;
            m_streamCursorInterface->Seek(bytes, 1);
            segment->m_bytePosition += bytes;
        } else {
            bytes = endPosition - bytePosition;
            m_streamCursorInterface->Seek(bytes, 1);
            segment->m_bytePosition = endPosition;
        }
        if (bytes == 0) {
            segment->m_state = SegmentState::STATE_STOPPING;
            break;
        }
        decoded += bytes;
        segment->m_samplePosition = segment->m_bytePosition / blockAlign;
        if (segment->m_samplePosition > segment->m_loopEnd) {
            if (segment->m_loopCount >> 1 && segment->m_loopCount == segment->m_loopsLeft)
                segment->m_loopStart = (*m_segmentCues)[segment->m_segmentIndex][1];
            --segment->m_loopsLeft;
            if (segment->m_loopsLeft == 0) {
                if (segment->m_playToEnd == 1) {
                    std::vector<int, SAllocator<int> > &cues = (*m_segmentCues)[segment->m_segmentIndex];
                    segment->m_loopEnd = cues[cues.size() - 1];
                    endPosition = (segment->m_loopEnd + 1) * blockAlign;
                }
                if (segment->m_role == SegmentState::ROLE_CURRENT) {
                    UpdateSegmentsStates();
                    endPosition = (segment->m_loopEnd + 1) * blockAlign;
                }
            }
            if (segment->m_state == SegmentState::STATE_LOOPING) {
                if (segment->m_loopsLeft != 0)
                    Seek(-1, segment);
            } else if (segment->m_state == SegmentState::STATE_ENDING && segment->m_samplePosition > segment->m_loopEnd) {
                segment->m_state = SegmentState::STATE_STOPPING;
                break;
            }
        }
    }
    if (segment->m_role == SegmentState::ROLE_DYING)
        segment->m_state = SegmentState::STATE_STOPPING;
    return decoded;
}

int VoxNativeSubDecoderPCM::DecodeCurrentSegmentWithOffset(void *out, int size)
{
    unsigned int dataOffset;
    int loopEnd;
    int blockAlign;
    int segmentOffset;
    segmentOffset = m_audioSegments->m_segments[m_currentSegment.m_segmentIndex].m_offset;
    blockAlign = m_format.m_blockAlign;
    loopEnd = m_currentSegment.m_loopEnd;
    dataOffset = m_dataOffset;
    int decoded = 0;
    if (m_updateOffset > 0) {
        decoded = m_updateOffset * blockAlign;
        memset(out, 0, decoded);
        m_updateOffset = 0;
    }
    int position = segmentOffset + m_currentSegment.m_bytePosition + dataOffset;
    if (m_streamCursorInterface->Tell() != position)
        m_streamCursorInterface->Seek(position, 0);

    unsigned int endPosition = (static_cast<unsigned int>(loopEnd) + 1) * blockAlign;
    while (decoded < size) {
        int bytes;
        int bytePosition = m_currentSegment.m_bytePosition;
        if (endPosition >= size - decoded + bytePosition) {
            bytes = m_streamCursorInterface->Read(static_cast<unsigned char *>(out) + decoded, size - decoded);
            m_currentSegment.m_bytePosition += bytes;
        } else {
            bytes = m_streamCursorInterface->Read(static_cast<unsigned char *>(out) + decoded, endPosition - bytePosition);
            m_currentSegment.m_bytePosition = endPosition;
        }
        if (bytes == 0) {
            m_currentSegment.m_state = SegmentState::STATE_STOPPING;
            break;
        }
        decoded += bytes;
        m_currentSegment.m_samplePosition = m_currentSegment.m_bytePosition / static_cast<unsigned int>(blockAlign);
        if (m_currentSegment.m_samplePosition > m_currentSegment.m_loopEnd) {
            if (m_currentSegment.m_loopCount >> 1 && m_currentSegment.m_loopCount == m_currentSegment.m_loopsLeft)
                m_currentSegment.m_loopStart = (*m_segmentCues)[m_currentSegment.m_segmentIndex][1];
            --m_currentSegment.m_loopsLeft;
            if (m_currentSegment.m_loopsLeft == 0) {
                if (m_currentSegment.m_playToEnd == 1) {
                    std::vector<int, SAllocator<int> > &cues = (*m_segmentCues)[m_currentSegment.m_segmentIndex];
                    m_currentSegment.m_loopEnd = cues[cues.size() - 1];
                }
                UpdateSegmentsStates();
                endPosition = (m_currentSegment.m_loopEnd + 1) * blockAlign;
            }
            if (m_currentSegment.m_state == SegmentState::STATE_LOOPING) {
                if (m_currentSegment.m_loopsLeft != 0)
                    Seek(-1, &m_currentSegment);
            } else if (m_currentSegment.m_state == SegmentState::STATE_ENDING && m_currentSegment.m_samplePosition > m_currentSegment.m_loopEnd) {
                m_currentSegment.m_state = SegmentState::STATE_STOPPING;
                break;
            }
        }
    }
    return decoded;
}

NativeSubDecoderPCMState::~NativeSubDecoderPCMState()
{
}

VoxNativeSubDecoderPCM::~VoxNativeSubDecoderPCM()
{
}

void VoxNativeSubDecoderPCM::GetState(NativeSubDecoderPCMState *state)
{
    VoxNativeSubDecoder::GetState(state);
}

void VoxNativeSubDecoderPCM::SetState(NativeSubDecoderPCMState *state)
{
    VoxNativeSubDecoder::SetState(state);
}

void VoxNativeSubDecoderPCM::Reset()
{
    VoxNativeSubDecoder::Reset();
}

int VoxNativeSubDecoderPCM::Seek(int samplePosition, SegmentState *segment)
{
    if (samplePosition < 0)
        samplePosition = segment->m_loopStart;
    int blockAlign = m_format.m_blockAlign;

    AudioSegment &audio = m_audioSegments->m_segments[segment->m_segmentIndex];
    if (samplePosition > static_cast<int>(audio.m_sampleCount)) {
        printf("[VOX W%d] %s\n", 4, "Decoder seek failed : position is outside stream");
        return -1;
    }

    int bytePosition = blockAlign * samplePosition;
    int result = m_streamCursorInterface->Seek(audio.m_offset + m_dataOffset + bytePosition, 0);
    if (result == 0) {
        segment->m_bytePosition = bytePosition;
        segment->m_samplePosition = samplePosition;
    }
    return result;
}

int VoxNativeSubDecoderPCM::GetBytePositionFromSampleOffset(unsigned int sampleOffset)
{
    return m_format.m_blockAlign * sampleOffset;
}

}
