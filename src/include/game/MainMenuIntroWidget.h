#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuWidget.h"

// size 0x14
struct MainMenuIntroWidget : MenuWidget {
    HEADER_INLINE virtual ~MainMenuIntroWidget() HEADER_EMPTY_BODY // slot +0x00 0x50216

    MainMenuIntroWidget(); // 0x4fc04
};
SIZE_IS(MainMenuIntroWidget, 0x14);
