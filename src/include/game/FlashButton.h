#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/FlashCharacter.h"
#include "game/FlashEventableObject.h"
#include "glitch/core/rect.h"

// size 0x7C
struct FlashButton : FlashEventableObject {
    HEADER_INLINE virtual bool IsFlashButtonInstance() const; // slot +0x00 0x520fa
    virtual ~FlashButton(); // slot +0x04 0x51cf4
    virtual void Move(int, int); // slot +0x0C 0x518cc
    virtual bool IsPointIn(int, int) const; // slot +0x10 0x518f6
    virtual void Update(); // slot +0x14 0x51e62
    virtual void SetPos(int, int); // slot +0x18 0x51ba8
    virtual glitch::core::position2d<int> GetPos() const; // slot +0x1C 0x51e28
    virtual void OnStateChange(FlashEventableObject::eState); // slot +0x28 0x51b1e
    virtual glitch::core::recti &GetBounds(); // slot +0x2C 0x518ea
    virtual void SetBounds(glitch::core::recti *, int, int); // slot +0x30 0x51d48
    virtual void LocalizeButton(); // slot +0x34 0x5193a

    FlashButton(const char *, int, const char *, int, bool, bool); // 0x51ea0
    void SetBounds(const glitch::core::recti &); // 0x5187a
    void FillCache(); // 0x5189c
    void SetVisible(bool); // 0x518a2
    static bool IsButtonPressed(void *); // 0x518d2
    bool AnimationPlaying(); // 0x51920
    void HandleStateChange(FlashEventableObject::eState); // 0x51a0a
    void SetEnable(bool); // 0x51b46
    void GetPos(int &, int &) const; // 0x51b96
    void SetBounds(int, int, int, int, bool); // 0x51c28
    void SetPos(int, int, bool); // 0x51da4
    void SetText(int); // 0x51fd2

    bool m_unk_10; // +0x10
    FlashCharacter m_unk_14; // +0x14
    FlashCharacter m_unk_3C; // +0x3C
    glitch::core::recti m_bounds; // +0x64
    int m_unk_74; // +0x74
    unsigned char m_unk_78; // +0x78
    bool m_unk_79; // +0x79
    char pad_7A[2]; // +0x7A
};
SIZE_IS(FlashButton, 0x7C);
AT(FlashButton, m_unk_10, 0x10);
AT(FlashButton, m_bounds, 0x64);
AT(FlashButton, m_unk_79, 0x79);
