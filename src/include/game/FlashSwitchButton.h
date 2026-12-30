#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/FlashEventableObject.h"
#include "glitch/core/rect.h"

// size 0x2C
struct FlashSwitchButton : FlashEventableObject {
    virtual ~FlashSwitchButton(); // slot +0x04 0x54338
    virtual void Move(int, int); // slot +0x0C 0x53e92
    virtual bool IsPointIn(int, int) const; // slot +0x10 0x53eaa
    virtual void Update(); // slot +0x14 0x5404e
    virtual void SetPos(int, int); // slot +0x18 0x53f1c
    virtual glitch::core::position2d<int> GetPos() const; // slot +0x1C 0x53ed4
    virtual void SetBounds(int, int, int, int, bool); // slot +0x34 0x53faa

    FlashSwitchButton(bool, int, const char *, const char *); // 0x543b0
    bool IsOn() const; // 0x53e80
    void On(bool); // 0x53e98

    bool m_unk_10; // +0x10
    std::string m_unk_14; // +0x14
    std::string m_unk_18; // +0x18
    glitch::core::recti m_bounds; // +0x1C
};
SIZE_IS(FlashSwitchButton, 0x2C);
AT(FlashSwitchButton, m_unk_10, 0x10);
AT(FlashSwitchButton, m_unk_14, 0x14);
AT(FlashSwitchButton, m_unk_18, 0x18);
AT(FlashSwitchButton, m_bounds, 0x1C);
