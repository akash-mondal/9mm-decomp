#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace vox {
// size about 0xC (never allocated alone)
struct DataNode {
    HEADER_INLINE void AddNode(int, int); // 0x1e12b2
    HEADER_INLINE void DropNodes(); // 0x1e12f6

    char pad_0[8]; // +0x0
    std::_List_node_base *m_unk_8; // +0x8
};
}
SIZE_IS(vox::DataNode, 0xC); // estimated
AT(vox::DataNode, m_unk_8, 0x8);
