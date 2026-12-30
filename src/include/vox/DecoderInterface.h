#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace vox {
// size about 0x4 (never allocated alone)
struct DecoderInterface {
    virtual ~DecoderInterface() {} // slot +0x00
    HEADER_INLINE virtual void Init(); // slot +0x08 0x1e2c22
    HEADER_INLINE virtual void Shutdown(); // slot +0x0C 0x1e2c28
    virtual vox::DecoderCursorInterface *CreateNewCursor(vox::StreamCursorInterface *) = 0; // slot +0x10
    virtual void DestroyCursor(vox::DecoderCursorInterface *) = 0; // slot +0x14
    virtual int GetType() = 0; // slot +0x18
    virtual stb_vorbis **GetParam() = 0; // slot +0x1C
};
}
SIZE_IS(vox::DecoderInterface, 0x4); // estimated
