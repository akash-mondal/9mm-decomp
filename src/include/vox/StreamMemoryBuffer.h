#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "vox/StreamInterface.h"

namespace vox {
// size 0x10
struct StreamMemoryBuffer : vox::StreamInterface {
    virtual ~StreamMemoryBuffer(); // slot +0x00 0x1dd454
    virtual vox::StreamCursorInterface *CreateNewCursor(); // slot +0x14 0x1dd51e
    virtual void DestroyCursor(vox::StreamCursorInterface *); // slot +0x18 0x1dd3fa
    HEADER_INLINE virtual bool GetType(); // slot +0x1C 0x1dd738

    StreamMemoryBuffer(vox::StreamMemoryBufferParams *); // 0x1dd482
};
}
SIZE_IS(vox::StreamMemoryBuffer, 0x10);
