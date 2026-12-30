#include "vox/DecoderStbVorbis.h"
#include "functions.h"
#include "globals.h"
#include "game/stb_vorbis.h"

int vox::DecoderStbVorbis::GetType()
{
    return 2;
}

stb_vorbis **vox::DecoderStbVorbis::GetParam()
{
    return 0;
}

vox::DecoderStbVorbis::~DecoderStbVorbis()
{
    if (m_param) {
        stb_vorbis_close(m_param);
    }
}
