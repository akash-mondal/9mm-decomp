#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/FlashCharacter.h"
#include "game/FlashEventableObject.h"
#include "glitch/core/rect.h"

// size 0x7C
struct QuickTapButton : FlashEventableObject {
    virtual ~QuickTapButton(); // slot +0x04 0x152c90
    virtual void Move(int, int); // slot +0x0C 0x152a6e
    virtual bool IsPointIn(int, int) const; // slot +0x10 0x152df4
    virtual void Update(); // slot +0x14 0x152b44
    virtual void SetPos(int, int); // slot +0x18 0x152ada
    virtual glitch::core::position2d<int> GetPos() const; // slot +0x1C 0x152a9e
    virtual void OnStateChange(FlashEventableObject::eState); // slot +0x28 0x152e5c

    QuickTapButton(int, int, int); // 0x152ce4
    void SetVisible(bool); // 0x152a74
    void SetTapCount(int); // 0x152b7a
    void Reset(); // 0x152c18

    FlashCharacter m_unk_10; // +0x10
    FlashCharacter m_unk_38; // +0x38
    glitch::core::recti m_unk_60; // +0x60
    int m_unk_70; // +0x70
    int m_unk_74; // +0x74
    bool m_unk_78; // +0x78
};
SIZE_IS(QuickTapButton, 0x7C);
AT(QuickTapButton, m_unk_10, 0x10);
AT(QuickTapButton, m_unk_70, 0x70);
AT(QuickTapButton, m_unk_78, 0x78);
