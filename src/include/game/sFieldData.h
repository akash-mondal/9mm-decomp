#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0x10
struct sFieldData {
    HEADER_INLINE sFieldData() throw(); // 0x19deb0
    HEADER_INLINE sFieldData(const sFieldData &); // 0x19e124
    HEADER_IMPLICIT(HEADER_INLINE ~sFieldData();) // 0x19e1d6
    HEADER_INLINE sFieldData &operator=(const sFieldData &); // 0x19decc

    std::string m_unk_0; // +0x0
    std::string m_unk_4; // +0x4
    std::string m_unk_8; // +0x8
    std::string m_unk_C; // +0xC
};
SIZE_IS(sFieldData, 0x10);
AT(sFieldData, m_unk_0, 0x0);
AT(sFieldData, m_unk_C, 0xC);
