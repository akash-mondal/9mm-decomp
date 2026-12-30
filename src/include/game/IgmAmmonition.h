#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuWidget.h"

// size 0x14
struct IgmAmmonition : MenuWidget {
    IgmAmmonition() : MenuWidget("widgetAmmunition") {}
    HEADER_INLINE virtual ~IgmAmmonition() HEADER_EMPTY_BODY // slot +0x00 0x46a3c
};
SIZE_IS(IgmAmmonition, 0x14);
