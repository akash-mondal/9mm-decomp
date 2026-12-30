#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuState.h"

namespace Menus {
// size 0xF8
struct OnlineJoinFriendsMenu : MenuState {
    virtual ~OnlineJoinFriendsMenu(); // slot +0x00 0x19d0c4
    virtual void GotFocus(); // slot +0x14 0x19da18
    virtual void LostFocus(); // slot +0x18 0x19be98
    virtual void Update(); // slot +0x1C 0x19cf20
    virtual bool Notify(const MenuWidget *, int); // slot +0x3C 0x19bafc
    virtual void HandleEvent(const SEventInfo &); // slot +0x40 0x19c978
    virtual void FocusUpperControl(); // slot +0x58 0x19c028
    virtual void FocusLowerControl(); // slot +0x5C 0x19bece
    virtual void FocusRightControl(); // slot +0x60 0x19bf44
    virtual void FocusLeftControl(); // slot +0x64 0x19bfb6

    OnlineJoinFriendsMenu(); // 0x19d1c2
    void DeterminePageCount(); // 0x19bb06
    int GetSelectedFriendIndex(int); // 0x19bbb8
    void DeselectOne(); // 0x19bc3e
    void ClearScreen(); // 0x19bcb8
    void LeaveScreen(); // 0x19bdd4
    std::string IntToString(int); // 0x19be26
    void SelectOne(int); // 0x19c0a0
    void ProcessSelection(int); // 0x19c332
    void ShowFriendsPage(); // 0x19c46e

    std::vector<sFriendData> m_unk_C4; // +0xC4
    std::vector<sFieldData> m_unk_D0; // +0xD0
    std::vector<int> m_unk_DC; // +0xDC
    int m_unk_E8; // +0xE8
    int m_unk_EC; // +0xEC
    int m_unk_F0; // +0xF0
    bool m_unk_F4; // +0xF4
};
}
SIZE_IS(Menus::OnlineJoinFriendsMenu, 0xF8);
AT(Menus::OnlineJoinFriendsMenu, m_unk_C4, 0xC4);
AT(Menus::OnlineJoinFriendsMenu, m_unk_E8, 0xE8);
AT(Menus::OnlineJoinFriendsMenu, m_unk_F4, 0xF4);
