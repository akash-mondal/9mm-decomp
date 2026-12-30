#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuWidget.h"

// size 0x14
struct IgmHelpWidget : MenuWidget {
    IgmHelpWidget() : MenuWidget("wigdetHelpscreen") {}
    HEADER_INLINE virtual ~IgmHelpWidget() HEADER_EMPTY_BODY // slot +0x00 0x465aa
};
SIZE_IS(IgmHelpWidget, 0x14);
