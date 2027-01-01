#include "vox/DecoderMSWavCursor.h"
#include "vox/DataNode.h"
#include "vox/StreamCursorInterface.h"
#include "vox/VoxMSWavSubDecoder.h"
#include "vox/WaveChunk.h"
#include "functions.h"
#include "globals.h"
#include "vox/VoxNew.h"
#include <cstring>
#include "vox/DecoderMSWav.h"
#include "vox/VoxMSWavSubDecoderIMAADPCM.h"
#include "vox/VoxMSWavSubDecoderPCM.h"
#include <new>
#include "game/stb_vorbis.h"
// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc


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

enum VoxNewTag { VOX_NEW_TAG };

inline void *operator new(size_t size, vox::VoxMemHint hint, VoxNewTag)
{
    return VoxAlloc(size, hint);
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
        unsigned int header_words[2];
        unsigned char *header = reinterpret_cast<unsigned char *>(header_words);
        if (m_streamCursor->Read(header, 8) != 8) {
            break;
        }
        if (std::memcmp(header, "RIFF", 4) == 0) {
            std::strncpy(reinterpret_cast<char *>(&m_waveChunk->m_unk_0), reinterpret_cast<const char *>(header), 4);
            seen_riff = true;
            m_waveChunk->m_unk_4 = *reinterpret_cast<const int *>(header + 4);
            m_streamCursor->Read(reinterpret_cast<unsigned char *>(&m_waveChunk->m_unk_8), 4);
            continue;
        }

        if (std::memcmp(header, "fmt ", 4) == 0) {
            std::strncpy(reinterpret_cast<char *>(m_waveChunk->m_fmtTag), reinterpret_cast<const char *>(header), 4);
            m_waveChunk->m_unk_10 = *reinterpret_cast<const int *>(header + 4);
            m_streamCursor->Read(reinterpret_cast<unsigned char *>(&m_waveChunk->m_unk_14), 16);
            if (static_cast<unsigned int>(m_waveChunk->m_unk_10 + 8) > 0x18u) {
                m_streamCursor->Seek(m_waveChunk->m_unk_10 - 16, 1);
            }
        } else if (std::memcmp(header, "fact", 4) == 0) {
            std::strncpy(reinterpret_cast<char *>(&m_waveChunk->m_factValue), reinterpret_cast<const char *>(header), 4);
            m_waveChunk->m_unk_30 = *reinterpret_cast<const int *>(header + 4);
            m_streamCursor->Read(reinterpret_cast<unsigned char *>(&m_waveChunk->m_unk_34), 4);
        } else if (std::memcmp(header, "data", 4) == 0) {
            std::strncpy(reinterpret_cast<char *>(m_waveChunk->m_factTag), reinterpret_cast<const char *>(header), 4);
            m_waveChunk->m_unk_28 = *reinterpret_cast<const int *>(header + 4);
            if (m_waveChunk->m_unk_38) {
                m_waveChunk->m_unk_38->AddNode(m_streamCursor->Tell() - 8, m_waveChunk->m_unk_28);
            } else {
                m_waveChunk->m_unk_38 = new (static_cast<vox::VoxMemHint>(0), VOX_NEW_TAG) DataNode(m_streamCursor->Tell() - 8, m_waveChunk->m_unk_28);
                if (!m_waveChunk->m_unk_38) {
                    return false;
                }
            }
            m_streamCursor->Seek(m_waveChunk->m_unk_28, 1);
        } else {
            m_streamCursor->Seek(*reinterpret_cast<const int *>(header + 4), 1);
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

void vox::DataNode::AddNode(int offset, int size)
{
    if (m_unk_8) {
        m_unk_8->AddNode(offset, size);
    } else {
        m_unk_8 = new (static_cast<vox::VoxMemHint>(0), VOX_NEW_TAG) DataNode(offset, size);
    }
}

vox::DecoderMSWavCursor::DecoderMSWavCursor(vox::DecoderInterface *decoder, vox::StreamCursorInterface *stream)
    : DecoderCursorInterface(decoder, stream), m_voxMSWavSubDecoderPCM(0)
{
    m_waveChunk = reinterpret_cast<WaveChunk *>(&reinterpret_cast<DecoderMSWav *>(m_decoderInterface)->pad_4);

    if (reinterpret_cast<DecoderMSWav *>(decoder)->m_unk_40) {
        if (!ParseFile())
            goto failed;
        reinterpret_cast<DecoderMSWav *>(m_decoderInterface)->m_unk_40 = false;
    }

    const bool is_wave = std::memcmp(m_waveChunk, "RIFF", 4) == 0 &&
                         std::memcmp(reinterpret_cast<const char *>(m_waveChunk) + 8, "WAVE", 4) == 0;
    if (m_waveChunk->m_unk_14 == 1 && is_wave)
        m_voxMSWavSubDecoderPCM = new ((vox::VoxMemHint)0, vox::_VoxNewTag()) VoxMSWavSubDecoderPCM(stream, m_waveChunk);
    else if (m_waveChunk->m_unk_14 == 17 && is_wave)
        m_voxMSWavSubDecoderPCM = new ((vox::VoxMemHint)0, vox::_VoxNewTag()) VoxMSWavSubDecoderIMAADPCM(stream, m_waveChunk);
    else if (m_waveChunk->m_unk_14 == 2 && is_wave)
        m_voxMSWavSubDecoderPCM = new ((vox::VoxMemHint)0, vox::_VoxNewTag()) VoxMSWavSubDecoderMSADPCM(stream, m_waveChunk);

    if (!m_voxMSWavSubDecoderPCM)
        printf("[VOX W%d] Assertion failed (%s:%d): Could not initialize MSWav subdecoder\n", 1, "DecoderMSWavCursor", 0x4d);
    if (m_voxMSWavSubDecoderPCM) {
        TrackParams params;
        params.m_bitsPerSample = m_voxMSWavSubDecoderPCM->m_unk_18;
        params.m_samplingRate = m_voxMSWavSubDecoderPCM->m_unk_14;
        params.m_numChannels = m_voxMSWavSubDecoderPCM->m_unk_10;
        params.m_numSamples = m_voxMSWavSubDecoderPCM->m_unk_1C;
        m_trackParams = params;
        return;
    }
failed:
    m_trackParams.Reset();
}

// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc


namespace vox { struct _VoxMSWavNewTag {}; }
inline void *operator new(size_t size, vox::VoxMemHint hint, vox::_VoxMSWavNewTag)
{
    return VoxAlloc(size, hint);
}
inline void operator delete(void *ptr, vox::VoxMemHint, vox::_VoxMSWavNewTag)
{
    VoxFree(ptr);
}

namespace vox {

void DecoderMSWav::DestroyCursor(DecoderCursorInterface *cursor)
{
    if (cursor) {
        cursor->~DecoderCursorInterface();
        VoxFree(cursor);
    }
}

DecoderCursorInterface *DecoderMSWav::CreateNewCursor(StreamCursorInterface *stream)
{
    return new (static_cast<VoxMemHint>(0), _VoxMSWavNewTag()) DecoderMSWavCursor(this, stream);
}


}


stb_vorbis **vox::DecoderMSWav::GetParam()
{
    return 0;
}

int vox::DecoderMSWav::GetType()
{
    return 1;
}

vox::DecoderMSWav::~DecoderMSWav()
{
    m_unk_40 = 1;
    if (m_dataNode) {
        m_dataNode->DropNodes();
        if (m_dataNode) {
            VoxFree(m_dataNode);
        }
        m_dataNode = 0;
    }
}
