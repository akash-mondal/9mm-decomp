#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IEventRecv.h"
#include "game/SmoothValue.h"
#include "glitch/core/vector2d.h"

// index into m_controlEnabled
enum EPlayerControl {
    CONTROL_FIRE,
    CONTROL_RELOAD,
    CONTROL_AIM,
    CONTROL_ROLL,
    CONTROL_MELEE,
    CONTROL_SPRINT,
    CONTROL_CROUCH,
    CONTROL_INTERACT,
    CONTROL_PREVIOUS_WEAPON,
    CONTROL_NEXT_WEAPON,
    CONTROL_FORWARD,
    CONTROL_BACKWARD,
    CONTROL_LEFT,
    CONTROL_RIGHT,
    CONTROL_MENU,
    CONTROL_COUNT
};

// size about 0x160 (never allocated alone)
struct CPlayerControl : IEventRecv {
    virtual ~CPlayerControl(); // slot +0x00 0xcdd94
    virtual void onEvent(const IEvent *, const EventManager *); // slot +0x08 0xd18a8
    virtual void UpdateFromInput(int); // slot +0x0C 0xccdb2

    CPlayerControl(CGameObject *); // 0xcca16
    bool ControlActive(); // 0xcc4b8
    bool ControlMovementActive(); // 0xcc4e0
    bool ControlRunActive(); // 0xcc50a
    void RotateCameraTo(float, float); // 0xcc534
    static bool CheckForLookAround(void *); // 0xcc54e
    int RotateTo(float, int); // 0xcc59a
    void PitchTo(float, int); // 0xcc65c
    void PitchTo(const glitch::core::vector3df &, int); // 0xcc724
    int RotateTo(const glitch::core::vector3df &, int); // 0xcc79c
    int LookAt(const glitch::core::vector3df &, int); // 0xcc838
    void ResetControls(); // 0xcc842
    float GetSensitivityY(); // 0xccc5e
    float GetSensitivityX(); // 0xccd08
    void EnablePlayerRotate(bool); // 0xcd0fa
    void EnablePlayerControl(bool); // 0xcd4a8
    void HandleGamepadEvent(const EvJoystick *); // 0xcdec4
    void HandleKeyboardInput(const EvKeyboard *); // 0xcfa1a

    CGameObject *m_unk_4; // +0x4
    char pad_8[4]; // +0x8
    float m_unk_C; // +0xC
    float m_unk_10; // +0x10
    float m_unk_14; // +0x14
    float m_unk_18; // +0x18
    bool m_unk_1C; // +0x1C
    float m_unk_20; // +0x20
    float m_unk_24; // +0x24
    bool m_unk_28; // +0x28
    bool m_unk_29; // +0x29
    bool m_unk_2A; // +0x2A
    bool m_unk_2B; // +0x2B
    bool m_unk_2C; // +0x2C
    bool m_unk_2D; // +0x2D
    glitch::core::vector2d<int> m_unk_30; // +0x30, direction of the roll
    bool m_unk_38; // +0x38
    CGameObject *m_unk_3C; // +0x3C
    CGameObject *m_unk_40; // +0x40
    bool m_unk_44; // +0x44
    bool m_unk_45; // +0x45
    float m_unk_48; // +0x48
    float m_unk_4C; // +0x4C
    float m_unk_50; // +0x50
    float m_unk_54; // +0x54
    float m_unk_58; // +0x58
    float m_unk_5C; // +0x5C
    float m_unk_60; // +0x60
    float m_unk_64; // +0x64
    float m_unk_68; // +0x68
    float m_unk_6C; // +0x6C
    float m_unk_70; // +0x70
    float m_unk_74; // +0x74
    float m_unk_78; // +0x78
    bool m_unk_7C; // +0x7C
    SmoothValue<float> m_unk_80; // +0x80
    SmoothValue<float> m_unk_AC; // +0xAC
    std::list<float> m_unk_D8; // +0xD8
    std::list<float> m_unk_E0; // +0xE0
    std::list<float> m_unk_E8; // +0xE8
    bool m_unk_F0; // +0xF0
    bool m_unk_F1; // +0xF1
    bool m_controlEnabled[15]; // +0xF2, by EPlayerControl
    bool m_unk_101; // +0x101
    int m_unk_104; // +0x104, where the touch began
    int m_unk_108; // +0x108
    int m_unk_10C; // +0x10C, where the touch ended
    int m_unk_110; // +0x110
    int m_unk_114; // +0x114
    int m_unk_118; // +0x118
    int m_unk_11C; // +0x11C
    int m_unk_120; // +0x120
    int m_unk_124; // +0x124
    float m_unk_128; // +0x128
    int m_unk_12C; // +0x12C
    int m_unk_130; // +0x130
    float m_unk_134; // +0x134
    int m_unk_138; // +0x138
    float m_unk_13C; // +0x13C
    float m_unk_140; // +0x140
    CComponentPlayerControl *m_componentLevelPool; // +0x144
    int m_unk_148; // +0x148
    int m_unk_14C; // +0x14C
    int m_unk_150; // +0x150
    float m_unk_154; // +0x154
    float m_unk_158; // +0x158
    bool m_unk_15C; // +0x15C
    bool m_unk_15D; // +0x15D
    bool m_unk_15E; // +0x15E
    char pad_15F[1]; // +0x15F
};
SIZE_IS(CPlayerControl, 0x160); // estimated
AT(CPlayerControl, m_unk_4, 0x4);
AT(CPlayerControl, m_unk_F1, 0xF1);
AT(CPlayerControl, m_unk_15E, 0x15E);
