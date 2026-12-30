#include "vox/DecoderStbVorbisCursor.h"
#include "functions.h"
#include "globals.h"

vox::DecoderStbVorbisCursor::~DecoderStbVorbisCursor()
{
    if (m_stb_vorbis) {
        stb_vorbis_close(m_stb_vorbis);
    }
}

bool vox::DecoderStbVorbisCursor::HasData()
{
    if (!m_streamCursor) return 0;
    int number = m_unk_24;
    if (static_cast<unsigned int>(m_trackParams.m_numSamples) <= (number) && m_loop != 0) {
                Seek(0);
                number = m_unk_24;
            }
    return number < static_cast<unsigned int>(m_trackParams.m_numSamples);
}
