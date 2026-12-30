#include "vox/VoxNativeSubDecoderIMAADPCM.h"
#include "functions.h"
#include "globals.h"

bool vox::VoxNativeSubDecoderIMAADPCM::Seek(unsigned int value)
{
    return 0;
}

int vox::VoxNativeSubDecoderIMAADPCM::GetBytePositionFromSampleOffset(unsigned int value)
{
    return value / m_unk_170 * m_unk_10;
}
