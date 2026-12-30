#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuWidget.h"

// size 0x14
struct IgmButtonsSp : MenuWidget {
    IgmButtonsSp() : MenuWidget("widgetButtonssp") {}
    HEADER_INLINE virtual ~IgmButtonsSp() HEADER_EMPTY_BODY // slot +0x00 0x46952
};
SIZE_IS(IgmButtonsSp, 0x14);
