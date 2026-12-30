#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace vox {
// size about 0x18 (never allocated alone)
struct HandlableContainer {
    ~HandlableContainer(); // 0x1d4b18
    int Find(long long); // 0x1ced3e
    vox::EmitterObj *Detach(long long); // 0x1d22a2
    void Merge(vox::HandlableContainer *); // 0x1d48e4
    void Clear(); // 0x1d4ab2

    char pad_0[4]; // +0x0
    int m_unk_4; // +0x4
    std::_Rb_tree_node<std::pair<const long long, vox::Handlable *> > *m_unk_8; // +0x8
    std::_Rb_tree_node_base *m_unk_C; // +0xC
    int *m_unk_10; // +0x10
    int m_unk_14; // +0x14
};
}
SIZE_IS(vox::HandlableContainer, 0x18); // estimated
AT(vox::HandlableContainer, m_unk_4, 0x4);
AT(vox::HandlableContainer, m_unk_C, 0xC);
AT(vox::HandlableContainer, m_unk_14, 0x14);
