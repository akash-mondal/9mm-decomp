#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuWidget.h"

// size 0x14
struct MpIgmWidget : MenuWidget {
    MpIgmWidget() : MenuWidget("widgetLobbydm") {}
    HEADER_INLINE virtual ~MpIgmWidget() HEADER_EMPTY_BODY // slot +0x00 0x46cac
};
SIZE_IS(MpIgmWidget, 0x14);
