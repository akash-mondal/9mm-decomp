#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0x18
struct CArmorManager {
    ~CArmorManager(); // 0x1a2aa4
    CArmorManager(); // 0x1a2ddc
    void DeactivateArmor(); // 0x1a2aaa
    void DestroyArmor(); // 0x1a2ac0
    bool IsArmorDestroyed() const; // 0x1a2ae0
    bool IsArmorActive() const; // 0x1a2aec
    int GetActiveArmorType() const; // 0x1a2afe
    float GetArmorAmount() const; // 0x1a2b0a
    static float GetArmorResistance(int); // 0x1a2b16
    void SetArmorCount(int, int); // 0x1a2b56
    int GetArmorCount(int) const; // 0x1a2b9a
    void Load(CMemoryStream &); // 0x1a2bda
    void Save(CMemoryStream &); // 0x1a2c00
    void Reset(); // 0x1a2c26
    float DecreaseArmor(float); // 0x1a2c58
    bool ActivateSpecificArmor(int, bool); // 0x1a2c9e
    bool ActivateArmor(bool); // 0x1a2d88

    static unsigned char s_fArmorResistance[12]; // 0x519084

    bool m_isArmorDestroyed; // +0x0
    float m_armorAmount; // +0x4
    int m_unk_8[4]; // +0x8
};
SIZE_IS(CArmorManager, 0x18);
AT(CArmorManager, m_isArmorDestroyed, 0x0);
AT(CArmorManager, m_unk_8, 0x8);
