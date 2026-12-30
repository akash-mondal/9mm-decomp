#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuWidget.h"

// size 0x14
struct MainMenuConfirmWidget : MenuWidget {
    HEADER_INLINE virtual ~MainMenuConfirmWidget() HEADER_EMPTY_BODY // slot +0x00 0x50580

    MainMenuConfirmWidget(); // 0x4ff22
};
SIZE_IS(MainMenuConfirmWidget, 0x14);
