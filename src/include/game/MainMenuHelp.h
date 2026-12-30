#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuWidget.h"

// size 0x14
struct MainMenuHelp : MenuWidget {
    HEADER_INLINE virtual ~MainMenuHelp() HEADER_EMPTY_BODY // slot +0x00 0x5074c

    MainMenuHelp(); // 0x4fb32
};
SIZE_IS(MainMenuHelp, 0x14);
