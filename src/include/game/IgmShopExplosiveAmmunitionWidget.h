#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuWidget.h"

// size 0x14
struct IgmShopExplosiveAmmunitionWidget : MenuWidget {
    IgmShopExplosiveAmmunitionWidget() : MenuWidget("widetExplosiveammunition") {}
    HEADER_INLINE virtual ~IgmShopExplosiveAmmunitionWidget() HEADER_EMPTY_BODY // slot +0x00 0x46646
};
SIZE_IS(IgmShopExplosiveAmmunitionWidget, 0x14);
