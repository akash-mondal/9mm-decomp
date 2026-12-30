#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/FlashCharacter.h"
#include "glitch/core/vector3d.h"

// size about 0x1A8 (never allocated alone)
struct HudRadar {
    ~HudRadar(); // 0x12b72e
    HudRadar(); // 0x12b8b6
    void ShowAll(); // 0x12ade2
    void HideAll(); // 0x12adf8
    void FadeOut(); // 0x12ae08
    void ShowObjective(bool); // 0x12ae18
    void SetAlpha(float); // 0x12ae26
    void EnableObjective(bool); // 0x12ae34
    void SetObjective(glitch::core::vector3df &); // 0x12ae42
    int UpdateObjectiveIcon(); // 0x12ae62
    static void RemoveTarget(CGameObject *); // 0x12b390
    static void AddTarget(CGameObject *); // 0x12b3ae
    void FadeIn(); // 0x12b3cc
    void SetPosition(int, int); // 0x12b434
    void Update(); // 0x12b4a6
    void ClearTargets(); // 0x12b6f4

    glitch::core::vector3df m_unk_0; // +0x0
    std::set<CGameObject *> m_unk_C; // +0xC
    int m_unk_24; // +0x24
    float m_alpha; // +0x28
    bool m_unk_2C; // +0x2C
    bool m_unk_2D; // +0x2D
    bool m_unk_2E; // +0x2E
    FlashCharacter m_unk_30; // +0x30
    FlashCharacter m_unk_58; // +0x58
    FlashCharacter m_unk_80; // +0x80
    FlashCharacter m_unk_A8; // +0xA8
    FlashCharacter m_unk_D0; // +0xD0
    FlashCharacter m_unk_F8; // +0xF8
    FlashCharacter m_unk_120; // +0x120
    FlashCharacter m_unk_148; // +0x148
    FlashCharacter m_unk_170; // +0x170
    std::vector<FlashCharacter> m_unk_198; // +0x198
    bool m_unk_1A4; // +0x1A4
    char pad_1A5[3]; // +0x1A5
};
SIZE_IS(HudRadar, 0x1A8); // estimated
AT(HudRadar, m_unk_0, 0x0);
AT(HudRadar, m_unk_80, 0x80);
AT(HudRadar, m_unk_1A4, 0x1A4);
