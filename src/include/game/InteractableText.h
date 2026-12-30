#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/FlashEventableObject.h"
#include "glitch/core/rect.h"

// size 0x30
struct InteractableText : FlashEventableObject {
    virtual ~InteractableText(); // slot +0x04 0x79d40
    virtual void Move(int, int); // slot +0x0C 0x7990c
    virtual bool IsPointIn(int, int) const; // slot +0x10 0x79912
    virtual void Update(); // slot +0x14 0x79ab0
    virtual void SetPos(int, int); // slot +0x18 0x79cc2
    virtual glitch::core::position2d<int> GetPos() const; // slot +0x1C 0x79b1c

    InteractableText(const char *, const char *, const char *, int); // 0x79dea
    void Hide(); // 0x7993c
    void Show(); // 0x799e4
    void GetPos(int &, int &) const; // 0x79aea
    void SetText(const char *, bool, bool); // 0x79b54

    glitch::core::recti m_unk_10; // +0x10
    std::string m_unk_20; // +0x20
    std::string m_unk_24; // +0x24
    std::string m_unk_28; // +0x28
    bool m_unk_2C; // +0x2C
};
SIZE_IS(InteractableText, 0x30);
AT(InteractableText, m_unk_10, 0x10);
AT(InteractableText, m_unk_24, 0x24);
AT(InteractableText, m_unk_2C, 0x2C);
