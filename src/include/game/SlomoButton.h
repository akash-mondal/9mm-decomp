#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/FlashCharacter.h"
#include "game/FlashEventableObject.h"
#include "glitch/core/rect.h"

// size 0x194
struct SlomoButton : FlashEventableObject {
    virtual ~SlomoButton(); // slot +0x04 0x731da
    virtual void Move(int, int); // slot +0x0C 0x72d0e
    virtual bool IsPointIn(int, int) const; // slot +0x10 0x72d7c
    virtual void Update(); // slot +0x14 0x7344a
    virtual void SetPos(int, int); // slot +0x18 0x72e1e
    virtual glitch::core::position2d<int> GetPos() const; // slot +0x1C 0x735c0
    virtual void OnStateChange(FlashEventableObject::eState); // slot +0x28 0x7330e
    virtual glitch::core::recti &GetBounds(); // slot +0x2C 0x72d14
    virtual void SetBounds(glitch::core::recti *, int, int); // slot +0x30 0x72d20

    SlomoButton(int); // 0x735fa
    void SetPos(int, int, bool); // 0x72da6
    void ResetDrag(); // 0x72dfa
    void Drag(int, int); // 0x72edc
    void Hide(); // 0x72fe8
    void Show(); // 0x73048

    glitch::core::recti m_bounds; // +0x10
    int m_unk_20; // +0x20
    int m_unk_24; // +0x24
    FlashCharacter m_unk_28; // +0x28
    FlashCharacter m_unk_50; // +0x50
    FlashCharacter m_unk_78; // +0x78
    FlashCharacter m_unk_A0; // +0xA0
    FlashCharacter m_unk_C8; // +0xC8
    FlashCharacter m_unk_F0; // +0xF0
    FlashCharacter m_unk_118; // +0x118
    FlashCharacter m_unk_140; // +0x140
    FlashCharacter m_unk_168; // +0x168
    float m_unk_190; // +0x190
};
SIZE_IS(SlomoButton, 0x194);
AT(SlomoButton, m_bounds, 0x10);
AT(SlomoButton, m_unk_A0, 0xA0);
AT(SlomoButton, m_unk_190, 0x190);
