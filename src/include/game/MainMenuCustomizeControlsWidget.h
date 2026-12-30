#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuWidget.h"

// size 0x14
struct MainMenuCustomizeControlsWidget : MenuWidget {
    HEADER_INLINE virtual ~MainMenuCustomizeControlsWidget() HEADER_EMPTY_BODY // slot +0x00 0x5049a

    MainMenuCustomizeControlsWidget(); // 0x4fe50
};
SIZE_IS(MainMenuCustomizeControlsWidget, 0x14);
