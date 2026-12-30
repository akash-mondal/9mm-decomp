#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuWidget.h"

// size 0x14
struct OnlineConnectWidget : MenuWidget {
    HEADER_INLINE virtual ~OnlineConnectWidget() HEADER_EMPTY_BODY // slot +0x00 0x5032a

    OnlineConnectWidget(); // 0x4fd00
};
SIZE_IS(OnlineConnectWidget, 0x14);
