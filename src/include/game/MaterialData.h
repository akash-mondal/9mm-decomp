#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size about 0xC (never allocated alone)
struct MaterialData {
    MaterialData() : m_unk_8(0xffff), m_unk_A(0xffff) {}
    HEADER_INLINE ~MaterialData(); // 0x43b5f2
    HEADER_INLINE void setMaterial(const boost::intrusive_ptr<glitch::video::CMaterial> &); // 0x43b624

    boost::intrusive_ptr<glitch::video::CMaterialRenderer> m_materialRenderer; // +0x0
    boost::intrusive_ptr<glitch::video::CMaterial> m_material; // +0x4
    unsigned short m_unk_8; // +0x8
    unsigned short m_unk_A; // +0xA
};
SIZE_IS(MaterialData, 0xC); // estimated
AT(MaterialData, m_materialRenderer, 0x0);
AT(MaterialData, m_unk_A, 0xA);
