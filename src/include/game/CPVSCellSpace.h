#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/CMatrix4.h"
#include "glitch/core/vector3d.h"

// size about 0x84 (never allocated alone)
struct CPVSCellSpace {
    HEADER_INLINE CPVSCellSpace() throw(); // 0x1146e
    CPVSCellSpace(const glitch::core::vector3df &, const glitch::core::vector3df &, const glitch::core::vector3df &, const glitch::core::vector3df &, unsigned int, unsigned int, unsigned int); // 0x15c0c2
    HEADER_INLINE CPVSCellSpace &operator=(const CPVSCellSpace &); // 0x15b332
    int getCellForPositionXYZ(const glitch::core::vector3df &, unsigned int &, unsigned int &, unsigned int &) const; // 0x15bca4
    int getCellForPosition(const glitch::core::vector3df &) const; // 0x15bdfe
    void calcTransMatrix(); // 0x15be2e

    glitch::core::vector3df m_unk_0; // +0x0
    glitch::core::vector3df m_unk_C; // +0xC
    glitch::core::vector3df m_unk_18; // +0x18
    glitch::core::vector3df m_unk_24; // +0x24
    bool m_unk_30; // +0x30
    glitch::core::matrix4 m_unk_34; // +0x34
    unsigned int m_unk_78; // +0x78
    unsigned int m_unk_7C; // +0x7C
    unsigned int m_unk_80; // +0x80
};
SIZE_IS(CPVSCellSpace, 0x84); // estimated
AT(CPVSCellSpace, m_unk_0, 0x0);
AT(CPVSCellSpace, m_unk_30, 0x30);
AT(CPVSCellSpace, m_unk_80, 0x80);
