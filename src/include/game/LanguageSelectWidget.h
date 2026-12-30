#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuWidget.h"

// size 0x14
struct LanguageSelectWidget : MenuWidget {
    HEADER_INLINE virtual ~LanguageSelectWidget() HEADER_EMPTY_BODY // slot +0x00 0x50552

    LanguageSelectWidget(); // 0x4fef8
};
SIZE_IS(LanguageSelectWidget, 0x14);
