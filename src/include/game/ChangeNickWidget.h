#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuWidget.h"

// size 0x14
struct ChangeNickWidget : MenuWidget {
    HEADER_INLINE virtual ~ChangeNickWidget() HEADER_EMPTY_BODY // slot +0x00 0x506f0

    ChangeNickWidget(); // 0x50072
};
SIZE_IS(ChangeNickWidget, 0x14);
