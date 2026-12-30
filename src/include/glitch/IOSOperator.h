#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/IReferenceCounted.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch {
// size about 0x8 (never allocated alone)
struct IOSOperator : glitch::IReferenceCounted {
    virtual ~IOSOperator() {}
    virtual const wchar_t *getOperationSystemVersion() const = 0; // slot +0x0C
    virtual void copyToClipboard(const char *) const = 0; // slot +0x10
    virtual char *getTextFromClipboard() const = 0; // slot +0x14
    virtual bool getProcessorSpeedMHz(unsigned int *) const = 0; // slot +0x18
    virtual bool getSystemMemory(unsigned int *, unsigned int *) const = 0; // slot +0x1C
};
}
SIZE_IS(glitch::IOSOperator, 0x8); // estimated
