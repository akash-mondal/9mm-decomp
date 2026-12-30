#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuWidget.h"

// size 0x14
struct MainMenuIntroFirstStartWidget : MenuWidget {
    HEADER_INLINE virtual ~MainMenuIntroFirstStartWidget() HEADER_EMPTY_BODY // slot +0x00 0x5071e

    MainMenuIntroFirstStartWidget(); // 0x5009c
};
SIZE_IS(MainMenuIntroFirstStartWidget, 0x14);
