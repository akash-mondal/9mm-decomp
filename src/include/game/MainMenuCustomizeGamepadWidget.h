#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuWidget.h"

// size 0x14
struct MainMenuCustomizeGamepadWidget : MenuWidget {
    HEADER_INLINE virtual ~MainMenuCustomizeGamepadWidget() HEADER_EMPTY_BODY // slot +0x00 0x507d6

    MainMenuCustomizeGamepadWidget(); // 0x4fbb0
};
SIZE_IS(MainMenuCustomizeGamepadWidget, 0x14);
