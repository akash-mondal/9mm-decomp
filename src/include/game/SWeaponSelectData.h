#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size about 0x28 (never allocated alone)
struct SWeaponSelectData {
    HEADER_INLINE SWeaponSelectData(); // 0x15869c
    HEADER_INLINE SWeaponSelectData(const SWeaponSelectData &); // 0x158e90
    HEADER_INLINE ~SWeaponSelectData(); // 0x158fa2
    HEADER_INLINE SWeaponSelectData &operator=(const SWeaponSelectData &); // 0x15871e

    std::string m_unk_0; // +0x0
    std::string m_unk_4; // +0x4
    std::string m_unk_8; // +0x8
    int m_unk_C; // +0xC
    int m_unk_10; // +0x10
    int m_unk_14; // +0x14
    int m_unk_18; // +0x18
    int m_unk_1C; // +0x1C
    int m_unk_20; // +0x20
    int m_unk_24; // +0x24
};
SIZE_IS(SWeaponSelectData, 0x28); // estimated
AT(SWeaponSelectData, m_unk_0, 0x0);
AT(SWeaponSelectData, m_unk_14, 0x14);
AT(SWeaponSelectData, m_unk_24, 0x24);
