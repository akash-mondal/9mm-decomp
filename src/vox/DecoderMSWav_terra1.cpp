// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "vox/DecoderMSWav.h"
#include "vox/DecoderMSWavCursor.h"
#include "vox/VoxMSWavSubDecoderIMAADPCM.h"
#include "vox/VoxMSWavSubDecoderPCM.h"
#include "vox/WaveChunk.h"
#include "functions.h"
#include <cstring>
#include <new>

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

DecoderInterface *DecoderMSWavFactory(void *params)
{
    (void)params;
    DecoderMSWav *dec = new (static_cast<VoxMemHint>(0), _VoxMSWavNewTag()) DecoderMSWav();
    dec->m_dataNode = 0;
    dec->m_unk_40 = true;
    return dec;
}

DecoderMSWavCursor::DecoderMSWavCursor(DecoderInterface *decoder, StreamCursorInterface *stream)
    : DecoderCursorInterface(decoder, stream), m_voxMSWavSubDecoderPCM(0)
{
    m_trackParams.m_numChannels = 0;
    m_trackParams.m_samplingRate = 0;
    m_trackParams.m_bitsPerSample = 0;
    m_trackParams.m_numSamples = 0;
    DecoderMSWav *wav = static_cast<DecoderMSWav *>(decoder);
    m_waveChunk = reinterpret_cast<WaveChunk *>(wav->pad_4);
    if (wav->m_unk_40) {
        if (!ParseFile()) {
            m_trackParams.m_numChannels = 0;
            m_trackParams.m_samplingRate = 0;
            m_trackParams.m_bitsPerSample = 0;
            m_trackParams.m_numSamples = 0;
            return;
        }
        wav->m_unk_40 = false;
    }

    const unsigned char *hdr = reinterpret_cast<const unsigned char *>(m_waveChunk);
    bool is_wave = std::memcmp(hdr, "RIFF", 4) == 0 && std::memcmp(hdr + 8, "WAVE", 4) == 0;
    VoxMSWavSubDecoder *sub = 0;
    unsigned short fmt = m_waveChunk->m_unk_14;
    if (fmt == 1) {
        if (is_wave) {
            void *storage = VoxAlloc(sizeof(VoxMSWavSubDecoderPCM), static_cast<VoxMemHint>(0));
            sub = new (storage) VoxMSWavSubDecoderPCM(stream, m_waveChunk);
        }
    } else if (fmt == 0x11) {
        if (is_wave) {
            void *storage = VoxAlloc(sizeof(VoxMSWavSubDecoderIMAADPCM), static_cast<VoxMemHint>(0));
            sub = new (storage) VoxMSWavSubDecoderIMAADPCM(stream, m_waveChunk);
        }
    }
    m_voxMSWavSubDecoderPCM = sub;

    if (sub) {
        m_trackParams.m_numChannels = sub->m_unk_10;
        m_trackParams.m_samplingRate = sub->m_unk_14;
        m_trackParams.m_bitsPerSample = sub->m_unk_18;
        m_trackParams.m_numSamples = static_cast<int>(sub->m_unk_1C);
    } else {
        m_trackParams.m_numChannels = 0;
        m_trackParams.m_samplingRate = 0;
        m_trackParams.m_bitsPerSample = 0;
        m_trackParams.m_numSamples = 0;
    }
}

}
