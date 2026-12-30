#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuWidget.h"

// size 0x14
struct MainMenuFlashScreenWidget : MenuWidget {
    HEADER_INLINE virtual ~MainMenuFlashScreenWidget() HEADER_EMPTY_BODY // slot +0x00 0x501e8

    MainMenuFlashScreenWidget(); // 0x4fbda
};
SIZE_IS(MainMenuFlashScreenWidget, 0x14);
