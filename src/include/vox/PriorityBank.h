#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace vox {
// size about 0x18 (never allocated alone)
struct PriorityBank {
    PriorityBank(int minPriority, int maxEmitters, int behavior) : m_minPriority(minPriority), m_maxEmitters(maxEmitters), m_behavior(behavior) {}
    ~PriorityBank() throw() { m_elements.clear(); }

    int m_minPriority; // +0x0
    int m_maxEmitters; // +0x4
    int m_behavior; // +0x8
    std::vector<vox::PriorityBankElement, vox::SAllocator<vox::PriorityBankElement> > m_elements; // +0xC
};
}
SIZE_IS(vox::PriorityBank, 0x18); // estimated
AT(vox::PriorityBank, m_minPriority, 0x0);
AT(vox::PriorityBank, m_elements, 0xC);
