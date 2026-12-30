#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size not seen
struct UIHint {
    ~UIHint(); // 0x77784
    UIHint(); // 0x777f4
    void HideAll(); // 0x7778a
    void ShowUIHint(int, bool); // 0x777fe
};
