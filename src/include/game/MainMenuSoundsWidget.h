#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuWidget.h"

// size 0x14
struct MainMenuSoundsWidget : MenuWidget {
    HEADER_INLINE virtual ~MainMenuSoundsWidget() HEADER_EMPTY_BODY // slot +0x00 0x504c8

    MainMenuSoundsWidget(); // 0x4fea4
};
SIZE_IS(MainMenuSoundsWidget, 0x14);
