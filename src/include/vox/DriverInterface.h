#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace vox {
// size about 0x4 (never allocated alone)
struct DriverInterface {
    virtual ~DriverInterface() {} // slot +0x00
    virtual void Init(void *) = 0; // slot +0x08
    virtual void Shutdown() = 0; // slot +0x0C
    virtual void Suspend() = 0; // slot +0x10
    virtual void Resume() = 0; // slot +0x14
    HEADER_INLINE virtual void RampOut(); // slot +0x18 0x1e008a
    HEADER_INLINE virtual void RampIn(); // slot +0x1C 0x1e0090
    HEADER_INLINE virtual void Update(float); // slot +0x20 0x1e0096
    virtual void Set3DParameter(int, void *) = 0; // slot +0x24
    HEADER_INLINE virtual void SetDSPParameter(int, void *); // slot +0x28 0x1fa23c
    HEADER_INLINE virtual void SetStaticBusRouting(char *); // slot +0x2C 0x1fa242
    HEADER_INLINE virtual void SetDynamicBusRouting(char *); // slot +0x30 0x1fa248
    HEADER_INLINE virtual void SetSFXPresetActive(int, bool, float); // slot +0x34 0x1fa24e
    HEADER_INLINE virtual bool SetOutputMode(vox::VoxOutputMode); // slot +0x38 0x1fa254
    HEADER_INLINE virtual bool GetOutputMode(); // slot +0x3C 0x1fa25c
};
}
SIZE_IS(vox::DriverInterface, 0x4); // estimated
