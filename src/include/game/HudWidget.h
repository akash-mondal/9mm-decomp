#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuWidget.h"
#include "game/RenderFX.h"

// size 0x14
struct HudWidget : MenuWidget {
    HudWidget() : MenuWidget("widgetHUD") {}
    HEADER_INLINE virtual ~HudWidget() HEADER_EMPTY_BODY // slot +0x00 0x46ece
    HEADER_INLINE virtual void OnEvent(RenderFX::Event &); // slot +0x1C 0x45c1a
};
SIZE_IS(HudWidget, 0x14);
