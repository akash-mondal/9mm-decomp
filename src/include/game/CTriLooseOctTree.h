#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0x4
struct CTriLooseOctTree {
    CTriLooseOctTree(); // 0x818b8
    ~CTriLooseOctTree(); // 0x8192a
    void GetIntersTriangles(const glitch::core::line3df &, std::vector<int> &) const; // 0x819f2
    void GetIntersTriangles(const glitch::core::aabbox3df &, std::vector<int> &) const; // 0x81b12
    void SetTriangles(const std::vector<glitch::core::triangle3df> &); // 0x82016

    CTriLooseOctTreeNode *m_triLooseOctTreeNode; // +0x0
};
SIZE_IS(CTriLooseOctTree, 0x4);
AT(CTriLooseOctTree, m_triLooseOctTreeNode, 0x0);
