#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace Structs {
// size about 0x1C (never allocated alone)
struct SA_State {
    HEADER_INLINE SA_State(); // 0x7b5bc
    HEADER_INLINE ~SA_State(); // 0x7bc94
    HEADER_INLINE void Read(CMemoryStream *); // 0x7b6f4

    int m_unk_0; // +0x0
    glitch::core::stringc m_unk_4; // +0x4
    int m_unk_8; // +0x8
    glitch::core::stringc m_unk_C; // +0xC
    int m_unk_10; // +0x10
    int *m_unk_14; // +0x14
    int **m_unk_18; // +0x18
};
}
SIZE_IS(Structs::SA_State, 0x1C); // estimated
AT(Structs::SA_State, m_unk_0, 0x0);
AT(Structs::SA_State, m_unk_C, 0xC);
AT(Structs::SA_State, m_unk_18, 0x18);
