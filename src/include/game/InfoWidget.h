#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuWidget.h"

// size 0x14
struct InfoWidget : MenuWidget {
    HEADER_INLINE virtual ~InfoWidget() HEADER_EMPTY_BODY // slot +0x00 0x50666

    InfoWidget(); // 0x4ffca
};
SIZE_IS(InfoWidget, 0x14);
