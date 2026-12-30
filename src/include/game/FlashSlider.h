#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/FlashCharacter.h"
#include "game/FlashEventableObject.h"

// size 0x74
struct FlashSlider : FlashEventableObject {
    virtual ~FlashSlider(); // slot +0x04 0x664fe
    HEADER_INLINE virtual void Move(int, int); // slot +0x0C 0x668dc
    virtual bool IsPointIn(int, int) const; // slot +0x10 0x66628
    virtual void Update(); // slot +0x14 0x666d8
    virtual void SetPos(int, int); // slot +0x18 0x667e6
    virtual glitch::core::position2d<int> GetPos() const; // slot +0x1C 0x667a4

    FlashSlider(const char *, const char *, int, int); // 0x66552
    float FloatValue() const; // 0x66462
    bool IsValueValid() const; // 0x66482
    FlashCharacter &GetCharacterBG(); // 0x66494
    FlashCharacter &GetCharacter(); // 0x664a0
    glitch::core::recti GetBounds() const; // 0x666b4
    void SetValue(int); // 0x666fc
    void SetBounds(const glitch::core::recti &); // 0x66854

    int m_unk_10; // +0x10
    int m_unk_14; // +0x14
    int m_unk_18; // +0x18
    int m_unk_1C; // +0x1C
    FlashCharacter m_unk_20; // +0x20
    FlashCharacter m_unk_48; // +0x48
    int m_unk_70; // +0x70
};
SIZE_IS(FlashSlider, 0x74);
