#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "vox/StreamCursorInterface.h"

namespace vox {
// size 0x10
struct StreamCFileCursor : vox::StreamCursorInterface {
    HEADER_INLINE virtual ~StreamCFileCursor(); // slot +0x00 0x1dd3a6
    virtual void Init(); // slot +0x08 0x1dd0b2
    virtual void Shutdown(); // slot +0x0C 0x1dd05e
    virtual int Seek(int, int); // slot +0x10 0x1dd210
    HEADER_INLINE virtual bool IsSeekable(); // slot +0x14 0x1dd346
    virtual int Tell(); // slot +0x18 0x1dcf56
    virtual int Read(unsigned char *, int); // slot +0x1C 0x1dcf88
    virtual bool EndOfStream(); // slot +0x24 0x1dcfe4

    int m_unk_C; // +0xC
};
}
SIZE_IS(vox::StreamCFileCursor, 0x10);
AT(vox::StreamCFileCursor, m_unk_C, 0xC);
