#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace vox {
// size about 0xC (never allocated alone)
struct StreamCursorInterface {
    virtual ~StreamCursorInterface() {} // slot +0x00
    HEADER_INLINE virtual void Init(); // slot +0x08 0x1dd70e
    HEADER_INLINE virtual void Shutdown(); // slot +0x0C 0x1dd714
    virtual int Seek(int, int) = 0; // slot +0x10
    virtual bool IsSeekable() = 0; // slot +0x14
    virtual int Tell() = 0; // slot +0x18
    virtual int Read(unsigned char *, int) = 0; // slot +0x1C
    HEADER_INLINE virtual int ReadRef(unsigned char *&, int); // slot +0x20 0x1dd71a
    virtual bool EndOfStream() = 0; // slot +0x24
    HEADER_INLINE virtual bool AllowBufferReference(); // slot +0x28 0x1dd730

    vox::StreamInterface *m_streamInterface; // +0x4
    vox::FileInterface *m_fileInterface; // +0x8
};
}
SIZE_IS(vox::StreamCursorInterface, 0xC); // estimated
AT(vox::StreamCursorInterface, m_streamInterface, 0x4);
AT(vox::StreamCursorInterface, m_fileInterface, 0x8);
