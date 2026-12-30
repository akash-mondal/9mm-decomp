#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuWidget.h"

// size 0x14
struct OnlineLoginWidget : MenuWidget {
    HEADER_INLINE virtual ~OnlineLoginWidget() HEADER_EMPTY_BODY // slot +0x00 0x502ce

    OnlineLoginWidget(); // 0x4fcac
};
SIZE_IS(OnlineLoginWidget, 0x14);
