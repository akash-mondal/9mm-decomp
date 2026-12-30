#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuWidget.h"

// size 0x14
struct OptionsWidget : MenuWidget {
    HEADER_INLINE virtual ~OptionsWidget(); // slot +0x00 0x50244

    OptionsWidget(); // 0x4fc2e
};
SIZE_IS(OptionsWidget, 0x14);
