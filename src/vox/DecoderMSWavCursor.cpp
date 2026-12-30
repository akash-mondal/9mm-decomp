#include "vox/DecoderMSWavCursor.h"
#include "vox/VoxMSWavSubDecoderPCM.h"
#include "functions.h"
#include "globals.h"

vox::DecoderMSWavCursor::~DecoderMSWavCursor()
{
    vox::VoxMSWavSubDecoderPCM *voxMSWavSubDecoderPCM = m_voxMSWavSubDecoderPCM;
    if (voxMSWavSubDecoderPCM) {
        voxMSWavSubDecoderPCM->~VoxMSWavSubDecoderPCM();
        VoxFree(m_voxMSWavSubDecoderPCM);
    }
}

void vox::DecoderMSWavCursor::SetLoop(bool value)
{
    vox::VoxMSWavSubDecoderPCM *voxMSWavSubDecoderPCM = m_voxMSWavSubDecoderPCM;
    if (!voxMSWavSubDecoderPCM) {
        printf("[VOX W%d] Assertion failed (%s:%d): Not MSWav subdecoder, cannot SetLoop\n\n", 1, "SetLoop", 0x77);
        voxMSWavSubDecoderPCM = m_voxMSWavSubDecoderPCM;
        if (!voxMSWavSubDecoderPCM) {
            return;
        }
    }
    voxMSWavSubDecoderPCM->m_unk_28 = value;
}

int vox::DecoderMSWavCursor::Seek(unsigned int value)
{
    vox::VoxMSWavSubDecoderPCM *voxMSWavSubDecoderPCM = m_voxMSWavSubDecoderPCM;
    if (!voxMSWavSubDecoderPCM) {
        printf("[VOX W%d] Assertion failed (%s:%d): Not MSWav subdecoder, cannot Seek\n\n", 1, "Seek", 0x6d);
        voxMSWavSubDecoderPCM = m_voxMSWavSubDecoderPCM;
        if (!voxMSWavSubDecoderPCM) {
            return -1;
        }
    }
    return voxMSWavSubDecoderPCM->Seek(value);
}

bool vox::DecoderMSWavCursor::HasData()
{
    vox::VoxMSWavSubDecoderPCM *voxMSWavSubDecoderPCM = m_voxMSWavSubDecoderPCM;
    if (!voxMSWavSubDecoderPCM) {
        return 0;
    }
    return voxMSWavSubDecoderPCM->HasData();
}
