#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuWidget.h"

// size 0x14
struct ServerListWidget : MenuWidget {
    HEADER_INLINE virtual ~ServerListWidget() HEADER_EMPTY_BODY // slot +0x00 0x5060a

    ServerListWidget(); // 0x4ffa0
};
SIZE_IS(ServerListWidget, 0x14);
