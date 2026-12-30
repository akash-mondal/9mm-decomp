#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuWidget.h"

// size 0x14
struct IgmDetectGamepadWidget : MenuWidget {
    IgmDetectGamepadWidget() : MenuWidget("widgetDetectGamepad") {}
    HEADER_INLINE virtual ~IgmDetectGamepadWidget() HEADER_EMPTY_BODY // slot +0x00 0x464c0
};
SIZE_IS(IgmDetectGamepadWidget, 0x14);
