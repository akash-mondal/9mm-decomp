#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuWidget.h"

// size 0x14
struct IgmButtonsMp : MenuWidget {
    IgmButtonsMp() : MenuWidget("widgetButtonsmp") {}
    HEADER_INLINE virtual ~IgmButtonsMp() HEADER_EMPTY_BODY // slot +0x00 0x46904
};
SIZE_IS(IgmButtonsMp, 0x14);
