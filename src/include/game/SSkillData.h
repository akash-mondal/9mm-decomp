#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size about 0x1C (never allocated alone)
struct SSkillData {
    HEADER_INLINE SSkillData(); // 0x1586b4
    HEADER_INLINE SSkillData(const SSkillData &); // 0x158e14
    HEADER_INLINE ~SSkillData(); // 0x158f3c
    HEADER_INLINE SSkillData &operator=(const SSkillData &); // 0x1586ca

    std::string m_unk_0; // +0x0
    std::string m_unk_4; // +0x4
    int m_unk_8; // +0x8
    int m_unk_C; // +0xC
    int m_unk_10; // +0x10
    int m_unk_14; // +0x14
    int m_unk_18; // +0x18
};
SIZE_IS(SSkillData, 0x1C); // estimated
AT(SSkillData, m_unk_0, 0x0);
AT(SSkillData, m_unk_C, 0xC);
AT(SSkillData, m_unk_18, 0x18);
