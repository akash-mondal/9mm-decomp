#pragma once
#include "vox/Mutex.h"

namespace vox {
// holds a mutex until the end of the block
struct ScopedLock {
    ScopedLock(vox::Mutex &mutex) : m_mutex(mutex) { m_mutex.Lock(); }
    ~ScopedLock() { m_mutex.Unlock(); }

    vox::Mutex &m_mutex;
};
}
