#include "vox/VoxMSWavSubDecoderIMAADPCM.h"
#include "functions.h"
#include "globals.h"

int vox::VoxMSWavSubDecoderIMAADPCM::Seek(unsigned int value)
{
    if (static_cast<unsigned int>(m_unk_1C) < value) {
        printf("[VOX W%d] %s\n", 4, "Decoder seek failed : position is outside stream");
        return -1;
    }
    if (static_cast<unsigned int>(m_unk_1C) <= value) {
        return -1;
    }
    unsigned int number = value / static_cast<unsigned int>(m_unk_50);
    int number2 = m_waveChunk->m_unk_20 * number;
    m_unk_54 = number2;
    m_streamCursorInterface->Seek(number2 + m_unk_58, 0);
    int number3 = number * m_unk_50;
    int number4 = value - number3;
    m_unk_60 = number4;
    m_unk_64 = number4 + number3;
    short *items = m_unk_4C;
    m_unk_5C = DecodeBlock(items);
    return 0;
}
