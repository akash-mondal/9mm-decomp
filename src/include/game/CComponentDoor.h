#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponentBase.h"

// size 0x2C
struct CComponentDoor : IComponentBase {
    HEADER_INLINE virtual ~CComponentDoor() HEADER_EMPTY_BODY // slot +0x00 0x9a0da

    HEADER_INLINE CComponentDoor(); // 0x99fe4
    HEADER_INLINE void Load(CMemoryStream *); // 0x9a012

    int m_unk_4; // +0x4
    glitch::core::stringc m_unk_8; // +0x8
    glitch::core::stringc m_unk_C; // +0xC
    glitch::core::stringc m_unk_10; // +0x10
    glitch::core::stringc m_unk_14; // +0x14
    bool m_unk_18; // +0x18
    bool m_unk_19; // +0x19
    bool m_unk_1A; // +0x1A
    bool m_unk_1B; // +0x1B
    glitch::core::stringc m_unk_1C; // +0x1C
    glitch::core::stringc m_unk_20; // +0x20
    int m_unk_24; // +0x24
    int m_unk_28; // +0x28
};
SIZE_IS(CComponentDoor, 0x2C);
AT(CComponentDoor, m_unk_4, 0x4);
AT(CComponentDoor, m_unk_19, 0x19);
AT(CComponentDoor, m_unk_28, 0x28);

inline CComponentDoor::CComponentDoor()
{
}
