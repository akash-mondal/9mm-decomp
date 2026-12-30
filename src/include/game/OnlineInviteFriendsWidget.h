#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuWidget.h"

// size 0x14
struct OnlineInviteFriendsWidget : MenuWidget {
    OnlineInviteFriendsWidget() : MenuWidget("widgetFriendsigm") {}
    HEADER_INLINE virtual ~OnlineInviteFriendsWidget(); // slot +0x00 0x469a0
};
SIZE_IS(OnlineInviteFriendsWidget, 0x14);
