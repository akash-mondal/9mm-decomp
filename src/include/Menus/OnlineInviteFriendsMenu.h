#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuState.h"

namespace Menus {
// size 0xDC
struct OnlineInviteFriendsMenu : MenuState {
    virtual ~OnlineInviteFriendsMenu(); // slot +0x00 0x17b534
    virtual void GotFocus(); // slot +0x14 0x17b234
    virtual void LostFocus(); // slot +0x18 0x17a2ac
    virtual void Update(); // slot +0x1C 0x17a1be
    virtual bool Notify(const MenuWidget *, int); // slot +0x3C 0x179e9a
    virtual void HandleEvent(const SEventInfo &); // slot +0x40 0x17ae0a
    virtual void FocusUpperControl(); // slot +0x58 0x17a3b8
    virtual void FocusLowerControl(); // slot +0x5C 0x17a306
    virtual void FocusRightControl(); // slot +0x60 0x17a1c8
    virtual void FocusLeftControl(); // slot +0x64 0x17a23a

    OnlineInviteFriendsMenu(); // 0x17b584
    void DeselectOne(); // 0x179eba
    void DeterminePageCount(); // 0x179f34
    void ClearScreen(); // 0x17a02c
    std::string IntToString(int); // 0x17a14c
    int GetSelectedFriendIndex(int); // 0x17a46a
    void SelectOne(int); // 0x17a51a
    void ShowFriendsPage(); // 0x17a734

    std::vector<sInviteFieldData> m_unk_C4; // +0xC4
    int m_unk_D0; // +0xD0
    int m_unk_D4; // +0xD4
    int m_unk_D8; // +0xD8
};
}
SIZE_IS(Menus::OnlineInviteFriendsMenu, 0xDC);
AT(Menus::OnlineInviteFriendsMenu, m_unk_C4, 0xC4);
AT(Menus::OnlineInviteFriendsMenu, m_unk_D8, 0xD8);
