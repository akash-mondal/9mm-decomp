#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuWidget.h"

// size 0x14
struct MainMenuControlsWidget : MenuWidget {
    virtual ~MainMenuControlsWidget(); // slot +0x00 0x5046c

    MainMenuControlsWidget(); // 0x4fe26
};
SIZE_IS(MainMenuControlsWidget, 0x14);
