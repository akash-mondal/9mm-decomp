#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuWidget.h"

// size 0x14
struct MpOnlineAdvancedWidget : MenuWidget {
    HEADER_INLINE virtual ~MpOnlineAdvancedWidget() HEADER_EMPTY_BODY // slot +0x00 0x5043e

    MpOnlineAdvancedWidget(); // 0x4fdfc
};
SIZE_IS(MpOnlineAdvancedWidget, 0x14);
