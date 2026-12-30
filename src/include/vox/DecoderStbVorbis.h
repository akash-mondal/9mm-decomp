#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "vox/DecoderInterface.h"

namespace vox {
// size 0xC
struct DecoderStbVorbis : vox::DecoderInterface {
    virtual ~DecoderStbVorbis(); // slot +0x00 0x1e42d2
    virtual vox::DecoderCursorInterface *CreateNewCursor(vox::StreamCursorInterface *); // slot +0x10 0x1e4430
    virtual void DestroyCursor(vox::DecoderCursorInterface *); // slot +0x14 0x1e43de
    HEADER_INLINE virtual int GetType(); // slot +0x18 0x1e446c
    HEADER_INLINE virtual stb_vorbis **GetParam(); // slot +0x1C 0x1e4476

    stb_vorbis *m_param; // +0x4
    char pad_8[4]; // +0x8
};
}
SIZE_IS(vox::DecoderStbVorbis, 0xC);
