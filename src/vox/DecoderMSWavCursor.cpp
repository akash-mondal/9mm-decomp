// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "vox/DecoderMSWavCursor.h"
#include "vox/DataNode.h"
#include "vox/StreamCursorInterface.h"
#include "vox/VoxMSWavSubDecoder.h"
#include "vox/WaveChunk.h"
#include "functions.h"
#include "globals.h"
#include <cstring>

static inline unsigned short read_le16(const unsigned char *p)
{
    return static_cast<unsigned short>(p[0] | (p[1] << 8));
}

static inline unsigned int read_le32(const unsigned char *p)
{
    return static_cast<unsigned int>(p[0])
        | (static_cast<unsigned int>(p[1]) << 8)
        | (static_cast<unsigned int>(p[2]) << 16)
        | (static_cast<unsigned int>(p[3]) << 24);
}

bool vox::DecoderMSWavCursor::ParseFile()
{
    if (!m_streamCursor) {
        return false;
    }
    int start = m_streamCursor->Tell();
    m_streamCursor->Seek(0, 0);

    bool seen_riff = false;
    while (!m_streamCursor->EndOfStream()) {
        if ((m_streamCursor->Tell() & 1) != 0) {
            m_streamCursor->Seek(1, 1);
        }
        unsigned char header[8];
        if (m_streamCursor->Read(header, 8) != 8) {
            break;
        }
        unsigned int size = read_le32(header + 4);
        if (std::memcmp(header, "RIFF", 4) == 0) {
            std::memcpy(&m_waveChunk->m_unk_0, header, 4);
            seen_riff = true;
            m_waveChunk->m_unk_4 = static_cast<int>(size);
            m_streamCursor->Read(reinterpret_cast<unsigned char *>(&m_waveChunk->m_unk_8), 4);
            continue;
        }

        if (std::memcmp(header, "fmt ", 4) == 0) {
            std::memcpy(m_waveChunk->m_fmtTag, header, 4);
            m_waveChunk->m_unk_10 = static_cast<int>(size);
            unsigned char fmt[16];
            m_streamCursor->Read(fmt, 16);
            m_waveChunk->m_unk_14 = read_le16(fmt + 0);
            m_waveChunk->m_unk_16 = read_le16(fmt + 2);
            m_waveChunk->m_unk_18 = static_cast<int>(read_le32(fmt + 4));
            m_waveChunk->m_avgBytesPerSec = read_le32(fmt + 8);
            m_waveChunk->m_unk_20 = read_le16(fmt + 12);
            m_waveChunk->m_unk_22 = read_le16(fmt + 14);
            if (static_cast<unsigned int>(m_waveChunk->m_unk_10 + 8) > 0x18u) {
                m_streamCursor->Seek(m_waveChunk->m_unk_10 - 16, 1);
            }
        } else if (std::memcmp(header, "fact", 4) == 0) {
            std::memcpy(m_waveChunk->m_factTag, header, 4);
            m_waveChunk->m_unk_28 = static_cast<int>(size);
            unsigned char val[4];
            m_streamCursor->Read(val, 4);
            m_waveChunk->m_factValue = read_le32(val);
        } else if (std::memcmp(header, "data", 4) == 0) {
            std::memcpy(&m_waveChunk->m_unk_30, header, 4);
            m_waveChunk->m_unk_34 = static_cast<int>(size);
            int node_offset = m_streamCursor->Tell() - 8;
            if (!m_waveChunk->m_unk_38) {
                void *raw = VoxAlloc(sizeof(DataNode), static_cast<VoxMemHint>(0));
                DataNode *node = static_cast<DataNode *>(raw);
                node->m_offset = node_offset;
                node->m_size = m_waveChunk->m_unk_34;
                node->m_unk_8 = 0;
                m_waveChunk->m_unk_38 = node;
            } else {
                m_waveChunk->m_unk_38->AddNode(node_offset, m_waveChunk->m_unk_34);
            }
            m_streamCursor->Seek(m_waveChunk->m_unk_34, 1);
        } else {
            m_streamCursor->Seek(static_cast<int>(size), 1);
        }

        if (!seen_riff) {
            break;
        }
    }

    m_streamCursor->Seek(start, 0);
    return true;
}

vox::DecoderMSWavCursor::~DecoderMSWavCursor()
{
    vox::VoxMSWavSubDecoder *voxMSWavSubDecoderPCM = m_voxMSWavSubDecoderPCM;
    if (voxMSWavSubDecoderPCM) {
        voxMSWavSubDecoderPCM->~VoxMSWavSubDecoder();
        VoxFree(m_voxMSWavSubDecoderPCM);
    }
}

void vox::DecoderMSWavCursor::SetLoop(bool value)
{
    vox::VoxMSWavSubDecoder *voxMSWavSubDecoderPCM = m_voxMSWavSubDecoderPCM;
    if (!voxMSWavSubDecoderPCM) {
        printf("[VOX W%d] Assertion failed (%s:%d): Not MSWav subdecoder, cannot SetLoop\n\n", 1, "SetLoop", 0x77);
        voxMSWavSubDecoderPCM = m_voxMSWavSubDecoderPCM;
        if (!voxMSWavSubDecoderPCM) {
            return;
        }
    }
    voxMSWavSubDecoderPCM->m_unk_28 = value;
}

int vox::DecoderMSWavCursor::Seek(unsigned int value)
{
    vox::VoxMSWavSubDecoder *voxMSWavSubDecoderPCM = m_voxMSWavSubDecoderPCM;
    if (!voxMSWavSubDecoderPCM) {
        printf("[VOX W%d] Assertion failed (%s:%d): Not MSWav subdecoder, cannot Seek\n\n", 1, "Seek", 0x6d);
        voxMSWavSubDecoderPCM = m_voxMSWavSubDecoderPCM;
        if (!voxMSWavSubDecoderPCM) {
            return -1;
        }
    }
    return voxMSWavSubDecoderPCM->Seek(value);
}

bool vox::DecoderMSWavCursor::HasData()
{
    vox::VoxMSWavSubDecoder *voxMSWavSubDecoderPCM = m_voxMSWavSubDecoderPCM;
    if (!voxMSWavSubDecoderPCM) {
        return 0;
    }
    return voxMSWavSubDecoderPCM->HasData();
}

int vox::DecoderMSWavCursor::Decode(void *data, int value)
{
    vox::VoxMSWavSubDecoder *voxMSWavSubDecoder = m_voxMSWavSubDecoderPCM;
    if (!voxMSWavSubDecoder) {
        printf("[VOX W%d] Assertion failed (%s:%d): Not MSWav subdecoder, cannot decode\n\n", 1, "Decode", 0x62);
        voxMSWavSubDecoder = m_voxMSWavSubDecoderPCM;
        if (!voxMSWavSubDecoder) {
            return 0;
        }
    }
    return voxMSWavSubDecoder->Decode(data, value);
}

namespace vox {
struct MSWavRaw { void *vt; char pad[0x38]; int a; unsigned char b; };
DecoderInterface *DecoderMSWavFactory(void *)
{
	MSWavRaw *r = (MSWavRaw *)VoxAlloc(0x44, (VoxMemHint)0);
	r->vt = (void *)0x52b508;
	r->a = 0;
	r->b = 1;
	return (DecoderInterface *)r;
}
}
