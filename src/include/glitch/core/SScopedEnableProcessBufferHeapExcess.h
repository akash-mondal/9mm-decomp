#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace core {
bool isProcessBufferHeapExcessEnabled();
void setProcessBufferHeapExcessEnabled(bool);

// size about 0x1 (never allocated alone)
struct SScopedEnableProcessBufferHeapExcess {
    HEADER_INLINE SScopedEnableProcessBufferHeapExcess(bool enabled) HEADER_BODY(: m_unk_0(isProcessBufferHeapExcessEnabled()) { setProcessBufferHeapExcessEnabled(enabled); }) // 0x37d4d8
    ~SScopedEnableProcessBufferHeapExcess() { glitch::core::setProcessBufferHeapExcessEnabled(m_unk_0); }

    bool m_unk_0; // +0x0
};
}}
SIZE_IS(glitch::core::SScopedEnableProcessBufferHeapExcess, 0x1); // estimated
AT(glitch::core::SScopedEnableProcessBufferHeapExcess, m_unk_0, 0x0);
