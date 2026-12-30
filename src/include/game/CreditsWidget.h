#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuWidget.h"

// size 0x14
struct CreditsWidget : MenuWidget {
    HEADER_INLINE virtual ~CreditsWidget() HEADER_EMPTY_BODY // slot +0x00 0x505ae

    CreditsWidget(); // 0x4ff4c
};
SIZE_IS(CreditsWidget, 0x14);
