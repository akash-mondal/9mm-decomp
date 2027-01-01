// vox/VoxMSWavSubDecoderPCM.cpp
// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "vox/VoxMSWavSubDecoderPCM.h"
#include "vox/DataNode.h"
#include "vox/StreamCursorInterface.h"
#include "vox/WaveChunk.h"
#include "functions.h"

namespace vox {

void VoxMSWavSubDecoder::GoToNextDataChunk()
{
    if (m_waveChunk && m_streamCursorInterface) {
        DataNode *node;
        if (!m_unk_C) {
            node = m_waveChunk->m_unk_38;
        } else {
            node = m_unk_C->m_unk_8;
            if (!node) {
                m_unk_C = 0;
                m_waveChunk->m_unk_28 = 0;
                return;
            }
        }
        m_unk_C = node;
        m_streamCursorInterface->Seek(m_unk_C->m_offset + 8, 0);
        m_waveChunk->m_unk_28 = m_unk_C->m_size;
        m_unk_20 = 0;
    }
}

VoxMSWavSubDecoderPCM::~VoxMSWavSubDecoderPCM()
{
}

inline int VoxMSWavSubDecoder::GetDataSize() const
{
    int size = 0;
    DataNode *node = m_waveChunk->m_unk_38;
    if (node) {
        size = node->m_size;
        while ((node = node->m_unk_8) != 0)
            size += node->m_size;
    }
    return size;
}

VoxMSWavSubDecoderPCM::VoxMSWavSubDecoderPCM(StreamCursorInterface *stream, WaveChunk *chunk)
    : VoxMSWavSubDecoder(stream, chunk)
{
    m_unk_18 = chunk->m_unk_22;
    m_unk_10 = chunk->m_unk_16;
    m_unk_14 = chunk->m_unk_18;
    m_unk_1C = GetDataSize() / ((m_unk_18 >> 3) * m_unk_10);
    GoToNextDataChunk();
}

int VoxMSWavSubDecoderPCM::Decode(void *out, int size)
{
    if (m_unk_20 >= static_cast<unsigned int>(m_waveChunk->m_unk_28))
        GoToNextDataChunk();

    unsigned int chunkSize;
    int bytes = size - size % m_waveChunk->m_unk_20;
    chunkSize = m_waveChunk->m_unk_28;
    int decoded = 0;
    while (decoded < bytes) {
        int bytesRead;
        const unsigned int pos = m_unk_20;
        if (chunkSize >= bytes - decoded + pos) {
            bytesRead = m_streamCursorInterface->Read(static_cast<unsigned char *>(out) + decoded, bytes - decoded);
            m_unk_20 += bytesRead;
        } else {
            bytesRead = m_streamCursorInterface->Read(static_cast<unsigned char *>(out) + decoded, chunkSize - pos);
            m_unk_20 = m_waveChunk->m_unk_28;
        }
        decoded += bytesRead;
        m_unk_24 += bytesRead / ((m_unk_18 >> 3) * m_unk_10);

        if (chunkSize <= m_unk_20) {
            if (m_unk_24 < m_unk_1C) {
                GoToNextDataChunk();
                if (m_waveChunk->m_unk_28 != 0)
                    continue;
                if (!m_unk_28) {
                    m_unk_24 = m_unk_1C;
                    break;
                }
            } else if (!m_unk_28) {
                break;
            }
            if (Seek(0) != 0)
                break;
        } else if (m_unk_24 >= m_unk_1C) {
            if (!m_unk_28 || Seek(0) != 0)
                break;
        } else if (bytesRead == 0) {
            break;
        }
    }
    return decoded;
}


int VoxMSWavSubDecoderPCM::Seek(unsigned int position)
{
    if (m_unk_1C < position) {
        printf("[VOX W%d] %s\n", 4, "Decoder seek failed : position is outside stream");
        return -1;
    }

    m_unk_C = 0;
    m_unk_24 = 0;
    GoToNextDataChunk();
    while (position != 0 && m_unk_C) {
        unsigned int chunkSamples = static_cast<unsigned int>(m_waveChunk->m_unk_28) / m_waveChunk->m_unk_20;
        if (position < chunkSamples) {
            m_unk_24 += position;
            m_streamCursorInterface->Seek(m_waveChunk->m_unk_20 * position, 1);
            m_unk_20 = m_waveChunk->m_unk_20 * position;
            break;
        }
        m_unk_24 += chunkSamples;
        GoToNextDataChunk();
        position -= static_cast<unsigned int>(m_waveChunk->m_unk_28) / m_waveChunk->m_unk_20;
    }
    return 0;
}

bool VoxMSWavSubDecoderPCM::HasData()
{
    if (!m_streamCursorInterface)
        return false;
    if (m_unk_24 >= m_unk_1C && m_unk_28)
        Seek(0);
    return m_unk_24 < m_unk_1C;
}

}
