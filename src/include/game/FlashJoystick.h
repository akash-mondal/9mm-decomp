#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/FlashCharacter.h"
#include "game/FlashEventableObject.h"

// size 0xCC
struct FlashJoystick : FlashEventableObject {
    virtual ~FlashJoystick(); // slot +0x04 0x3fa00
    virtual void Move(int, int); // slot +0x0C 0x3fadc
    virtual bool IsPointIn(int, int) const; // slot +0x10 0x3fa8e
    virtual void Update(); // slot +0x14 0x3f7be
    virtual void SetPos(int, int); // slot +0x18 0x3fc26
    virtual glitch::core::position2d<int> GetPos() const; // slot +0x1C 0x3f57e
    virtual void OnStateChange(FlashEventableObject::eState); // slot +0x28 0x3f66a
    virtual void RaiseReleaseEvent(); // slot +0x34 0x3fe14
    virtual void RaiseMoveEvent(int, int); // slot +0x38 0x3f898

    FlashJoystick(const char *, const char *, const char *, const char *); // 0x3fe74
    void FadeOut(); // 0x3f548
    void SetAlpha(float); // 0x3f55a
    void SetLeftBoarder(int); // 0x3f56c
    void ForceActiveState(); // 0x3f596
    void ReturnToInitPos(); // 0x3f606
    void FadeIn(); // 0x3f776
    void SetPosition(int, int, bool); // 0x3fd16

    int m_unk_10; // +0x10
    int m_unk_14; // +0x14
    int m_unk_18; // +0x18
    FlashCharacter m_unk_1C; // +0x1C
    FlashCharacter m_unk_44; // +0x44
    FlashCharacter m_unk_6C; // +0x6C
    FlashCharacter m_unk_94; // +0x94
    int m_unk_BC; // +0xBC
    float m_alpha; // +0xC0
    int m_leftBoarder; // +0xC4
    int m_unk_C8; // +0xC8
};
SIZE_IS(FlashJoystick, 0xCC);
AT(FlashJoystick, m_unk_10, 0x10);
AT(FlashJoystick, m_unk_6C, 0x6C);
AT(FlashJoystick, m_unk_C8, 0xC8);
