#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/FlashEventableObject.h"
#include "game/GyroscopeControl.h"

// size 0x38
struct RotateJoystick : FlashEventableObject, GyroscopeControl {
    struct SimpleEvent;
    // size 0xC
    struct SimpleEvent {

        int m_unk_0; // +0x0
        int m_unk_4; // +0x4
        int m_unk_8; // +0x8
    };
    virtual ~RotateJoystick(); // slot +0x04 0x631b0
    virtual void Move(int, int); // slot +0x0C 0x63106
    virtual bool IsPointIn(int, int) const; // slot +0x10 0x63208
    virtual void Update(); // slot +0x14 0x63100
    HEADER_INLINE virtual void SetPos(int, int); // slot +0x18 0x634f0
    virtual glitch::core::position2d<int> GetPos() const; // slot +0x1C 0x6310c
    virtual void onEvent(float, float, float, float, float, float); // slot +0x34 0x6323c

    RotateJoystick(); // 0x633f2
    void DettachMoveEvent(int); // 0x63140
    void AttachMoveEvent(int, int, int); // 0x6317c

    float m_unk_14; // +0x14
    float m_unk_18; // +0x18
    float m_unk_1C; // +0x1C
    int m_unk_20; // +0x20
    int m_unk_24; // +0x24
    int m_unk_28; // +0x28
    int m_unk_2C; // +0x2C
    std::list<RotateJoystick::SimpleEvent> m_unk_30; // +0x30
};
SIZE_IS(RotateJoystick, 0x38);
AT(RotateJoystick, m_unk_14, 0x14);
AT(RotateJoystick, m_unk_24, 0x24);
AT(RotateJoystick, m_unk_30, 0x30);
SIZE_IS(RotateJoystick::SimpleEvent, 0xC);
AT(RotateJoystick::SimpleEvent, m_unk_0, 0x0);
AT(RotateJoystick::SimpleEvent, m_unk_8, 0x8);
