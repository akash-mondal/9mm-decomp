#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuWidget.h"

// size 0x14
struct IgmWeaponSelect : MenuWidget {
    IgmWeaponSelect() : MenuWidget("widgetWeaponSelect") {}
    HEADER_INLINE virtual ~IgmWeaponSelect() HEADER_EMPTY_BODY // slot +0x00 0x469ee
};
SIZE_IS(IgmWeaponSelect, 0x14);
