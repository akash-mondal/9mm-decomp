#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "vox/DecoderInterface.h"

namespace vox {
// size 0x14
struct DecoderRaw : vox::DecoderInterface {
    HEADER_INLINE virtual ~DecoderRaw(); // slot +0x00 0x1e3fe8
    virtual vox::DecoderCursorInterface *CreateNewCursor(vox::StreamCursorInterface *); // slot +0x10 0x1e3f32
    virtual void DestroyCursor(vox::DecoderCursorInterface *); // slot +0x14 0x1e3ea4
    HEADER_INLINE virtual int GetType(); // slot +0x18 0x1e3f9e
    HEADER_INLINE virtual stb_vorbis **GetParam(); // slot +0x1C 0x1e3fa6

    DecoderRaw(vox::TrackParams *); // 0x1e3c98

    stb_vorbis *m_param; // +0x4
    int m_unk_8; // +0x8
    int m_unk_C; // +0xC
    int m_unk_10; // +0x10
};
}
SIZE_IS(vox::DecoderRaw, 0x14);
AT(vox::DecoderRaw, m_unk_8, 0x8);
AT(vox::DecoderRaw, m_unk_10, 0x10);
