#include "vox/VoxNativeSubDecoderMSADPCM.h"
#include "functions.h"
#include "globals.h"

bool vox::VoxNativeSubDecoderMSADPCM::Seek(unsigned int value)
{
    return 0;
}

int vox::VoxNativeSubDecoderMSADPCM::GetBytePositionFromSampleOffset(unsigned int value)
{
    return value / static_cast<unsigned int>(*reinterpret_cast<short *>(m_unk_190[5] + 2)) * m_unk_10;
}
