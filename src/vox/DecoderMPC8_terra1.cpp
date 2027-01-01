// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "vox/DecoderMPC8.h"
#include "vox/DecoderMPC8Cursor.h"
#include "vox/StreamCursorInterface.h"
#include "vox/StreamInterface.h"
#include "game/mpc_reader_t.h"
#include "functions.h"
#include <new>
#include "globals.h"

extern "C" {
void *mpc_demux_init(mpc_reader_t *);
void mpc_demux_get_info(void *, void *);
}

struct mpc_reader_layout {
    int (*read)(mpc_reader_t *, void *, int);
    bool (*seek)(mpc_reader_t *, int);
    int (*tell)(mpc_reader_t *);
    int (*get_size)(mpc_reader_t *);
    bool (*canseek)(mpc_reader_t *);
    void *data;
};

int mpc_read(mpc_reader_t *reader, void *ptr, int size)
{
    vox::StreamCursorInterface *stream = static_cast<vox::StreamCursorInterface *>(reinterpret_cast<mpc_reader_layout *>(reader)->data);
    if (!stream)
        return 0;
    return stream->Read(static_cast<unsigned char *>(ptr), size);
}

bool mpc_seek(mpc_reader_t *reader, int offset)
{
    vox::StreamCursorInterface *stream = static_cast<vox::StreamCursorInterface *>(reinterpret_cast<mpc_reader_layout *>(reader)->data);
    if (!stream)
        return false;
    return stream->Seek(offset, 0) == 0;
}

int mpc_tell(mpc_reader_t *reader)
{
    vox::StreamCursorInterface *stream = static_cast<vox::StreamCursorInterface *>(reinterpret_cast<mpc_reader_layout *>(reader)->data);
    if (!stream)
        return 0;
    return stream->Tell();
}

int mpc_getsize(mpc_reader_t *reader)
{
    vox::StreamCursorInterface *stream = static_cast<vox::StreamCursorInterface *>(reinterpret_cast<mpc_reader_layout *>(reader)->data);
    if (!stream)
        return 0;
    vox::StreamInterface *iface = stream->m_streamInterface;
    if (!iface)
        return 0;
    return iface->Size();
}

namespace vox { struct _VoxMPC8NewTag {}; }
inline void *operator new(size_t size, vox::VoxMemHint hint, vox::_VoxMPC8NewTag)
{
    return VoxAlloc(size, hint);
}
inline void operator delete(void *ptr, vox::VoxMemHint, vox::_VoxMPC8NewTag)
{
    VoxFree(ptr);
}

namespace vox {

void DecoderMPC8::DestroyCursor(DecoderCursorInterface *cursor)
{
    if (cursor) {
        cursor->~DecoderCursorInterface();
        VoxFree(cursor);
    }
}

DecoderCursorInterface *DecoderMPC8::CreateNewCursor(StreamCursorInterface *stream)
{
    return new (static_cast<VoxMemHint>(0), _VoxMPC8NewTag()) DecoderMPC8Cursor(this, stream);
}

DecoderInterface *DecoderMPC8Factory(void *params)
{
    DecoderMPC8 *dec = new (static_cast<VoxMemHint>(0), _VoxMPC8NewTag()) DecoderMPC8();
    int *p = reinterpret_cast<int *>(dec->pad_4);
    if (params)
        *p = *static_cast<int *>(params);
    else
        *p = -1;
    return dec;
}

DecoderMPC8Cursor::DecoderMPC8Cursor(DecoderInterface *decoder, StreamCursorInterface *stream)
    : DecoderCursorInterface(decoder, stream),
      m_unk_20(0),
      m_unk_24(0),
      m_unk_28(0),
      m_unk_2C(0),
      m_unk_48(0)
{
    m_trackParams.m_numChannels = 0;
    m_trackParams.m_samplingRate = 0;
    m_trackParams.m_bitsPerSample = 0;
    m_trackParams.m_numSamples = 0;

    m_unk_30 = reinterpret_cast<int>(&mpc_read);
    m_unk_34 = reinterpret_cast<int>(&mpc_seek);
    m_unk_38 = reinterpret_cast<int>(&mpc_tell);
    m_unk_40 = reinterpret_cast<int>(&mpc_canseek);
    m_unk_3C = reinterpret_cast<int>(&mpc_getsize);
    m_streamCursorInterface = stream;

    void *buf = VoxAlloc(0x4800);
    m_unk_48 = static_cast<glitch::core::stringw *>(buf);
    if (buf) {
        m_unk_2C = reinterpret_cast<int>(mpc_demux_init(reinterpret_cast<mpc_reader_t *>(&m_unk_30)));
    }
    void *demux = reinterpret_cast<void *>(m_unk_2C);
    if (demux) {
        void **links = static_cast<void **>(demux);
        if (links[1] && links[0]) {
            struct StreamInfo {
                unsigned int sample_freq;
                unsigned int channels;
                unsigned int unused_08[11];
                unsigned int samples;
                char unused_38[0x160 - 0x38];
            } info;
            mpc_demux_get_info(demux, &info);
            m_trackParams.m_bitsPerSample = 16;
            m_trackParams.m_numChannels = static_cast<int>(info.channels);
            int param = *reinterpret_cast<int *>(static_cast<DecoderMPC8 *>(decoder)->pad_4);
            if (param > 0)
                m_trackParams.m_samplingRate = param;
            else
                m_trackParams.m_samplingRate = info.sample_freq;
            m_trackParams.m_numSamples = static_cast<int>(info.samples);
            return;
        }
    }
    m_trackParams.m_numChannels = 0;
    m_trackParams.m_samplingRate = 0;
    m_trackParams.m_bitsPerSample = 0;
    m_trackParams.m_numSamples = 0;
}

}

vox::DecoderMPC8::~DecoderMPC8()
{
}

extern "C" int mpc_demux_decode(int demux, void *info);
extern "C" int mpc_demux_seek_sample(int demux, long long sample);

static inline void CopyFramesMpc(unsigned char *out, int dst_frame, int channels, int bits, const float *src, int frames)
{
    if (bits == 32) {
        memcpy(out + dst_frame * channels * 4, src, frames * channels * 4);
    } else {
        short *dst = reinterpret_cast<short *>(out) + dst_frame * channels;
        const int count = frames * channels;
        for (int i = 0; i < count; ++i) {
            const int s = static_cast<int>(src[i] * 32768.0f);
            if (static_cast<unsigned int>(s + 0x8000) <= 0xffff)
                dst[i] = static_cast<short>(s);
            else
                dst[i] = s < 0 ? -32768 : 32767;
        }
    }
}

struct LocalFrameInfo {
    int samples;
    int pad;
};

int vox::DecoderMPC8Cursor::Decode(void *dst, int bytes)
{
    const int channels = m_trackParams.m_numChannels;
    const int bits = m_trackParams.m_bitsPerSample;
    const int wanted = bytes / ((bits >> 3) * channels);
    int remaining = wanted;

    if (m_unk_28 < m_unk_24) {
        const int avail = m_unk_24 - m_unk_28;
        if (wanted < avail) {
            CopyFramesMpc(static_cast<unsigned char *>(dst), 0, channels, bits, reinterpret_cast<const float *>(m_unk_48) + channels * m_unk_28, wanted);
            m_unk_28 += wanted;
            m_unk_20 += wanted;
            remaining = 0;
        } else {
            CopyFramesMpc(static_cast<unsigned char *>(dst), 0, channels, bits, reinterpret_cast<const float *>(m_unk_48) + channels * m_unk_28, avail);
            m_unk_28 += avail;
            m_unk_20 += avail;
            remaining = wanted - avail;
        }
    }

    for (;;) {
        if (remaining <= 0)
            break;
        LocalFrameInfo info;
        mpc_demux_decode(m_unk_2C, &info);
        const int decoded = info.samples;
        m_unk_28 = 0;
        m_unk_24 = decoded;
        const int dst_frame = wanted - remaining;
        if (decoded <= remaining) {
            CopyFramesMpc(static_cast<unsigned char *>(dst), dst_frame, m_trackParams.m_numChannels, m_trackParams.m_bitsPerSample, reinterpret_cast<const float *>(m_unk_48), decoded);
            remaining -= m_unk_24;
            m_unk_28 += m_unk_24;
            m_unk_20 += m_unk_24;
        } else {
            CopyFramesMpc(static_cast<unsigned char *>(dst), dst_frame, m_trackParams.m_numChannels, m_trackParams.m_bitsPerSample, reinterpret_cast<const float *>(m_unk_48), remaining);
            m_unk_28 += remaining;
            m_unk_20 += remaining;
            remaining = 0;
        }
        if (static_cast<int>(m_unk_20) != m_trackParams.m_numSamples)
            continue;
        if (!m_loop || mpc_demux_seek_sample(m_unk_2C, 0LL) != 0)
            break;
        m_unk_20 = 0;
    }

    return (m_trackParams.m_bitsPerSample >> 3) * m_trackParams.m_numChannels * (wanted - remaining);
}
