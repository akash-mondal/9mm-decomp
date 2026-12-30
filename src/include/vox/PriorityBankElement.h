#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace vox {
// size about 0x8 (never allocated alone)
struct PriorityBankElement {
    PriorityBankElement(vox::EmitterObj *emitter, int priority) : m_emitter(emitter), m_priority(priority) {}

    vox::EmitterObj *m_emitter; // +0x0
    int m_priority; // +0x4
};
}
SIZE_IS(vox::PriorityBankElement, 0x8); // estimated
AT(vox::PriorityBankElement, m_emitter, 0x0);
AT(vox::PriorityBankElement, m_priority, 0x4);
