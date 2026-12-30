#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuWidget.h"

// size 0x14
struct IgmCustomizeGamepadWidget : MenuWidget {
    IgmCustomizeGamepadWidget() : MenuWidget("widgetIGMCustomizeGamepad") {}
    HEADER_INLINE virtual ~IgmCustomizeGamepadWidget() HEADER_EMPTY_BODY // slot +0x00 0x4650e
};
SIZE_IS(IgmCustomizeGamepadWidget, 0x14);
