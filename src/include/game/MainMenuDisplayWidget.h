#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuWidget.h"

// size 0x14
struct MainMenuDisplayWidget : MenuWidget {
    HEADER_INLINE virtual ~MainMenuDisplayWidget() HEADER_EMPTY_BODY // slot +0x00 0x5077a

    MainMenuDisplayWidget(); // 0x4fb5c
};
SIZE_IS(MainMenuDisplayWidget, 0x14);
