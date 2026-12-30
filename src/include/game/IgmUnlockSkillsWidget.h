#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuWidget.h"

// size 0x14
struct IgmUnlockSkillsWidget : MenuWidget {
    IgmUnlockSkillsWidget() : MenuWidget("widgetUnlocksskills") {}
    HEADER_INLINE virtual ~IgmUnlockSkillsWidget() HEADER_EMPTY_BODY // slot +0x00 0x466e2
};
SIZE_IS(IgmUnlockSkillsWidget, 0x14);
