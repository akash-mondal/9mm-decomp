#include "vox/DecoderRaw.h"
#include "game/stb_vorbis.h"
#include "functions.h"
#include "globals.h"

stb_vorbis **vox::DecoderRaw::GetParam()
{
    return &m_param;
}

int vox::DecoderRaw::GetType()
{
    return 0;
}
