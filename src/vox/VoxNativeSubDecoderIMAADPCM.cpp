#include "vox/VoxNativeSubDecoderIMAADPCM.h"
#include "functions.h"
#include "globals.h"
#include "vox/SegmentState.h"
#include "vox/VoxNativeSubDecoder.h"

bool vox::VoxNativeSubDecoderIMAADPCM::Seek(unsigned int value)
{
    return 0;
}

int vox::VoxNativeSubDecoderIMAADPCM::GetBytePositionFromSampleOffset(unsigned int value)
{
    return value / m_unk_170 * m_unk_10;
}

void vox::VoxNativeSubDecoderIMAADPCM::ReleaseDecodingBuffer(int value)
{
    if (0 <= value) {
        m_unk_190[value] = 0;
        m_unk_178[value] = 0;
        m_unk_184[value] = 0;
    }
}

void vox::VoxNativeSubDecoderIMAADPCM::Reset()
{
    m_unk_178[0] = 0;
    m_unk_178[1] = 0;
    m_unk_178[2] = 0;
    m_unk_184[0] = 0;
    m_unk_184[1] = 0;
    m_unk_184[2] = 0;
    m_unk_190[0] = 0;
    m_unk_190[1] = 0;
    m_unk_190[2] = 0;
    vox::VoxNativeSubDecoder::Reset();
}

int vox::VoxNativeSubDecoderIMAADPCM::GetDecodingBuffer()
{
    if (!m_unk_190[0]) {
        m_unk_190[0] = 1;
        return 0;
    }
    if (!m_unk_190[1]) {
        m_unk_190[1] = 1;
        return 1;
    }
    if (m_unk_190[2]) {
        return -1;
    }
    m_unk_190[2] = 1;
    return 2;
}

void vox::VoxNativeSubDecoderIMAADPCM::EmulateSetDecodingBufferToSegmentPosition(vox::SegmentState *segmentState)
{
    int number = segmentState->m_unk_3C;
    unsigned int number2 = segmentState->m_unk_C;
    segmentState->m_unk_C = number2 / m_unk_170 * m_unk_170;
    m_unk_178[number] = EmulateDecodeBlock(segmentState);
    m_unk_184[number] = number2 - segmentState->m_unk_C;
    segmentState->m_unk_C = number2;
}
