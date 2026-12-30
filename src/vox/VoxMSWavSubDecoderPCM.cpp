#include "vox/VoxMSWavSubDecoderPCM.h"
#include "functions.h"
#include "globals.h"

bool vox::VoxMSWavSubDecoderPCM::HasData()
{
    if (!m_streamCursorInterface) return 0;
    int number = m_unk_24;
    if (m_unk_1C <= number && m_unk_28) {
                    Seek(0);
                    number = m_unk_24;
                }
    return ((unsigned int)number) < m_unk_1C;
}
