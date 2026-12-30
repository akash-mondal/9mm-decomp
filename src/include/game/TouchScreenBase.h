#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IUpdatable.h"

// size about 0x14 (never allocated alone)
struct TouchScreenBase : IUpdatable {
    virtual ~TouchScreenBase(); // slot +0x00 0x7db8
    virtual void update(float); // slot +0x08 0x7d8e
    virtual void touchBegan(const glitch::core::position2d<short> &, long); // slot +0x0C 0x7fa0
    virtual void touchMoved(const glitch::core::position2d<short> &, long); // slot +0x10 0x7dc6
    virtual void touchEnded(const glitch::core::position2d<short> &, long); // slot +0x14 0x80f8
    virtual void touchCancelled(const glitch::core::position2d<short> &, long); // slot +0x18 0x7eca
    HEADER_INLINE virtual void setRect(const glitch::core::rect<short> &); // slot +0x1C 0x81ce
    HEADER_INLINE virtual void ResetTouch(); // slot +0x20 0x81f8
    virtual bool IsTouchInside(const glitch::core::position2d<short> &); // slot +0x24 0x7e98
    HEADER_INLINE virtual bool AllowBackgroundTouch(); // slot +0x28 0x81fe

    TouchScreenBase(E_TouchPriority); // 0x7d5e

    E_TouchPriority m_unk_4; // +0x4
    short m_rect; // +0x8
    short m_unk_A; // +0xA
    short m_unk_C; // +0xC
    short m_unk_E; // +0xE
    bool m_unk_10; // +0x10
    char pad_11[3]; // +0x11
};
SIZE_IS(TouchScreenBase, 0x14); // estimated
AT(TouchScreenBase, m_unk_4, 0x4);
AT(TouchScreenBase, m_unk_C, 0xC);
AT(TouchScreenBase, m_unk_10, 0x10);
