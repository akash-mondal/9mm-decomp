#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuWidget.h"

// size 0x14
struct CreateGameWidget : MenuWidget {
    HEADER_INLINE virtual ~CreateGameWidget() HEADER_EMPTY_BODY // slot +0x00 0x50386

    CreateGameWidget(); // 0x4fd54
};
SIZE_IS(CreateGameWidget, 0x14);
