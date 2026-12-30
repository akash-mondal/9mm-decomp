#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size about 0x18 (never allocated alone)
struct PickupManager {
    PickupManager(); // 0x137230
    void Init(); // 0x137066
    void Reset(); // 0x137076
    void OnScreenPress(int, int); // 0x137086
    void OnScreenRelease(int, int); // 0x13708c
    void RemovePickable(CGameObject *); // 0x137092
    void AddPickable(CGameObject *); // 0x1370ac
    void SetBillboardsVisible(bool); // 0x1370ca
    void Update(int); // 0x137136
    void PickUpLastClosestWeapon(); // 0x137252

    PickupManager *m_unk_0; // +0x0
    PickupManager *m_unk_4; // +0x4
    CGameObject *m_gameObject; // +0x8
    int m_unk_C; // +0xC
    int m_unk_10; // +0x10
    char pad_14[4]; // +0x14
};
SIZE_IS(PickupManager, 0x18); // estimated
AT(PickupManager, m_unk_0, 0x0);
AT(PickupManager, m_gameObject, 0x8);
AT(PickupManager, m_unk_10, 0x10);
