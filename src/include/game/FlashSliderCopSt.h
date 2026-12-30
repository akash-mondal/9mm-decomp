#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/FlashCharacter.h"
#include "game/FlashSlider.h"

// size 0xA0
struct FlashSliderCopSt : FlashSlider {
    virtual ~FlashSliderCopSt(); // slot +0x04 0x14d05a
    virtual void Update(); // slot +0x14 0x14cf28
    virtual void SetPos(int, int); // slot +0x18 0x14d0a8

    FlashSliderCopSt(const char *, const char *, const char *, int, int, int); // 0x14d1a6
    void UpdateSliderText(); // 0x14ce98
    void UpdateSliderPosition(); // 0x14d138

    FlashCharacter m_unk_74; // +0x74
    int m_unk_9C; // +0x9C
};
SIZE_IS(FlashSliderCopSt, 0xA0);
AT(FlashSliderCopSt, m_unk_10, 0x10);
AT(FlashSliderCopSt, m_unk_20, 0x20);
AT(FlashSliderCopSt, m_unk_9C, 0x9C);
