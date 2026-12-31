#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0x14
struct sInviteFieldData {
    HEADER_INLINE sInviteFieldData() throw(); // 0x17be64
    HEADER_INLINE sInviteFieldData(const sInviteFieldData &); // 0x17bf6a
    HEADER_IMPLICIT(HEADER_INLINE ~sInviteFieldData();) // 0x17c048
    HEADER_INLINE sInviteFieldData &operator=(const sInviteFieldData &); // 0x17be82

    std::string m_unk_0; // +0x0
    std::string m_unk_4; // +0x4
    std::string m_unk_8; // +0x8
    std::string m_unk_C; // +0xC
    std::string m_unk_10; // +0x10
};
SIZE_IS(sInviteFieldData, 0x14);
AT(sInviteFieldData, m_unk_0, 0x0);
AT(sInviteFieldData, m_unk_8, 0x8);
AT(sInviteFieldData, m_unk_10, 0x10);
