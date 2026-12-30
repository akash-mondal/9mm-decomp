#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuWidget.h"

// size 0x14
struct ConfrimForActionMenuWidget : MenuWidget {
    ConfrimForActionMenuWidget() : MenuWidget("widgetMeassagebox") {}
    HEADER_INLINE virtual ~ConfrimForActionMenuWidget() HEADER_EMPTY_BODY // slot +0x00 0x46e32
};
SIZE_IS(ConfrimForActionMenuWidget, 0x14);
