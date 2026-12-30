#include "vox/DecoderStbVorbisCursor.h"
#include "functions.h"
#include "globals.h"

vox::DecoderStbVorbisCursor::~DecoderStbVorbisCursor()
{
    if (m_stb_vorbis) {
        stb_vorbis_close(m_stb_vorbis);
    }
}
