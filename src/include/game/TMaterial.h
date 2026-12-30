#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0x10
struct TMaterial {
    HEADER_INLINE ~TMaterial(); // 0xeeb54
    HEADER_INLINE TMaterial &operator=(const TMaterial &); // 0xef702

    boost::intrusive_ptr<glitch::video::CMaterial> m_unk_0; // +0x0
    int m_unk_4; // +0x4
    boost::intrusive_ptr<glitch::video::CMaterialVertexAttributeMap> m_unk_8; // +0x8
    int m_unk_C; // +0xC
};
SIZE_IS(TMaterial, 0x10);
AT(TMaterial, m_unk_0, 0x0);
AT(TMaterial, m_unk_C, 0xC);
