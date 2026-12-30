#include "vox/VoxMSWavSubDecoderMSADPCM.h"
#include "functions.h"
#include "globals.h"

vox::VoxMSWavSubDecoderMSADPCM::~VoxMSWavSubDecoderMSADPCM()
{
    VoxFree(m_unk_2C);
    VoxFree(m_unk_44);
}

int vox::VoxMSWavSubDecoderMSADPCM::Seek(unsigned int value)
{
    if (static_cast<unsigned int>(m_unk_1C) < value) {
        printf("[VOX W%d] %s\n", 4, "Decoder seek failed : position is outside stream");
        return -1;
    }
    if (static_cast<unsigned int>(m_unk_1C) <= value) {
        return -1;
    }
    unsigned int number = value / static_cast<unsigned int>(m_unk_4A);
    unsigned int number2 = m_waveChunk->m_unk_20 * number;
    m_unk_30 = number2;
    m_streamCursorInterface->Seek(number2 + m_unk_34, 0);
    int number3 = number * m_unk_4A;
    int number4 = value - number3;
    m_unk_3C = number4;
    m_unk_40 = number4 + number3;
    void *data = m_unk_2C;
    m_unk_38 = DecodeBlock(data);
    return 0;
}
