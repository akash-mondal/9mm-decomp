#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponentBase.h"

// size 0x24
struct CComponentTutorial : IComponentBase {
    HEADER_INLINE virtual ~CComponentTutorial() HEADER_EMPTY_BODY // slot +0x00 0xf6cd8

    HEADER_INLINE void Load(CMemoryStream *); // 0xf5f90

    int m_unk_4; // +0x4
    int m_unk_8; // +0x8
    int m_unk_C; // +0xC
    int m_unk_10; // +0x10
    int m_unk_14; // +0x14
    int m_unk_18; // +0x18
    int m_unk_1C; // +0x1C
    int m_unk_20; // +0x20
};
SIZE_IS(CComponentTutorial, 0x24);
AT(CComponentTutorial, m_unk_4, 0x4);
AT(CComponentTutorial, m_unk_14, 0x14);
AT(CComponentTutorial, m_unk_20, 0x20);
