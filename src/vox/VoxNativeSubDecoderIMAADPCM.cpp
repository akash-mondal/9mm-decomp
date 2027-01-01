// vox/VoxNativeSubDecoderIMAADPCM.cpp
// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "vox/VoxNativeSubDecoderIMAADPCM.h"
#include "vox/AudioSegments.h"
#include "game/AdpcmDecoder.h"
#include "vox/NativeChunks.h"
#include "vox/NativeSubDecoderIMAADPCMState.h"
#include "vox/StreamCursorInterface.h"
#include "vox/TransitionParams.h"
#include "functions.h"

namespace vox {

int VoxNativeSubDecoderIMAADPCM::Seek(unsigned int)
{
    return false;
}

NativeSubDecoderIMAADPCMState::NativeSubDecoderIMAADPCMState(NativePlaylistsManager *playlistsManager)
    : NativeSubDecoderState(playlistsManager)
{
}

int VoxNativeSubDecoderIMAADPCM::DecodeSegment(void *out, int size, SegmentState *segment)
{
    int samplesWanted = size / ((m_format.m_bitsPerSample >> 3) * m_format.m_channels);
    int channels = m_format.m_channels;
    int samplesLeft = samplesWanted;
    int buffer = segment->m_decodingBuffer;
    while (samplesLeft > 0) {
        if (segment->m_needsSeek) {
            SetDecodingBufferToSegmentPosition(segment);
            segment->m_needsSeek = false;
        }
        if (m_decodedPosition[buffer] == m_decodedSamples[buffer]) {
            m_decodedSamples[buffer] = DecodeBlock(m_decodingBuffers[buffer], segment);
            m_decodedPosition[buffer] = 0;
        }
        if (m_decodedSamples[buffer] == 0) {
            segment->m_state = SegmentState::STATE_STOPPING;
            break;
        }

        int samplesToEnd = segment->m_loopEnd + 1 - segment->m_samplePosition;
        int samples = m_decodedSamples[buffer] - m_decodedPosition[buffer];
        if (samples > samplesToEnd)
            samples = samplesToEnd;
        if (samples > samplesLeft)
            samples = samplesLeft;
        memcpy(static_cast<short *>(out) + (samplesWanted - samplesLeft) * channels,
               static_cast<short *>(m_decodingBuffers[buffer]) + m_decodedPosition[buffer] * channels, samples * channels * sizeof(short));
        samplesLeft -= samples;
        m_decodedPosition[buffer] += samples;
        segment->m_samplePosition += samples;
        if (segment->m_samplePosition > segment->m_loopEnd) {
            if (segment->m_loopCount >> 1 && segment->m_loopCount == segment->m_loopsLeft)
                segment->m_loopStart = (*m_segmentCues)[segment->m_segmentIndex][1];
            --segment->m_loopsLeft;
            if (segment->m_loopsLeft == 0) {
                if (segment->m_playToEnd == 1) {
                    std::vector<int, SAllocator<int> > &cues = (*m_segmentCues)[segment->m_segmentIndex];
                    segment->m_loopEnd = cues[cues.size() - 1];
                }
                if (segment->m_role == SegmentState::ROLE_CURRENT)
                    UpdateSegmentsStates();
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
    return (samplesWanted - samplesLeft) * (channels * (m_format.m_bitsPerSample >> 3));
}

int VoxNativeSubDecoderIMAADPCM::EmulateDecodeCurrentSegmentWithOffset(int size)
{
    int channels = m_format.m_channels;
    int samplesWanted = size / ((m_format.m_bitsPerSample >> 3) * m_format.m_channels);
    int samplesLeft = samplesWanted;
    int buffer = m_currentSegment.m_decodingBuffer;
    if (m_updateOffset > 0) {
        samplesLeft -= m_updateOffset;
        m_updateOffset = 0;
    }
    while (samplesLeft > 0) {
        if (m_currentSegment.m_needsSeek) {
            EmulateSetDecodingBufferToSegmentPosition(&m_currentSegment);
            m_currentSegment.m_needsSeek = false;
        }
        if (m_decodedPosition[buffer] == m_decodedSamples[buffer]) {
            m_decodedSamples[buffer] = EmulateDecodeBlock(&m_currentSegment);
            m_decodedPosition[buffer] = 0;
        }
        if (m_decodedSamples[buffer] == 0) {
            m_currentSegment.m_state = SegmentState::STATE_STOPPING;
            break;
        }

        int samplesToEnd = m_currentSegment.m_loopEnd + 1 - m_currentSegment.m_samplePosition;
        int samples = m_decodedSamples[buffer] - m_decodedPosition[buffer];
        if (samples > samplesToEnd)
            samples = samplesToEnd;
        if (samples > samplesLeft)
            samples = samplesLeft;
        samplesLeft -= samples;
        m_decodedPosition[buffer] += samples;
        m_currentSegment.m_samplePosition += samples;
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
    return (samplesWanted - samplesLeft) * (channels * (m_format.m_bitsPerSample >> 3));
}

int VoxNativeSubDecoderIMAADPCM::EmulateDecodeSegment(int size, SegmentState *segment)
{
    int samplesWanted = size / ((m_format.m_bitsPerSample >> 3) * m_format.m_channels);
    int channels = m_format.m_channels;
    int samplesLeft = samplesWanted;
    int buffer = segment->m_decodingBuffer;
    while (samplesLeft > 0) {
        if (segment->m_needsSeek) {
            EmulateSetDecodingBufferToSegmentPosition(segment);
            segment->m_needsSeek = false;
        }
        if (m_decodedPosition[buffer] == m_decodedSamples[buffer]) {
            m_decodedSamples[buffer] = EmulateDecodeBlock(segment);
            m_decodedPosition[buffer] = 0;
        }
        if (m_decodedSamples[buffer] == 0) {
            segment->m_state = SegmentState::STATE_STOPPING;
            break;
        }

        int samplesToEnd = segment->m_loopEnd + 1 - segment->m_samplePosition;
        int samples = m_decodedSamples[buffer] - m_decodedPosition[buffer];
        if (samples > samplesToEnd)
            samples = samplesToEnd;
        if (samples > samplesLeft)
            samples = samplesLeft;
        samplesLeft -= samples;
        m_decodedPosition[buffer] += samples;
        segment->m_samplePosition += samples;
        if (segment->m_samplePosition > segment->m_loopEnd) {
            if (segment->m_loopCount >> 1 && segment->m_loopCount == segment->m_loopsLeft)
                segment->m_loopStart = (*m_segmentCues)[segment->m_segmentIndex][1];
            --segment->m_loopsLeft;
            if (segment->m_loopsLeft == 0) {
                if (segment->m_playToEnd == 1) {
                    std::vector<int, SAllocator<int> > &cues = (*m_segmentCues)[segment->m_segmentIndex];
                    segment->m_loopEnd = cues[cues.size() - 1];
                }
                if (segment->m_role == SegmentState::ROLE_CURRENT)
                    UpdateSegmentsStates();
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
    return (samplesWanted - samplesLeft) * (channels * (m_format.m_bitsPerSample >> 3));
}

int VoxNativeSubDecoderIMAADPCM::DecodeCurrentSegmentWithOffset(void *out, int size)
{
    const int &channels = m_format.m_channels;
    int samplesWanted = size / ((m_format.m_bitsPerSample >> 3) * m_format.m_channels);
    int samplesLeft = samplesWanted;
    int buffer = m_currentSegment.m_decodingBuffer;
    if (m_updateOffset > 0) {
        memset(out, 0, m_updateOffset * channels * (m_format.m_bitsPerSample >> 3));
        samplesLeft -= m_updateOffset;
        m_updateOffset = 0;
    }
    while (samplesLeft > 0) {
        if (m_currentSegment.m_needsSeek) {
            SetDecodingBufferToSegmentPosition(&m_currentSegment);
            m_currentSegment.m_needsSeek = false;
        }
        if (m_decodedPosition[buffer] == m_decodedSamples[buffer]) {
            m_decodedSamples[buffer] = DecodeBlock(m_decodingBuffers[buffer], &m_currentSegment);
            m_decodedPosition[buffer] = 0;
        }
        if (m_decodedSamples[buffer] == 0) {
            m_currentSegment.m_state = SegmentState::STATE_STOPPING;
            break;
        }

        int samplesToEnd = m_currentSegment.m_loopEnd + 1 - m_currentSegment.m_samplePosition;
        int samples = m_decodedSamples[buffer] - m_decodedPosition[buffer];
        if (samples > samplesToEnd)
            samples = samplesToEnd;
        if (samples > samplesLeft)
            samples = samplesLeft;
        memcpy(static_cast<short *>(out) + (samplesWanted - samplesLeft) * channels,
               static_cast<short *>(m_decodingBuffers[buffer]) + m_decodedPosition[buffer] * channels, samples * channels * sizeof(short));
        samplesLeft -= samples;
        m_decodedPosition[buffer] += samples;
        m_currentSegment.m_samplePosition += samples;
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
    return (samplesWanted - samplesLeft) * (channels * (m_format.m_bitsPerSample >> 3));
}


NativeSubDecoderIMAADPCMState::~NativeSubDecoderIMAADPCMState()
{
}

VoxNativeSubDecoderIMAADPCM::VoxNativeSubDecoderIMAADPCM(StreamCursorInterface *stream, NativeChunks *chunks, States *states, AudioSegments *segments,
                                               std::vector<std::vector<int, SAllocator<int> >, SAllocator<std::vector<int, SAllocator<int> > > > *segmentCues,
                                               TransitionRules *transitionRules,
                                               std::vector<std::vector<TransitionParams, SAllocator<TransitionParams> >, SAllocator<std::vector<TransitionParams, SAllocator<TransitionParams> > > > *transitions,
                                               std::map<std::basic_string<char, std::char_traits<char>, SAllocator<char> >, int, StringCompare, SAllocator<std::pair<const std::basic_string<char, std::char_traits<char>, SAllocator<char> >, int> > > *stateNames,
                                               NativePlaylistsManager *playlistsManager)
    : VoxNativeSubDecoder(stream, chunks, states, segments, segmentCues, transitionRules, transitions, stateNames, playlistsManager),
      m_decodingBuffers(0),
      m_blockBuffer(0)
{
    m_format = chunks->m_format;
    int blockAlign = m_format.m_blockAlign;
    m_decodingBuffers = static_cast<void **>(VoxAlloc(3 * sizeof(void *)));
    m_blockBuffer = static_cast<unsigned char *>(VoxAlloc(static_cast<unsigned long>(blockAlign)));
    if (m_decodingBuffers && m_blockBuffer) {
        m_decodingBuffers[0] = VoxAlloc(static_cast<unsigned long>(blockAlign * 4));
        m_decodingBuffers[1] = VoxAlloc(static_cast<unsigned long>(blockAlign * 4));
        m_decodingBuffers[2] = VoxAlloc(static_cast<unsigned long>(blockAlign * 4));
        if (m_decodingBuffers[0] && m_decodingBuffers[1] && m_decodingBuffers[2]) {
            m_decodedSamples[0] = 0;
            m_decodedSamples[1] = 0;
            m_decodedSamples[2] = 0;
            m_decodedPosition[0] = 0;
            m_decodedPosition[1] = 0;
            m_decodedPosition[2] = 0;
            m_bufferUsed[0] = 0;
            m_bufferUsed[1] = 0;
            m_bufferUsed[2] = 0;

            int channels = m_format.m_channels;
            int sampleData = (blockAlign - channels * 4) * 2;
            if (sampleData % channels != 0)
                printf("[VOX W%d] Block size of adpcm is not compatible with %d channels, may cause seek issues\n", 3, channels);
            if (m_format.m_channels != 0) {
                m_samplesPerBlock = sampleData / m_format.m_channels + 1;
                if (m_format.m_channels <= 8)
                    return;
            }
        }
    }
    m_format.Reset();
}

VoxNativeSubDecoderIMAADPCM::~VoxNativeSubDecoderIMAADPCM()
{
    if (m_decodingBuffers) {
        if (m_decodingBuffers[0]) {
            VoxFree(m_decodingBuffers[0]);
            m_decodingBuffers[0] = 0;
        }
        if (m_decodingBuffers[1]) {
            VoxFree(m_decodingBuffers[1]);
            m_decodingBuffers[1] = 0;
        }
        if (m_decodingBuffers[2]) {
            VoxFree(m_decodingBuffers[2]);
            m_decodingBuffers[2] = 0;
        }
        VoxFree(m_decodingBuffers);
        m_decodingBuffers = 0;
    }
    if (m_blockBuffer) {
        VoxFree(m_blockBuffer);
        m_blockBuffer = 0;
    }
}

void VoxNativeSubDecoderIMAADPCM::GetState(NativeSubDecoderIMAADPCMState *state)
{
    VoxNativeSubDecoder::GetState(state);
    state->m_unk_144 = m_bufferUsed[0];
    state->m_unk_148 = m_bufferUsed[1];
    state->m_unk_14C = m_bufferUsed[2];
}

void VoxNativeSubDecoderIMAADPCM::SetState(NativeSubDecoderIMAADPCMState *state)
{
    VoxNativeSubDecoder::SetState(state);
    m_bufferUsed[0] = state->m_unk_144;
    m_bufferUsed[1] = state->m_unk_148;
    m_bufferUsed[2] = state->m_unk_14C;
    if (m_dyingSegment.m_state == SegmentState::STATE_LOOPING)
        m_dyingSegment.m_needsSeek = true;
    if (m_oldSegment.m_state == SegmentState::STATE_LOOPING)
        m_oldSegment.m_needsSeek = true;
    if (m_currentSegment.m_state == SegmentState::STATE_LOOPING)
        m_currentSegment.m_needsSeek = true;
}

void VoxNativeSubDecoderIMAADPCM::Reset()
{
    m_decodedSamples[0] = 0;
    m_decodedSamples[1] = 0;
    m_decodedSamples[2] = 0;
    m_decodedPosition[0] = 0;
    m_decodedPosition[1] = 0;
    m_decodedPosition[2] = 0;
    m_bufferUsed[0] = 0;
    m_bufferUsed[1] = 0;
    m_bufferUsed[2] = 0;
    VoxNativeSubDecoder::Reset();
}

int VoxNativeSubDecoderIMAADPCM::Seek(int samplePosition, SegmentState *segment)
{
    int sampleCount = m_audioSegments->m_segments[segment->m_segmentIndex].m_sampleCount;
    int buffer = segment->m_decodingBuffer;
    if (samplePosition < 0)
        samplePosition = segment->m_loopStart;
    if (samplePosition > sampleCount) {
        printf("[VOX W%d] %s\n", 4, "Decoder seek failed : position is outside stream");
        return -1;
    }

    int block = samplePosition / m_samplesPerBlock;
    segment->m_bytePosition = m_format.m_blockAlign * block;
    int result = m_streamCursorInterface->Seek(m_audioSegments->m_segments[segment->m_segmentIndex].m_offset + m_dataOffset + segment->m_bytePosition, 0);
    if (result == 0) {
        m_decodedPosition[buffer] = samplePosition - block * m_samplesPerBlock;
        segment->m_samplePosition = m_decodedPosition[buffer] + block * m_samplesPerBlock;
        m_decodedSamples[buffer] = DecodeBlock(m_decodingBuffers[buffer], segment);
    }
    return result;
}

void VoxNativeSubDecoderIMAADPCM::SetDecodingBufferToSegmentPosition(SegmentState *segment)
{
    int buffer = segment->m_decodingBuffer;
    unsigned int samplePosition = segment->m_samplePosition;
    unsigned int blockStart = samplePosition / m_samplesPerBlock * m_samplesPerBlock;
    segment->m_samplePosition = blockStart;
    segment->m_bytePosition = blockStart / m_samplesPerBlock * m_format.m_blockAlign;
    m_decodedSamples[buffer] = DecodeBlock(m_decodingBuffers[buffer], segment);
    m_decodedPosition[buffer] = samplePosition - segment->m_samplePosition;
    segment->m_samplePosition = samplePosition;
}

void VoxNativeSubDecoderIMAADPCM::ReleaseDecodingBuffer(int buffer)
{
    if (buffer >= 0) {
        m_bufferUsed[buffer] = 0;
        m_decodedSamples[buffer] = 0;
        m_decodedPosition[buffer] = 0;
    }
}

int VoxNativeSubDecoderIMAADPCM::GetDecodingBuffer()
{
    if (!m_bufferUsed[0]) {
        m_bufferUsed[0] = 1;
        return 0;
    }
    if (!m_bufferUsed[1]) {
        m_bufferUsed[1] = 1;
        return 1;
    }
    if (m_bufferUsed[2])
        return -1;
    m_bufferUsed[2] = 1;
    return 2;
}

int VoxNativeSubDecoderIMAADPCM::GetBytePositionFromSampleOffset(unsigned int sampleOffset)
{
    return sampleOffset / m_samplesPerBlock * m_format.m_blockAlign;
}

void VoxNativeSubDecoderIMAADPCM::EmulateSetDecodingBufferToSegmentPosition(SegmentState *segment)
{
    int buffer = segment->m_decodingBuffer;
    unsigned int samplePosition = segment->m_samplePosition;
    segment->m_samplePosition = samplePosition / m_samplesPerBlock * m_samplesPerBlock;
    m_decodedSamples[buffer] = EmulateDecodeBlock(segment);
    m_decodedPosition[buffer] = samplePosition - segment->m_samplePosition;
    segment->m_samplePosition = samplePosition;
}

int VoxNativeSubDecoderIMAADPCM::EmulateDecodeBlock(SegmentState *segment)
{
    int channels = m_format.m_channels;
    unsigned int sampleCount = m_audioSegments->m_segments[segment->m_segmentIndex].m_sampleCount;
    unsigned int bytesLeft = m_audioSegments->m_segments[segment->m_segmentIndex].m_size - segment->m_bytePosition;
    unsigned int bytes = m_format.m_blockAlign > bytesLeft ? bytesLeft : m_format.m_blockAlign;
    segment->m_bytePosition += bytes;

    int headerSize = channels * 4;
    int rest = headerSize - 1;
    int samples = static_cast<int>(bytes - headerSize + rest) / headerSize * 8 + 1;
    if (sampleCount < samples + segment->m_samplePosition)
        samples = sampleCount - segment->m_samplePosition;
    return samples;
}

int VoxNativeSubDecoderIMAADPCM::DecodeBlock(void *out, SegmentState *segment)
{
    int bytesRead;
    short channels = m_format.m_channels;
    unsigned int segmentSize = m_audioSegments->m_segments[segment->m_segmentIndex].m_size;
    unsigned int sampleCount = m_audioSegments->m_segments[segment->m_segmentIndex].m_sampleCount;
    int segmentOffset = m_audioSegments->m_segments[segment->m_segmentIndex].m_offset;
    int position = segmentOffset + segment->m_bytePosition + m_dataOffset;
    if (m_streamCursorInterface->Tell() != position)
        m_streamCursorInterface->Seek(position, 0);

    unsigned char *block = m_blockBuffer;
    int bytesToRead = m_format.m_blockAlign;
    if (bytesToRead > segmentSize - segment->m_bytePosition)
        bytesToRead = segmentSize - segment->m_bytePosition;
    bytesRead = m_streamCursorInterface->Read(block, bytesToRead);
    segment->m_bytePosition += bytesRead;

    AdpcmState *headers = reinterpret_cast<AdpcmState *>(block);
    m_adpcmStates[0] = headers[0];
    for (int i = 1; i < channels; ++i)
        m_adpcmStates[i] = headers[i];

    short *outputs[8];
    outputs[0] = static_cast<short *>(out);
    for (int i = 1; i < channels; ++i)
        outputs[i] = outputs[i - 1] + 1;
    for (int i = 0; i < channels; ++i) {
        *outputs[i] = m_adpcmStates[i].m_unk_0;
        outputs[i] += channels;
    }

    unsigned char *source = reinterpret_cast<unsigned char *>(&headers[channels]);
    int samples = 1;
    int offset = 0;
    int dataSize = bytesRead - channels * 4;
    while (offset < dataSize) {
        for (int i = 0; i < channels; ++i) {
            int code = (source[1] << 8) + (source[2] << 16) + source[0] + (source[3] << 24);
            AdpcmDecoder::DecodeAdpcm(code, &m_adpcmStates[i], outputs[i], channels, 8);
            outputs[i] += channels * 8;
            offset += 4;
            source += 4;
        }
        samples += 8;
    }

    if (sampleCount < samples + segment->m_samplePosition)
        samples = sampleCount - segment->m_samplePosition;
    return samples;
}

}
