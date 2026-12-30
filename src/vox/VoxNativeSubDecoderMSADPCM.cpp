#include "vox/VoxNativeSubDecoderMSADPCM.h"
#include "functions.h"
#include "globals.h"
#include "vox/SegmentState.h"
#include "vox/VoxNativeSubDecoder.h"

bool vox::VoxNativeSubDecoderMSADPCM::Seek(unsigned int value)
{
    return 0;
}

int vox::VoxNativeSubDecoderMSADPCM::GetBytePositionFromSampleOffset(unsigned int value)
{
    return value / static_cast<unsigned int>(*reinterpret_cast<short *>(m_unk_190[5] + 2)) * m_unk_10;
}

void vox::VoxNativeSubDecoderMSADPCM::ReleaseDecodingBuffer(int value)
{
    if (0 <= value) {
        m_unk_190[value] = 0;
        m_unk_178[value] = 0;
        m_unk_184[value] = 0;
    }
}

void vox::VoxNativeSubDecoderMSADPCM::Reset()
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

int vox::VoxNativeSubDecoderMSADPCM::GetDecodingBuffer()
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

void vox::VoxNativeSubDecoderMSADPCM::EmulateSetDecodingBufferToSegmentPosition(vox::SegmentState *segmentState)
{
    int number = segmentState->m_unk_3C;
    unsigned int number2 = segmentState->m_unk_C;
    unsigned int number3 = static_cast<unsigned int>(*reinterpret_cast<short *>(m_unk_190[5] + 2));
    segmentState->m_unk_C = number2 / number3 * number3;
    m_unk_178[number] = EmulateDecodeBlock(segmentState);
    m_unk_184[number] = number2 - segmentState->m_unk_C;
    segmentState->m_unk_C = number2;
}

vox::VoxNativeSubDecoderMSADPCM::~VoxNativeSubDecoderMSADPCM()
{
    unsigned int *items = reinterpret_cast<unsigned int *>(m_unk_174);
    if (items) {
        if (reinterpret_cast<void *>(*items)) {
            VoxFree(reinterpret_cast<void *>(*items));
            *reinterpret_cast<unsigned int *>(m_unk_174) = 0;
            items = reinterpret_cast<unsigned int *>(m_unk_174);
        }
        if (reinterpret_cast<void *>(items[1])) {
            VoxFree(reinterpret_cast<void *>(items[1]));
            reinterpret_cast<unsigned int *>(m_unk_174)[1] = 0;
            items = reinterpret_cast<unsigned int *>(m_unk_174);
        }
        if (reinterpret_cast<void *>(items[2])) {
            VoxFree(reinterpret_cast<void *>(items[2]));
            reinterpret_cast<unsigned int *>(m_unk_174)[2] = 0;
            items = reinterpret_cast<unsigned int *>(m_unk_174);
        }
        VoxFree(items);
        m_unk_174 = 0;
    }
    if (reinterpret_cast<void *>(m_unk_190[3])) {
        VoxFree(reinterpret_cast<void *>(m_unk_190[3]));
        m_unk_190[3] = 0;
    }
}
