#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0xC
struct CContainerHitProperty {
    HEADER_INLINE CContainerHitProperty(); // 0x9811c
    HEADER_INLINE CContainerHitProperty(const CContainerHitProperty &); // 0x986d8
    HEADER_INLINE ~CContainerHitProperty() throw() HEADER_EMPTY_BODY // 0x9873c
    HEADER_INLINE void Load(CMemoryStream *); // 0x98554
    HEADER_INLINE CContainerHitProperty &operator=(const CContainerHitProperty &); // 0x985d2

    int m_unk_0; // +0x0
    glitch::core::stringc m_unk_4; // +0x4
    glitch::core::stringc m_unk_8; // +0x8
};
SIZE_IS(CContainerHitProperty, 0xC);
AT(CContainerHitProperty, m_unk_0, 0x0);
AT(CContainerHitProperty, m_unk_8, 0x8);
