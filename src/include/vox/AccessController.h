#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "vox/Mutex.h"

namespace vox {
// size about 0x34 (never allocated alone)
struct AccessController {
    AccessController() : m_readers(0), m_writers(0) {}
    ~AccessController() throw() { m_mutex.Unlock(); } // 0x1d5b64
    void ReleaseWriteAccess(); // 0x1dcc0e
    void GetWriteAccess(); // 0x1dcc3a
    void ReleaseReadAccess(); // 0x1dcc88
    void GetReadAccess(); // 0x1dccb4

    int m_readers; // +0x0
    int m_writers; // +0x4
    vox::Mutex m_mutex; // +0x8
};
}
SIZE_IS(vox::AccessController, 0x34); // estimated
AT(vox::AccessController, m_readers, 0x0);
AT(vox::AccessController, m_mutex, 0x8);
