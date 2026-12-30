#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0x54
struct CTriLooseOctTreeNode {
    CTriLooseOctTreeNode(const glitch::core::aabbox3df &, int); // 0x811fa
    ~CTriLooseOctTreeNode(); // 0x818c6
    unsigned char GetLineIntersFlags(const glitch::core::line3df &) const; // 0x81344
    void GetIntersTriangles(const glitch::core::line3df &, std::vector<int> &) const; // 0x81968
    void GetIntersTriangles(const glitch::core::aabbox3df &, std::vector<int> &) const; // 0x81a04
    void AddTriangle(const glitch::core::triangle3df &, const glitch::core::aabbox3df &, int); // 0x81b24
    void AddTriToChild(unsigned char, const glitch::core::triangle3df &, const glitch::core::aabbox3df &, int); // 0x81e46

    int m_unk_0; // +0x0
    float m_unk_4; // +0x4
    float m_unk_8; // +0x8
    float m_unk_C; // +0xC
    float m_unk_10; // +0x10
    float m_unk_14; // +0x14
    float m_unk_18; // +0x18
    float m_unk_1C; // +0x1C
    float m_unk_20; // +0x20
    float m_unk_24; // +0x24
    CTriLooseOctTreeNode *m_unk_28[7]; // +0x28
    CTriLooseOctTreeNode *m_triLooseOctTreeNode; // +0x44
    std::vector<std::pair<int, unsigned char> > m_unk_48; // +0x48
};
SIZE_IS(CTriLooseOctTreeNode, 0x54);
AT(CTriLooseOctTreeNode, m_unk_0, 0x0);
AT(CTriLooseOctTreeNode, m_unk_18, 0x18);
AT(CTriLooseOctTreeNode, m_unk_48, 0x48);
