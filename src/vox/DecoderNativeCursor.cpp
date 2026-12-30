#include "vox/DecoderNativeCursor.h"
#include "functions.h"
#include "globals.h"
#include "vox/VoxNativeSubDecoder.h"

void vox::DecoderNativeCursor::SetLoop(bool value)
{
    if (!m_voxNativeSubDecoder) {
        printf("[VOX W%d] Assertion failed (%s:%d): Not Vox native subdecoder, cannot SetLoop\n\n", 1, "SetLoop", 0x3c7);
    }
}

bool vox::DecoderNativeCursor::HasData()
{
    vox::VoxNativeSubDecoder *voxNativeSubDecoder = m_voxNativeSubDecoder;
    if (!voxNativeSubDecoder) {
        return 0;
    }
    return voxNativeSubDecoder->HasData();
}
