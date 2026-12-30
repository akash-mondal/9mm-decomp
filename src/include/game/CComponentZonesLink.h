#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponentBase.h"

// size 0x14
struct CComponentZonesLink : IComponentBase {
    HEADER_INLINE virtual ~CComponentZonesLink() HEADER_EMPTY_BODY // slot +0x00 0xf6c7c

    HEADER_INLINE void Load(CMemoryStream *); // 0xf6344

    int m_unk_4; // +0x4
    int m_unk_8; // +0x8
    bool m_unk_C; // +0xC
    int m_unk_10; // +0x10
};
SIZE_IS(CComponentZonesLink, 0x14);
AT(CComponentZonesLink, m_unk_4, 0x4);
AT(CComponentZonesLink, m_unk_10, 0x10);
