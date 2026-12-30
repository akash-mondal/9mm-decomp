#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "vox/DriverCallbackSourceInterface.h"

namespace vox {
// size 0xE0
struct DriverMacOSXAudioUnitSource : vox::DriverCallbackSourceInterface {
    virtual ~DriverMacOSXAudioUnitSource(); // slot +0x00 0x1fa122
    virtual void PrintDebug(); // slot +0x50 0x1f9724

    DriverMacOSXAudioUnitSource(void *, void *, unsigned int); // 0x1fa142
};
}
SIZE_IS(vox::DriverMacOSXAudioUnitSource, 0xE0);
