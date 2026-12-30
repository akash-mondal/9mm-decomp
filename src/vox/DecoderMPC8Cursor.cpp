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
