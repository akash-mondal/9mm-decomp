#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "vox/Mutex.h"

namespace vox {
// size about 0x34 (never allocated alone)
struct AccessController {
    HEADER_INLINE ~AccessController() throw(); // 0x1d5b64
    void ReleaseWriteAccess(); // 0x1dcc0e
    void GetWriteAccess(); // 0x1dcc3a
    void ReleaseReadAccess(); // 0x1dcc88
    void GetReadAccess(); // 0x1dccb4

    int m_unk_0; // +0x0
    int m_unk_4; // +0x4
    vox::Mutex m_mutex; // +0x8
};
}
SIZE_IS(vox::AccessController, 0x34); // estimated
AT(vox::AccessController, m_unk_0, 0x0);
AT(vox::AccessController, m_mutex, 0x8);
