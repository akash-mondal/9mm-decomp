#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/FlashCharacter.h"

// size about 0xB4 (never allocated alone)
struct CrosshairManager {
    enum ECrosshairType { ECROSSHAIR_TYPE_0 = 0, ECROSSHAIR_TYPE_1 = 1, ECROSSHAIR_TYPE_2 = 2, ECROSSHAIR_TYPE_3 = 3, ECROSSHAIR_TYPE_4 = 4 }; // values seen in the code, names unknown
    ~CrosshairManager(); // 0x78f84
    CrosshairManager(); // 0x79154
    void SetCrosshairScale(float); // 0x78d92
    void SetCrosshairColorTransform(unsigned int, unsigned int); // 0x78de6
    void ShowCrosshair(bool); // 0x78e56
    void SetCrosshairType(CrosshairManager::ECrosshairType); // 0x78ef8
    void SetCrosshairPosition(int, int); // 0x78f14
    void Update(); // 0x79022
    void ShowHitIndicator(const glitch::core::vector3df &); // 0x790b0

    FlashCharacter *m_unk_0; // +0x0
    int m_unk_4; // +0x4
    int m_unk_8; // +0x8
    CrosshairManager::ECrosshairType m_unk_C; // +0xC
    bool m_unk_10; // +0x10
    FlashCharacter m_unk_14; // +0x14
    FlashCharacter m_unk_3C; // +0x3C
    FlashCharacter m_unk_64; // +0x64
    FlashCharacter m_unk_8C; // +0x8C
};
SIZE_IS(CrosshairManager, 0xB4); // estimated
AT(CrosshairManager, m_unk_0, 0x0);
AT(CrosshairManager, m_unk_10, 0x10);
AT(CrosshairManager, m_unk_8C, 0x8C);
