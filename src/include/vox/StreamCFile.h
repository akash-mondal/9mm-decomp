#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "vox/StreamInterface.h"

namespace vox {
// size 0x10
struct StreamCFile : vox::StreamInterface {
    HEADER_INLINE virtual ~StreamCFile(); // slot +0x00 0x1dd350
    virtual void Init(); // slot +0x08 0x1dd116
    virtual vox::StreamCursorInterface *CreateNewCursor(); // slot +0x14 0x1dd1b8
    virtual void DestroyCursor(vox::StreamCursorInterface *); // slot +0x18 0x1dd036
    HEADER_INLINE virtual bool GetType(); // slot +0x1C 0x1dd33c

    StreamCFile(const char *); // 0x1dd2be
};
}
SIZE_IS(vox::StreamCFile, 0x10);
