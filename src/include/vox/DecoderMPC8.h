#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "vox/DecoderInterface.h"

namespace vox {
// size 0x8
struct DecoderMPC8 : vox::DecoderInterface {
    HEADER_INLINE virtual ~DecoderMPC8(); // slot +0x00 0x1e0a6a
    virtual vox::DecoderCursorInterface *CreateNewCursor(vox::StreamCursorInterface *); // slot +0x10 0x1e06c0
    virtual void DestroyCursor(vox::DecoderCursorInterface *); // slot +0x14 0x1e051a
    HEADER_INLINE virtual int GetType(); // slot +0x18 0x1e0a42
    HEADER_INLINE virtual stb_vorbis **GetParam(); // slot +0x1C 0x1e0a4c

    char pad_4[4]; // +0x4
};
}
SIZE_IS(vox::DecoderMPC8, 0x8);
