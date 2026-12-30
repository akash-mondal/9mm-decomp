#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuWidget.h"

// size 0x14
struct InGameMenuWidget : MenuWidget {
    InGameMenuWidget() : MenuWidget("widgetIGM") {}
    HEADER_INLINE virtual ~InGameMenuWidget() HEADER_EMPTY_BODY // slot +0x00 0x46e80
};
SIZE_IS(InGameMenuWidget, 0x14);
