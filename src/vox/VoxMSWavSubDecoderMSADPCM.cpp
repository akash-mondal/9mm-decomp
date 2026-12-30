#include "vox/VoxMSWavSubDecoderMSADPCM.h"
#include "functions.h"
#include "globals.h"

vox::VoxMSWavSubDecoderMSADPCM::~VoxMSWavSubDecoderMSADPCM()
{
    VoxFree(m_unk_2C);
    VoxFree(m_unk_44);
}
