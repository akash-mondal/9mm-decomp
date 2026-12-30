#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/FlashCharacter.h"
#include "game/FlashEventableObject.h"
#include "glitch/core/rect.h"

// size 0x74
struct StanceButton : FlashEventableObject {
    virtual ~StanceButton(); // slot +0x04 0x78a7a
    virtual void Move(int, int); // slot +0x0C 0x788d8
    virtual bool IsPointIn(int, int) const; // slot +0x10 0x7894c
    virtual void Update(); // slot +0x14 0x788de
    virtual void SetPos(int, int); // slot +0x18 0x789fa
    virtual glitch::core::position2d<int> GetPos() const; // slot +0x1C 0x78be2
    virtual void OnStateChange(FlashEventableObject::eState); // slot +0x28 0x78ab6
    virtual glitch::core::recti &GetBounds(); // slot +0x2C 0x788e4
    virtual void SetBounds(glitch::core::recti *, int, int); // slot +0x30 0x788f0

    StanceButton(const char *, const char *, int); // 0x78c1c
    void SetPos(int, int, bool); // 0x78976
    void Hide(); // 0x789c4
    void SetCrouching(bool, bool); // 0x78bce

    FlashCharacter m_unk_10; // +0x10
    FlashCharacter m_unk_38; // +0x38
    bool m_unk_60; // +0x60
    glitch::core::recti m_bounds; // +0x64
};
SIZE_IS(StanceButton, 0x74);
AT(StanceButton, m_unk_10, 0x10);
AT(StanceButton, m_bounds, 0x64);
