#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/IOSOperator.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/IReferenceCounted.h"

namespace glitch {
// size 0xC
struct COSOperator : glitch::IOSOperator {
    HEADER_INLINE virtual ~COSOperator(); // slot +0x00 0x2f35ac
    virtual const wchar_t *getOperationSystemVersion() const; // slot +0x0C 0x2f34be
    virtual void copyToClipboard(const char *) const; // slot +0x10 0x2f3528
    virtual char *getTextFromClipboard() const; // slot +0x14 0x2f351e
    virtual bool getProcessorSpeedMHz(unsigned int *) const; // slot +0x18 0x2f34ca
    virtual bool getSystemMemory(unsigned int *, unsigned int *) const; // slot +0x1C 0x2f34b6

    COSOperator(const char *); // 0x2f353e

    glitch::core::stringw m_operationSystemVersion; // +0x8
};
}
SIZE_IS(glitch::COSOperator, 0xC);
AT(glitch::COSOperator, m_operationSystemVersion, 0x8);
