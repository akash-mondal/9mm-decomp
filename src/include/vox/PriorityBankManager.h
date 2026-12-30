#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "vox/Mutex.h"

namespace vox {
// size 0x3C
struct PriorityBankManager {
    PriorityBankManager(int); // 0x1d4354
    HEADER_INLINE ~PriorityBankManager() throw(); // 0x1d6f5a
    bool _CanAddEmitter(int, int); // 0x1ceccc
    bool SetPriorityBank(int, int, int, vox::PriorityBankBehavior); // 0x1cfda4
    void Update(); // 0x1d1d58
    bool RemoveEmitter(int, vox::EmitterObj *); // 0x1d1df2
    bool AddEmitter(int, vox::EmitterObj *); // 0x1d1f28

    int m_bankCount; // +0x0
    std::vector<vox::PriorityBank, vox::SAllocator<vox::PriorityBank> > m_banks; // +0x4
    vox::Mutex m_mutex; // +0x10
};
}
SIZE_IS(vox::PriorityBankManager, 0x3C);
AT(vox::PriorityBankManager, m_bankCount, 0x0);
AT(vox::PriorityBankManager, m_mutex, 0x10);
