// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "vox/DecoderMPC8.h"
#include "vox/DecoderMPC8Cursor.h"
#include "vox/StreamCursorInterface.h"
#include "game/mpc_reader_t.h"
#include "functions.h"
#include <new>

extern "C" {
void *mpc_demux_init(mpc_reader_t *);
void mpc_demux_get_info(void *, void *);
}

struct mpc_reader_layout {
    bool (*read)(mpc_reader_t *, void *, int);
    bool (*seek)(mpc_reader_t *, int);
    bool (*tell)(mpc_reader_t *);
    bool (*get_size)(mpc_reader_t *);
    bool (*canseek)(mpc_reader_t *);
    void *data;
};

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
    void *storage = VoxAlloc(sizeof(DecoderMPC8Cursor), static_cast<VoxMemHint>(0));
    return new (storage) DecoderMPC8Cursor(this, stream);
}

DecoderInterface *DecoderMPC8Factory(void *params)
{
    void *storage = VoxAlloc(sizeof(DecoderMPC8), static_cast<VoxMemHint>(0));
    DecoderMPC8 *dec = new (storage) DecoderMPC8();
    int *p = reinterpret_cast<int *>(dec->pad_4);
    *p = params ? *static_cast<int *>(params) : -1;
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

    mpc_reader_layout *reader = reinterpret_cast<mpc_reader_layout *>(&m_unk_30);
    reader->read = &mpc_read;
    reader->seek = &mpc_seek;
    reader->tell = &mpc_tell;
    reader->canseek = &mpc_canseek;
    reader->get_size = &mpc_getsize;
    reader->data = stream;

    void *buf = VoxAlloc(0x4800);
    m_unk_48 = static_cast<glitch::core::stringw *>(buf);
    if (buf) {
        m_unk_2C = reinterpret_cast<int>(mpc_demux_init(reinterpret_cast<mpc_reader_t *>(reader)));
    }
    void *demux = reinterpret_cast<void *>(m_unk_2C);
    if (demux) {
        void **links = static_cast<void **>(demux);
        if (links[1] && links[0]) {
            unsigned int info[94];
            mpc_demux_get_info(demux, info);
            m_trackParams.m_bitsPerSample = 16;
            m_trackParams.m_numChannels = static_cast<int>(info[1]);
            int param = *reinterpret_cast<int *>(static_cast<DecoderMPC8 *>(decoder)->pad_4);
            m_trackParams.m_samplingRate = param > 0 ? param : static_cast<int>(info[0]);
            m_trackParams.m_numSamples = static_cast<int>(info[13]);
            return;
        }
    }
    m_trackParams.m_numChannels = 0;
    m_trackParams.m_samplingRate = 0;
    m_trackParams.m_bitsPerSample = 0;
    m_trackParams.m_numSamples = 0;
}

}
