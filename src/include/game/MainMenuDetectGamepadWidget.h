#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuWidget.h"

// size 0x14
struct MainMenuDetectGamepadWidget : MenuWidget {
    HEADER_INLINE virtual ~MainMenuDetectGamepadWidget() HEADER_EMPTY_BODY // slot +0x00 0x507a8

    MainMenuDetectGamepadWidget(); // 0x4fb86
};
SIZE_IS(MainMenuDetectGamepadWidget, 0x14);
