#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/IReferenceCounted.h"

namespace glitch { namespace video {
// size about 0x8 (never allocated alone)
struct IVideoModeList : glitch::IReferenceCounted {
    HEADER_INLINE virtual ~IVideoModeList() HEADER_EMPTY_BODY // slot +0x00 0x31bee0
    virtual int getVideoModeCount() const = 0; // slot +0x0C
    virtual glitch::core::dimension2di getVideoModeResolution(int) const = 0; // slot +0x10
    virtual int getVideoModeDepth(int) const = 0; // slot +0x14
    virtual const glitch::core::dimension2di &getDesktopResolution() const = 0; // slot +0x18
    virtual int getDesktopDepth() const = 0; // slot +0x1C
};
}}
SIZE_IS(glitch::video::IVideoModeList, 0x8); // estimated
