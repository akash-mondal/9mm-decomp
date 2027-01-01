#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "vox/DecoderCursorInterface.h"

namespace vox {
// size 0x20
struct DecoderRawCursor : vox::DecoderCursorInterface {
    DecoderRawCursor(vox::DecoderInterface *decoder, vox::StreamCursorInterface *stream) : DecoderCursorInterface(decoder, stream) {}
    HEADER_INLINE virtual ~DecoderRawCursor(); // slot +0x00 0x1e400c
    virtual int Decode(void *, int); // slot +0x10 0x1e3d78
    virtual int DecodeRef(void *&, int); // slot +0x14 0x1e3ce0
    virtual bool HasData(); // slot +0x18 0x1e3df6
    virtual int Seek(unsigned int); // slot +0x28 0x1e3e3c
    HEADER_INLINE virtual bool AllowBufferReference(); // slot +0x34 0x1e3fb2
};
}
SIZE_IS(vox::DecoderRawCursor, 0x20);
