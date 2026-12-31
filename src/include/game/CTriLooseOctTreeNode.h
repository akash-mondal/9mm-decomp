#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/aabbox3d.h"

// size 0x54
struct CTriLooseOctTreeNode {
    CTriLooseOctTreeNode(const glitch::core::aabbox3df &, int); // 0x811fa
    ~CTriLooseOctTreeNode(); // 0x818c6
    unsigned char GetBoxFlags(const glitch::core::aabbox3df &) const; // inlined everywhere
    unsigned char GetLineIntersFlags(const glitch::core::line3df &) const; // 0x81344
    void GetIntersTriangles(const glitch::core::line3df &, std::vector<int> &) const; // 0x81968
    void GetIntersTriangles(const glitch::core::aabbox3df &, std::vector<int> &) const; // 0x81a04
    void AddTriangle(const glitch::core::triangle3df &, const glitch::core::aabbox3df &, int); // 0x81b24
    void AddTriToChild(unsigned char, const glitch::core::triangle3df &, const glitch::core::aabbox3df &, int); // 0x81e46

    // one bit for each of the eight children; a child is on the positive or on the negative side of every axis
    static const unsigned char FLAGS_X_POZE;
    static const unsigned char FLAGS_X_NEGE;
    static const unsigned char FLAGS_Y_POZE;
    static const unsigned char FLAGS_Y_NEGE;
    static const unsigned char FLAGS_Z_POZE;
    static const unsigned char FLAGS_Z_NEGE;

    int m_unk_0; // +0x0
    glitch::core::aabbox3df m_unk_4; // +0x4
    glitch::core::vector3df m_unk_1C; // +0x1C
    CTriLooseOctTreeNode *m_unk_28[8]; // +0x28
    std::vector<std::pair<int, unsigned char> > m_unk_48; // +0x48
};
SIZE_IS(CTriLooseOctTreeNode, 0x54);
AT(CTriLooseOctTreeNode, m_unk_0, 0x0);
AT(CTriLooseOctTreeNode, m_unk_1C, 0x1C);
AT(CTriLooseOctTreeNode, m_unk_48, 0x48);
