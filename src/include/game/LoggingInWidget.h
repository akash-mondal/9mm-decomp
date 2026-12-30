#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuWidget.h"

// size 0x14
struct LoggingInWidget : MenuWidget {
    HEADER_INLINE virtual ~LoggingInWidget() HEADER_EMPTY_BODY // slot +0x00 0x50638

    LoggingInWidget(); // 0x50048
};
SIZE_IS(LoggingInWidget, 0x14);
