// vox/VoxMSWavSubDecoderIMAADPCM.cpp
// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "vox/VoxMSWavSubDecoderIMAADPCM.h"
#include "game/AdpcmDecoder.h"
#include "vox/StreamCursorInterface.h"
#include "vox/WaveChunk.h"
#include "functions.h"

namespace vox {

VoxMSWavSubDecoderIMAADPCM::VoxMSWavSubDecoderIMAADPCM(StreamCursorInterface *stream, WaveChunk *chunk)
    : VoxMSWavSubDecoder(stream, chunk)
{
    m_unk_4C = 0;
    m_unk_54 = 0;
    m_unk_5C = 0;
    m_unk_60 = 0;
    m_unk_64 = 0;
    m_unk_68 = 0;

    GoToNextDataChunk();
    m_unk_58 = m_streamCursorInterface->Tell();

    m_unk_4C = static_cast<short *>(VoxAlloc(static_cast<unsigned long>(chunk->m_unk_20 * 4)));
    if (m_unk_4C) {
        m_unk_68 = static_cast<unsigned char *>(VoxAlloc(static_cast<unsigned long>(chunk->m_unk_20)));
        if (!m_unk_68) {
            VoxFree(m_unk_4C);
            m_unk_4C = 0;
        } else {
            int channels = chunk->m_unk_16;
            if ((chunk->m_unk_20 - channels * 4) * 2 % channels != 0)
                printf("[VOX W%d] Block size of adpcm is not compatible with %d channels, may cause seek issues\n", 3, channels);
            if (chunk->m_unk_16 != 0) {
                m_unk_50 = (chunk->m_unk_20 - channels * 4) * 2 / chunk->m_unk_16 + 1;
                m_unk_18 = 16;
                m_unk_10 = chunk->m_unk_16;
                m_unk_14 = chunk->m_unk_18;
                m_unk_1C = chunk->m_unk_34;
                if (m_unk_10 <= 8)
                    return;
            }
        }
    }
    m_unk_10 = 0;
    m_unk_14 = 0;
    m_unk_18 = 0;
    m_unk_1C = 0;
}

VoxMSWavSubDecoderIMAADPCM::~VoxMSWavSubDecoderIMAADPCM()
{
    VoxFree(m_unk_4C);
    VoxFree(m_unk_68);
}

int VoxMSWavSubDecoderIMAADPCM::Seek(unsigned int position)
{
    if (m_unk_1C < position) {
        printf("[VOX W%d] %s\n", 4, "Decoder seek failed : position is outside stream");
        return -1;
    }
    if (m_unk_1C <= position)
        return -1;

    unsigned int block = position / static_cast<unsigned int>(m_unk_50);
    m_unk_54 = m_waveChunk->m_unk_20 * block;
    m_streamCursorInterface->Seek(m_unk_54 + m_unk_58, 0);
    int blockStart = block * m_unk_50;
    m_unk_60 = position - blockStart;
    m_unk_64 = m_unk_60 + blockStart;
    m_unk_5C = DecodeBlock(m_unk_4C);
    return 0;
}

int VoxMSWavSubDecoderIMAADPCM::Decode(void *out, int size)
{
    int samplesWanted = size / ((m_unk_18 >> 3) * m_unk_10);
    int samplesLeft = samplesWanted;
    while (samplesLeft > 0) {
        if (m_unk_60 == m_unk_5C) {
            m_unk_5C = DecodeBlock(m_unk_4C);
            m_unk_60 = 0;
        }
        const int ch = m_unk_10;
        int samples = m_unk_5C - m_unk_60;
        if (samplesLeft <= samples)
            samples = samplesLeft;
        memcpy(static_cast<short *>(out) + (samplesWanted - samplesLeft) * ch, m_unk_4C + m_unk_60 * ch,
               samples * ch * sizeof(short));
        samplesLeft -= samples;
        m_unk_60 += samples;
        m_unk_64 += samples;

        if (m_unk_64 < m_unk_1C) {
            if (m_unk_54 < static_cast<unsigned int>(m_waveChunk->m_unk_28) || m_unk_60 != m_unk_5C)
                continue;
            printf("[VOX W%d] Reached end of file but still waiting for samples, missing : %d\n", 4, m_unk_1C - m_unk_64);
        }
        if (!m_unk_28 || Seek(0) != 0)
            break;
    }
    return (samplesWanted - samplesLeft) * ((m_unk_18 >> 3) * m_unk_10);
}

int VoxMSWavSubDecoderIMAADPCM::DecodeBlock(void *out)
{
    unsigned int blockAlign = m_waveChunk->m_unk_20;
    unsigned int bytesToRead = m_waveChunk->m_unk_28 - m_unk_54;
    int bytesRead = m_streamCursorInterface->Read(m_unk_68, blockAlign > bytesToRead ? bytesToRead : blockAlign);

    AdpcmState *headers = reinterpret_cast<AdpcmState *>(m_unk_68);
    m_unk_2A[0] = headers[0];
    for (int i = 1; i < m_waveChunk->m_unk_16; ++i)
        m_unk_2A[i] = headers[i];

    short *outputs[8];
    outputs[0] = static_cast<short *>(out);
    for (int i = 1; i < m_waveChunk->m_unk_16; ++i)
        outputs[i] = outputs[i - 1] + 1;
    for (int i = 0; i < m_waveChunk->m_unk_16; ++i) {
        *outputs[i] = m_unk_2A[i].m_unk_0;
        outputs[i] += m_waveChunk->m_unk_16;
    }

    unsigned char *source = reinterpret_cast<unsigned char *>(&headers[m_waveChunk->m_unk_16]);
    int samples = 1;
    int offset = 0;
    int dataSize = bytesRead - m_waveChunk->m_unk_16 * 4;
    while (offset < dataSize) {
        for (int i = 0; i < m_waveChunk->m_unk_16; ++i) {
            int code = (source[1] << 8) + (source[2] << 16) + source[0] + (source[3] << 24);
            AdpcmDecoder::DecodeAdpcm(code, &m_unk_2A[i], outputs[i], m_waveChunk->m_unk_16, 8);
            outputs[i] += m_waveChunk->m_unk_16 * 8;
            source += 4;
            offset += 4;
        }
        samples += 8;
    }

    m_unk_54 += bytesRead;
    if (samples + m_unk_64 > m_unk_1C)
        samples = m_unk_1C - m_unk_64;
    return samples;
}

bool VoxMSWavSubDecoderIMAADPCM::HasData()
{
    if (!m_streamCursorInterface)
        return false;
    if (m_unk_28) {
        if (m_unk_64 >= m_unk_1C || (m_unk_54 >= static_cast<unsigned int>(m_waveChunk->m_unk_28) && m_unk_60 == m_unk_5C))
            Seek(0);
    }
    return m_unk_64 < m_unk_1C && (m_unk_54 < static_cast<unsigned int>(m_waveChunk->m_unk_28) || m_unk_60 != m_unk_5C);
}

}
