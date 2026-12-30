#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuWidget.h"

// size 0x14
struct SelectDifficultyWidget : MenuWidget {
    HEADER_INLINE virtual ~SelectDifficultyWidget() HEADER_EMPTY_BODY // slot +0x00 0x50694

    SelectDifficultyWidget(); // 0x4fff4
};
SIZE_IS(SelectDifficultyWidget, 0x14);
