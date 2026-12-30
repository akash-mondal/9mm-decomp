#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "Structs/SA_State.h"

namespace Structs {
// size 0x38
struct GameObjectState : Structs::SA_State {
    HEADER_INLINE GameObjectState() throw(); // 0xe00b4
    HEADER_INLINE void Read(CMemoryStream *); // 0xe0552

    glitch::core::stringc m_unk_1C; // +0x1C
    int m_unk_20; // +0x20
    int m_unk_24; // +0x24
    int m_unk_28; // +0x28
    int m_unk_2C; // +0x2C
    int m_unk_30; // +0x30
    glitch::core::stringc m_unk_34; // +0x34
};
}
SIZE_IS(Structs::GameObjectState, 0x38);
AT(Structs::GameObjectState, m_unk_1C, 0x1C);
AT(Structs::GameObjectState, m_unk_28, 0x28);
AT(Structs::GameObjectState, m_unk_34, 0x34);
