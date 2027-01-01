// vox/VoxNativeSubDecoderMSADPCM.cpp
// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "vox/VoxNativeSubDecoderMSADPCM.h"
#include "vox/VoxMSWavSubDecoderMSADPCM.h"
#include "vox/AudioSegments.h"
#include "vox/FmtExtendedInfos.h"
#include "globals.h"
#include "vox/NativeChunks.h"
#include "vox/NativeSubDecoderMSADPCMState.h"
#include "vox/StreamCursorInterface.h"
#include "vox/WaveChunk.h"
#include "vox/TransitionParams.h"
#include "functions.h"

extern int k_0047c300[16];
extern int k_0047c340[16];

namespace vox {

namespace {

struct MSAdpcmState {
    unsigned char m_predictor; // +0x0
    short m_delta; // +0x2
    short m_sample1; // +0x4
    short m_sample2; // +0x6
};

const int MIN_DELTA = 16;

inline short ReadShort(const unsigned char *data)
{
    return data[0] | (data[1] << 8);
}

inline short ExpandNibble(const int *adaptation, MSAdpcmState &state, const short *coefficients, int nibble)
{
    int delta = state.m_delta;
    int prediction = (coefficients[0] * state.m_sample1 + coefficients[1] * state.m_sample2) >> 8;
    int newDelta = (adaptation[nibble] * static_cast<unsigned short>(delta)) >> 8;
    state.m_delta = newDelta < MIN_DELTA ? MIN_DELTA : newDelta;
    state.m_sample2 = state.m_sample1;
    int sample = ((nibble << 28) >> 28) * static_cast<unsigned short>(delta) + prediction;
    if (sample > 32767)
        sample = 32767;
    if (sample < -32768)
        sample = -32768;
    state.m_sample1 = sample;
    return sample;
}

}

namespace {

const int NativeAdaptationTable[16] = { 230, 230, 230, 230, 307, 409, 512, 614, 768, 614, 512, 409, 307, 230, 230, 230 };

inline short ExpandNativeNibble(MSAdpcmState *state, const short *coefficients, int nibble)
{
    int sample1 = state->m_sample1;
    int coefficient1 = coefficients[0];
    int sample2 = state->m_sample2;
    int coefficient2 = coefficients[1];
    int delta = static_cast<unsigned short>(state->m_delta);
    int newDelta = (delta * NativeAdaptationTable[nibble]) >> 8;
    if (newDelta < MIN_DELTA)
        newDelta = MIN_DELTA;
    state->m_delta = newDelta;
    state->m_sample2 = sample1;
    int sample = (coefficient1 * sample1 + coefficient2 * sample2) >> 8;
    sample += ((nibble << 28) >> 28) * delta;
    sample = sample > 32767 ? 32767 : sample;
    sample = sample < -32768 ? -32768 : sample;
    state->m_sample1 = sample;
    return sample;
}

const int WavAdaptationTable[16] = { 230, 230, 230, 230, 307, 409, 512, 614, 768, 614, 512, 409, 307, 230, 230, 230 };

inline short ExpandWavNibble(MSAdpcmState *state, const short *coefficients, int nibble)
{
    int sample1 = state->m_sample1;
    int coefficient1 = coefficients[0];
    int sample2 = state->m_sample2;
    int coefficient2 = coefficients[1];
    int delta = static_cast<unsigned short>(state->m_delta);
    int newDelta = (delta * WavAdaptationTable[nibble]) >> 8;
    if (newDelta < MIN_DELTA)
        newDelta = MIN_DELTA;
    state->m_delta = newDelta;
    state->m_sample2 = sample1;
    int sample = (coefficient1 * sample1 + coefficient2 * sample2) >> 8;
    sample += ((nibble << 28) >> 28) * delta;
    sample = sample > 32767 ? 32767 : sample;
    sample = sample < -32768 ? -32768 : sample;
    state->m_sample1 = sample;
    return sample;
}

}

int VoxNativeSubDecoderMSADPCM::Seek(unsigned int)
{
    return false;
}

int VoxNativeSubDecoderMSADPCM::DecodeCurrentSegmentWithOffset(void *out, int size)
{
    int samplesWanted = size / (m_format.m_channels * (m_format.m_bitsPerSample >> 3));
    int channels = m_format.m_channels;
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

int VoxNativeSubDecoderMSADPCM::DecodeSegment(void *out, int size, SegmentState *segment)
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

int VoxNativeSubDecoderMSADPCM::Seek(int samplePosition, SegmentState *segment)
{
    int sampleCount = m_audioSegments->m_segments[segment->m_segmentIndex].m_sampleCount;
    int buffer = segment->m_decodingBuffer;
    if (samplePosition < 0)
        samplePosition = segment->m_loopStart;
    if (samplePosition > sampleCount) {
        printf("[VOX W%d] %s\n", 4, "Decoder seek failed : position is outside stream");
        return -1;
    }

    int block = samplePosition / m_formatInfos->m_samplesPerBlock;
    segment->m_bytePosition = m_format.m_blockAlign * block;
    int result = m_streamCursorInterface->Seek(m_audioSegments->m_segments[segment->m_segmentIndex].m_offset + m_dataOffset + segment->m_bytePosition, 0);
    if (result == 0) {
        const int start = block * m_formatInfos->m_samplesPerBlock;
        m_decodedPosition[buffer] = samplePosition - start;
        segment->m_samplePosition = m_decodedPosition[buffer] + start;
        m_decodedSamples[buffer] = DecodeBlock(m_decodingBuffers[buffer], segment);
    }
    return result;
}

inline unsigned int getQuotient(unsigned int a, unsigned int b) { return a / b; }

void VoxNativeSubDecoderMSADPCM::SetDecodingBufferToSegmentPosition(SegmentState *segment)
{
    int buffer = segment->m_decodingBuffer;
    unsigned int samplePosition = segment->m_samplePosition;
    unsigned int blockStart = getQuotient(samplePosition, m_formatInfos->m_samplesPerBlock) * m_formatInfos->m_samplesPerBlock;
    segment->m_samplePosition = blockStart;
    segment->m_bytePosition = blockStart / m_formatInfos->m_samplesPerBlock * m_format.m_blockAlign;
    m_decodedSamples[buffer] = DecodeBlock(m_decodingBuffers[buffer], segment);
    m_decodedPosition[buffer] = samplePosition - segment->m_samplePosition;
    segment->m_samplePosition = samplePosition;
}

static inline short ExpandNibbleTest(const int *adaptation, MSAdpcmState &state, const short *coefficients, int nibble)
{
    int prediction = (coefficients[0] * state.m_sample1 + coefficients[1] * state.m_sample2) >> 8;
    int newDelta = (adaptation[nibble] * static_cast<unsigned short>(state.m_delta)) >> 8;
    if (newDelta < MIN_DELTA)
        newDelta = MIN_DELTA;
    int sample = ((nibble << 28) >> 28) * static_cast<unsigned short>(state.m_delta) + prediction;
    if (sample > 32767)
        sample = 32767;
    else if (sample < -32768)
        sample = -32768;
    state.m_delta = newDelta;
    state.m_sample2 = state.m_sample1;
    state.m_sample1 = sample;
    return sample;
}

int VoxNativeSubDecoderMSADPCM::DecodeBlock(void *out, SegmentState *segment)
{
    short *output = static_cast<short *>(out);
    unsigned int sampleCount;
    unsigned char *source;
    int dataSize;
    int samples;
    short channels = m_format.m_channels;
    unsigned int segmentSize = m_audioSegments->m_segments[segment->m_segmentIndex].m_size;
    sampleCount = m_audioSegments->m_segments[segment->m_segmentIndex].m_sampleCount;
    int segmentOffset = m_audioSegments->m_segments[segment->m_segmentIndex].m_offset;
    int position = segmentOffset + segment->m_bytePosition + m_dataOffset;
    if (m_streamCursorInterface->Tell() != position)
        m_streamCursorInterface->Seek(position, 0);

    source = m_blockBuffer;
    unsigned int remaining = segmentSize - segment->m_bytePosition;
    int bytesToRead = m_format.m_blockAlign;
    if (static_cast<unsigned int>(bytesToRead) > remaining)
        bytesToRead = remaining;
    dataSize = m_streamCursorInterface->Read(m_blockBuffer, bytesToRead);
    segment->m_bytePosition += dataSize;

    MSAdpcmState channelStates[2];
    MSAdpcmState *states[2];
    states[0] = &channelStates[0];
    if (channels == 2)
        states[1] = &channelStates[1];
    else
        states[1] = &channelStates[0];
    for (int i = 0; i < channels; ++i)
        states[i]->m_predictor = *source++;
    for (int i = 0; i < channels; ++i) {
        states[i]->m_delta = ReadShort(source);
        source += 2;
    }
    for (int i = 0; i < channels; ++i) {
        states[i]->m_sample1 = ReadShort(source);
        source += 2;
    }
    for (int i = 0; i < channels; ++i) {
        states[i]->m_sample2 = ReadShort(source);
        source += 2;
    }

    const short *firstCoefficients = m_formatInfos->m_coefficients[states[0]->m_predictor];
    const short *secondCoefficients = m_formatInfos->m_coefficients[states[1]->m_predictor];
    for (int i = 0; i < channels; ++i)
        *output++ = states[i]->m_sample2;
    for (int i = 0; i < channels; ++i)
        *output++ = states[i]->m_sample1;

    dataSize -= channels * 7;
    samples = dataSize * 2 / channels + 2;
    for (; dataSize > 0; --dataSize) {
        output[0] = ExpandNativeNibble(states[0], firstCoefficients, *source >> 4);
        output[1] = ExpandNativeNibble(states[1], secondCoefficients, *source & 0xF);
        output += 2;
        ++source;
    }

    if (sampleCount < samples + segment->m_samplePosition)
        samples = sampleCount - segment->m_samplePosition;
    return samples;
}

NativeSubDecoderMSADPCMState::NativeSubDecoderMSADPCMState(NativePlaylistsManager *playlistsManager)
    : NativeSubDecoderState(playlistsManager)
{
}

int VoxNativeSubDecoderMSADPCM::EmulateDecodeCurrentSegmentWithOffset(int size)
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

int VoxNativeSubDecoderMSADPCM::EmulateDecodeSegment(int size, SegmentState *segment)
{
    int channels = m_format.m_channels;
    int samplesWanted = size / ((m_format.m_bitsPerSample >> 3) * m_format.m_channels);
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


NativeSubDecoderMSADPCMState::~NativeSubDecoderMSADPCMState()
{
}

VoxNativeSubDecoderMSADPCM::VoxNativeSubDecoderMSADPCM(StreamCursorInterface *stream, NativeChunks *chunks, States *states, AudioSegments *segments,
                                               std::vector<std::vector<int, SAllocator<int> >, SAllocator<std::vector<int, SAllocator<int> > > > *segmentCues,
                                               TransitionRules *transitionRules,
                                               std::vector<std::vector<TransitionParams, SAllocator<TransitionParams> >, SAllocator<std::vector<TransitionParams, SAllocator<TransitionParams> > > > *transitions,
                                               std::map<std::basic_string<char, std::char_traits<char>, SAllocator<char> >, int, StringCompare, SAllocator<std::pair<const std::basic_string<char, std::char_traits<char>, SAllocator<char> >, int> > > *stateNames,
                                               NativePlaylistsManager *playlistsManager, FmtExtendedInfos *formatInfos)
    : VoxNativeSubDecoder(stream, chunks, states, segments, segmentCues, transitionRules, transitions, stateNames, playlistsManager),
      m_decodingBuffers(0),
      m_blockBuffer(0),
      m_unk_1A0(0),
      m_formatInfos(formatInfos)
{
    m_format = chunks->m_format;
    int blockAlign = m_format.m_blockAlign;
    m_decodingBuffers = static_cast<void **>(VoxAlloc(3 * sizeof(void *)));
    m_blockBuffer = static_cast<unsigned char *>(VoxAlloc(static_cast<unsigned long>(blockAlign)));
    if (m_decodingBuffers && m_blockBuffer) {
        m_decodingBuffers[0] = VoxAlloc(static_cast<unsigned long>(blockAlign * 4));
        m_decodingBuffers[1] = VoxAlloc(static_cast<unsigned long>(blockAlign * 4));
        m_decodingBuffers[2] = VoxAlloc(static_cast<unsigned long>(blockAlign * 4));
        if (!m_decodingBuffers[0] || !m_decodingBuffers[1] || !m_decodingBuffers[2]) {
            m_format.Reset();
            return;
        }
    } else {
        m_format.Reset();
        return;
    }
    m_decodedSamples[0] = 0;
    m_decodedSamples[1] = 0;
    m_decodedSamples[2] = 0;
    m_decodedPosition[0] = 0;
    m_decodedPosition[1] = 0;
    m_decodedPosition[2] = 0;
    m_bufferUsed[0] = 0;
    m_bufferUsed[1] = 0;
    m_bufferUsed[2] = 0;
    if (m_format.m_channels > 8)
        m_format.Reset();
    int channels = m_format.m_channels;
    if ((m_format.m_blockAlign - channels * 7) * 2 % channels != 0)
        printf("[VOX W%d] Block size of adpcm is not compatible with %d channels, may cause seek issues\n", 3, channels);
}

VoxNativeSubDecoderMSADPCM::~VoxNativeSubDecoderMSADPCM()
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

void VoxNativeSubDecoderMSADPCM::GetState(NativeSubDecoderMSADPCMState *state)
{
    VoxNativeSubDecoder::GetState(state);
    state->m_unk_144 = m_bufferUsed[0];
    state->m_unk_148 = m_bufferUsed[1];
    state->m_unk_14C = m_bufferUsed[2];
}

void VoxNativeSubDecoderMSADPCM::SetState(NativeSubDecoderMSADPCMState *state)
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

void VoxNativeSubDecoderMSADPCM::Reset()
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

void VoxNativeSubDecoderMSADPCM::ReleaseDecodingBuffer(int buffer)
{
    if (buffer >= 0) {
        m_bufferUsed[buffer] = 0;
        m_decodedSamples[buffer] = 0;
        m_decodedPosition[buffer] = 0;
    }
}

int VoxNativeSubDecoderMSADPCM::GetDecodingBuffer()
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

int VoxNativeSubDecoderMSADPCM::GetBytePositionFromSampleOffset(unsigned int sampleOffset)
{
    return sampleOffset / static_cast<unsigned int>(m_formatInfos->m_samplesPerBlock) * m_format.m_blockAlign;
}

void VoxNativeSubDecoderMSADPCM::EmulateSetDecodingBufferToSegmentPosition(SegmentState *segment)
{
    int buffer = segment->m_decodingBuffer;
    unsigned int samplePosition = segment->m_samplePosition;
    segment->m_samplePosition = samplePosition / m_formatInfos->m_samplesPerBlock * m_formatInfos->m_samplesPerBlock;
    m_decodedSamples[buffer] = EmulateDecodeBlock(segment);
    m_decodedPosition[buffer] = samplePosition - segment->m_samplePosition;
    segment->m_samplePosition = samplePosition;
}

int VoxNativeSubDecoderMSADPCM::EmulateDecodeBlock(SegmentState *segment)
{
    unsigned int sampleCount = m_audioSegments->m_segments[segment->m_segmentIndex].m_sampleCount;
    unsigned int blockAlign = m_format.m_blockAlign;
    unsigned int bytesLeft = m_audioSegments->m_segments[segment->m_segmentIndex].m_size - segment->m_bytePosition;
    unsigned int bytes = blockAlign;
    if (bytes > bytesLeft)
        bytes = bytesLeft;
    segment->m_bytePosition += bytes;

    int dataSize = bytes - m_format.m_channels * 7;
    int samples = dataSize * 2 / m_format.m_channels + 2;
    if (sampleCount < samples + segment->m_samplePosition)
        samples = sampleCount - segment->m_samplePosition;
    return samples;
}

int VoxMSWavSubDecoderMSADPCM::Seek(unsigned int position)
{
    if (m_unk_1C < position) {
        printf("[VOX W%d] %s\n", 4, "Decoder seek failed : position is outside stream");
        return -1;
    }
    if (m_unk_1C <= position)
        return -1;

    unsigned int block = position / static_cast<unsigned int>(m_formatInfos.m_samplesPerBlock);
    m_unk_30 = m_waveChunk->m_unk_20 * block;
    m_streamCursorInterface->Seek(m_unk_30 + m_unk_34, 0);
    int blockStart = block * m_formatInfos.m_samplesPerBlock;
    m_unk_3C = position - blockStart;
    m_unk_40 = m_unk_3C + blockStart;
    m_unk_38 = DecodeBlock(m_unk_2C);
    return 0;
}

int VoxMSWavSubDecoderMSADPCM::Decode(void *out, int size)
{
    int samplesWanted = size / ((m_unk_18 >> 3) * m_unk_10);
    int samplesLeft = samplesWanted;
    while (samplesLeft > 0) {
        if (m_unk_3C == m_unk_38) {
            m_unk_38 = DecodeBlock(m_unk_2C);
            m_unk_3C = 0;
        }
        const int channels = m_unk_10;
        int samples = m_unk_38 - m_unk_3C;
        if (samplesLeft <= samples)
            samples = samplesLeft;
        memcpy(static_cast<short *>(out) + (samplesWanted - samplesLeft) * channels, m_unk_2C + m_unk_3C * channels,
               channels * samples * sizeof(short));
        samplesLeft -= samples;
        m_unk_3C += samples;
        m_unk_40 += samples;

        if (m_unk_40 < m_unk_1C) {
            if (m_unk_30 < static_cast<unsigned int>(m_waveChunk->m_unk_28) || m_unk_3C != m_unk_38)
                continue;
            printf("[VOX W%d] Reached end of file but still waiting for samples, missing : %d\n", 4, m_unk_1C - m_unk_40);
        }
        if (!m_unk_28 || Seek(0) != 0)
            break;
    }
    return (samplesWanted - samplesLeft) * m_unk_10 * (m_unk_18 >> 3);
}


int VoxMSWavSubDecoderMSADPCM::DecodeBlock(void *out)
{
    int firstPredictor;
    MSAdpcmState *secondState;
    int secondPredictor;
    short *output = static_cast<short *>(out);
    unsigned char *source;
    int dataSize;
    int samples;
    int bytesRead;
    int bytesToRead = m_waveChunk->m_unk_28 - m_unk_30;
    unsigned int blockSize = m_waveChunk->m_unk_20;
    if (static_cast<unsigned int>(bytesToRead) > blockSize)
        bytesToRead = blockSize;
    source = m_unk_44;
    dataSize = m_streamCursorInterface->Read(m_unk_44, bytesToRead);
    bytesRead = dataSize;

    MSAdpcmState channelStates[2];
    MSAdpcmState *states[2];
    states[0] = &channelStates[0];
    if (m_unk_10 == 2)
        states[1] = &channelStates[1];
    else
        states[1] = &channelStates[0];
    for (int i = 0; i < m_unk_10; ++i)
        states[i]->m_predictor = *source++;
    for (int i = 0; i < m_unk_10; ++i) {
        states[i]->m_delta = ReadShort(source);
        source += 2;
    }
    for (int i = 0; i < m_unk_10; ++i) {
        states[i]->m_sample1 = ReadShort(source);
        source += 2;
    }
    for (int i = 0; i < m_unk_10; ++i) {
        states[i]->m_sample2 = ReadShort(source);
        source += 2;
    }

    firstPredictor = states[0]->m_predictor;
    secondState = states[1];
    secondPredictor = secondState->m_predictor;
    for (int i = 0; i < m_unk_10; ++i)
        *output++ = states[i]->m_sample2;
    for (int i = 0; i < m_unk_10; ++i)
        *output++ = states[i]->m_sample1;

    dataSize = bytesRead - m_waveChunk->m_unk_16 * 7;
    samples = dataSize * 2 / m_unk_10 + 2;
    for (; dataSize > 0; --dataSize) {
        output[0] = ExpandWavNibble(states[0], m_formatInfos.m_coefficients[firstPredictor], *source >> 4);
        output[1] = ExpandWavNibble(secondState, m_formatInfos.m_coefficients[secondPredictor], *source & 0xF);
        output += 2;
        ++source;
    }

    m_unk_30 += bytesRead;
    if (samples + m_unk_40 > m_unk_1C)
        samples = m_unk_1C - m_unk_40;
    return samples;
}

VoxMSWavSubDecoderMSADPCM::VoxMSWavSubDecoderMSADPCM(StreamCursorInterface *stream, WaveChunk *chunk)
    : VoxMSWavSubDecoder(stream, chunk),
      m_unk_2C(0),
      m_unk_30(0),
      m_unk_34(0),
      m_unk_38(0),
      m_unk_3C(0),
      m_unk_40(0),
      m_unk_44(0)
{
    stream->Seek(0x24, 0);
    m_streamCursorInterface->Read(reinterpret_cast<unsigned char *>(&m_formatInfos), chunk->m_unk_10 - 16);
    GoToNextDataChunk();
    m_unk_34 = m_streamCursorInterface->Tell();

    m_unk_2C = static_cast<short *>(VoxAlloc(static_cast<unsigned long>(chunk->m_unk_20 * 4)));
    if (!m_unk_2C) {
        m_unk_10 = 0;
        m_unk_14 = 0;
        m_unk_18 = 0;
        m_unk_1C = 0;
        return;
    }
    m_unk_44 = static_cast<unsigned char *>(VoxAlloc(static_cast<unsigned long>(chunk->m_unk_20)));
    if (!m_unk_44) {
        VoxFree(m_unk_2C);
        m_unk_2C = 0;
        m_unk_10 = 0;
        m_unk_14 = 0;
        m_unk_18 = 0;
        m_unk_1C = 0;
        return;
    }
    m_unk_18 = 16;
    m_unk_10 = chunk->m_unk_16;
    m_unk_14 = chunk->m_unk_18;
    m_unk_1C = chunk->m_unk_34;
    if (m_unk_10 != 1 && m_unk_10 != 2) {
        printf("[VOX W%d] %s\n", 3, "Only mono and stereo files are presently supported for MS-ADPCM format");
        m_unk_10 = 0;
        m_unk_14 = 0;
        m_unk_18 = 0;
        m_unk_1C = 0;
        return;
    }
    int channels = chunk->m_unk_16;
    if ((chunk->m_unk_20 - channels * 7) * 2 % channels != 0)
        printf("[VOX W%d] Block size of adpcm is not compatible with %d channels, may cause seek issues\n", 3, channels);
}

VoxMSWavSubDecoderMSADPCM::~VoxMSWavSubDecoderMSADPCM()
{
    VoxFree(m_unk_2C);
    VoxFree(m_unk_44);
}

bool VoxMSWavSubDecoderMSADPCM::HasData()
{
    if (!m_streamCursorInterface)
        return false;
    if (m_unk_28) {
        if (m_unk_40 >= m_unk_1C || (m_unk_30 >= static_cast<unsigned int>(m_waveChunk->m_unk_28) && m_unk_3C == m_unk_38))
            Seek(0);
    }
    return m_unk_40 < m_unk_1C && (m_unk_30 < static_cast<unsigned int>(m_waveChunk->m_unk_28) || m_unk_3C != m_unk_38);
}

}
