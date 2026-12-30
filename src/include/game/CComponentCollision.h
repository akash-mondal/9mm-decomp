#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponentBase.h"

// size 0x1C
struct CComponentCollision : IComponentBase {
    virtual ~CComponentCollision(); // slot +0x00 0x93cd4

    CComponentCollision(); // 0x937ba
    void Load(CMemoryStream *); // 0x9404c

    unsigned char m_unk_4; // +0x4
    unsigned char m_unk_5; // +0x5
    bool m_unk_6; // +0x6
    glitch::core::stringc m_unk_8; // +0x8
    std::vector<CContainerCollisionLink> m_unk_C; // +0xC
    unsigned long m_unk_18; // +0x18
};
SIZE_IS(CComponentCollision, 0x1C);
AT(CComponentCollision, m_unk_4, 0x4);
AT(CComponentCollision, m_unk_8, 0x8);
AT(CComponentCollision, m_unk_18, 0x18);
