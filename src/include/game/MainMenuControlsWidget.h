#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuWidget.h"

// size 0x14
struct MainMenuControlsWidget : MenuWidget {
    HEADER_INLINE virtual ~MainMenuControlsWidget() HEADER_EMPTY_BODY // slot +0x00 0x5046c

    MainMenuControlsWidget(); // 0x4fe26
};
SIZE_IS(MainMenuControlsWidget, 0x14);
