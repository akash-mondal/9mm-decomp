#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuWidget.h"

// size 0x14
struct IgmCustomizeControlsWidget : MenuWidget {
    IgmCustomizeControlsWidget() : MenuWidget("widgetIGMCustomizeKeyboard") {}
    HEADER_INLINE virtual ~IgmCustomizeControlsWidget() HEADER_EMPTY_BODY // slot +0x00 0x46c10
};
SIZE_IS(IgmCustomizeControlsWidget, 0x14);
