#include "vox/DecoderMSWavCursor.h"
#include "vox/VoxMSWavSubDecoder.h"
#include "functions.h"
#include "globals.h"

vox::DecoderMSWavCursor::~DecoderMSWavCursor()
{
    vox::VoxMSWavSubDecoder *voxMSWavSubDecoderPCM = m_voxMSWavSubDecoderPCM;
    if (voxMSWavSubDecoderPCM) {
        voxMSWavSubDecoderPCM->~VoxMSWavSubDecoder();
        VoxFree(m_voxMSWavSubDecoderPCM);
    }
}

void vox::DecoderMSWavCursor::SetLoop(bool value)
{
    vox::VoxMSWavSubDecoder *voxMSWavSubDecoderPCM = m_voxMSWavSubDecoderPCM;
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
    vox::VoxMSWavSubDecoder *voxMSWavSubDecoderPCM = m_voxMSWavSubDecoderPCM;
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
    vox::VoxMSWavSubDecoder *voxMSWavSubDecoderPCM = m_voxMSWavSubDecoderPCM;
    if (!voxMSWavSubDecoderPCM) {
        return 0;
    }
    return voxMSWavSubDecoderPCM->HasData();
}

int vox::DecoderMSWavCursor::Decode(void *data, int value)
{
    vox::VoxMSWavSubDecoder *voxMSWavSubDecoder = m_voxMSWavSubDecoderPCM;
    if (!voxMSWavSubDecoder) {
        printf("[VOX W%d] Assertion failed (%s:%d): Not MSWav subdecoder, cannot decode\n\n", 1, "Decode", 0x62);
        voxMSWavSubDecoder = m_voxMSWavSubDecoderPCM;
        if (!voxMSWavSubDecoder) {
            return 0;
        }
    }
    return voxMSWavSubDecoder->Decode(data, value);
}
