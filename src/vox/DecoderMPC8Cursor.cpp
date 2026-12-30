#include "vox/DecoderMPC8Cursor.h"
#include "functions.h"
#include "globals.h"

extern "C" int mpc_demux_exit(...);

vox::DecoderMPC8Cursor::~DecoderMPC8Cursor()
{
    if (m_unk_2C) {
        mpc_demux_exit(m_unk_2C);
    }
    if (m_unk_48) {
        VoxFree(m_unk_48);
    }
}

bool vox::DecoderMPC8Cursor::HasData()
{
    if (!m_streamCursor) return 0;
    int number = m_unk_20;
    if (static_cast<unsigned int>(m_trackParams.m_numSamples) <= number && m_loop) {
                Seek(0);
                number = m_unk_20;
            }
    return number < static_cast<unsigned int>(m_trackParams.m_numSamples);
}
