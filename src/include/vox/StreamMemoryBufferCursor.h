#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "vox/StreamCursorInterface.h"

namespace vox {
// size 0xC
struct StreamMemoryBufferCursor : vox::StreamCursorInterface {
    HEADER_INLINE virtual ~StreamMemoryBufferCursor(); // slot +0x00 0x1dd776
    virtual int Seek(int, int); // slot +0x10 0x1dd55c
    HEADER_INLINE virtual bool IsSeekable(); // slot +0x14 0x1dd740
    HEADER_INLINE virtual int Tell(); // slot +0x18 0x1dd74a
    virtual int Read(unsigned char *, int); // slot +0x1C 0x1dd5f8
    virtual int ReadRef(unsigned char *&, int); // slot +0x20 0x1dd66a
    virtual bool EndOfStream(); // slot +0x24 0x1dd5ce
    HEADER_INLINE virtual bool AllowBufferReference(); // slot +0x28 0x1dd756
};
}
SIZE_IS(vox::StreamMemoryBufferCursor, 0xC);
