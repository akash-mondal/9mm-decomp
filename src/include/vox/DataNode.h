#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace vox {
// size about 0xC (never allocated alone)
struct DataNode {
    DataNode(int offset, int size) : m_offset(offset), m_size(size), m_unk_8(0) {} // only inlined in the original
    HEADER_INLINE void AddNode(int, int); // 0x1e12b2
    HEADER_INLINE void DropNodes(); // 0x1e12f6

    int m_offset; // +0x0
    int m_size; // +0x4
    vox::DataNode *m_unk_8; // +0x8
};
}
SIZE_IS(vox::DataNode, 0xC); // estimated
AT(vox::DataNode, m_unk_8, 0x8);
