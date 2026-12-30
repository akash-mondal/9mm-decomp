#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuWidget.h"

// size 0x14
struct IgmSummaryScreenWidget : MenuWidget {
    IgmSummaryScreenWidget() : MenuWidget("widgetSummary") {}
    HEADER_INLINE virtual ~IgmSummaryScreenWidget() HEADER_EMPTY_BODY // slot +0x00 0x465f8
};
SIZE_IS(IgmSummaryScreenWidget, 0x14);
