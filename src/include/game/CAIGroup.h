#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0x20
struct CAIGroup {
    ~CAIGroup(); // 0x12a5c0
    CAIGroup(int); // 0x12a73c
    void Update(int); // 0x12a558
    void AddMember(CGameObject *); // 0x12a596
    void RemoveMember(CGameObject *); // 0x12a5e2
    void Activate(CGameObject *); // 0x12a61c
    void Deactivate(CGameObject *); // 0x12a64e

    int m_unk_0; // +0x0
    bool m_unk_4; // +0x4
    std::vector<TGroupMember> m_unk_8; // +0x8
    CGameObject *m_gameObject; // +0x14
    char pad_18[4]; // +0x18
    int m_unk_1C; // +0x1C
};
SIZE_IS(CAIGroup, 0x20);
AT(CAIGroup, m_unk_0, 0x0);
AT(CAIGroup, m_unk_8, 0x8);
AT(CAIGroup, m_unk_1C, 0x1C);
