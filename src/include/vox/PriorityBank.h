#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace vox {
// size about 0x18 (never allocated alone)
struct PriorityBank {

    int m_unk_0; // +0x0
    int m_unk_4; // +0x4
    int m_unk_8; // +0x8
    std::vector<vox::PriorityBankElement, vox::SAllocator<vox::PriorityBankElement> > m_unk_C; // +0xC
};
}
SIZE_IS(vox::PriorityBank, 0x18); // estimated
AT(vox::PriorityBank, m_unk_0, 0x0);
AT(vox::PriorityBank, m_unk_C, 0xC);
