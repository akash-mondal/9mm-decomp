#include "vox/VoxNativeSubDecoderPCM.h"
#include "functions.h"
#include "globals.h"
#include "vox/SegmentState.h"
#include "vox/VoxNativeSubDecoder.h"

bool vox::VoxNativeSubDecoderPCM::Seek(unsigned int value)
{
    return 0;
}

void vox::VoxNativeSubDecoderPCM::SetDecodingBufferToSegmentPosition(vox::SegmentState *value)
{
}

void vox::VoxNativeSubDecoderPCM::ReleaseDecodingBuffer(int value)
{
}

int vox::VoxNativeSubDecoderPCM::GetDecodingBuffer()
{
    return -1;
}

vox::VoxNativeSubDecoderPCM::~VoxNativeSubDecoderPCM()
{
}

void vox::VoxNativeSubDecoderPCM::Reset()
{
    vox::VoxNativeSubDecoder::Reset();
}

int vox::VoxNativeSubDecoderPCM::GetBytePositionFromSampleOffset(unsigned int value)
{
    return static_cast<short>(m_unk_10) * value;
}
