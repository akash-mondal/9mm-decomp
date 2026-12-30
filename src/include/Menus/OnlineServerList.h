#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuState.h"

namespace Menus {
// size 0xE0
struct __attribute__((visibility("hidden"))) OnlineServerList : MenuState {
    virtual ~OnlineServerList(); // slot +0x00 0x1a4e7c
    virtual void GotFocus(); // slot +0x14 0x1a613c
    virtual void LostFocus(); // slot +0x18 0x1a4de2
    virtual void Update(); // slot +0x1C 0x1a6026
    virtual bool Notify(const MenuWidget *, int); // slot +0x3C 0x1a4a36
    virtual void HandleEvent(const SEventInfo &); // slot +0x40 0x1a59a0
    virtual void FocusUpperControl(); // slot +0x58 0x1a4a40
    virtual void FocusLowerControl(); // slot +0x5C 0x1a4a46
    virtual void FocusRightControl(); // slot +0x60 0x1a51b2
    virtual void FocusLeftControl(); // slot +0x64 0x1a5174
    virtual void HandleMouseMoveEvent(const SEventInfo &); // slot +0x84 0x1a4a4c

    OnlineServerList(); // 0x1a4e9c
    void ShowTexts(); // 0x1a4a74
    void LocalizePage(); // 0x1a4b78
    int GetSelectedGame(); // 0x1a51f2
    void DeterminePageCount(); // 0x1a5274
    void ShowTablePage(); // 0x1a533e

    FlashJoinGameTable *m_flashJoinGameTable; // +0xC4
    int m_unk_C8; // +0xC8
    int m_unk_CC; // +0xCC
    int m_unk_D0; // +0xD0
    int m_unk_D4; // +0xD4
    bool m_unk_D8; // +0xD8
    int m_unk_DC; // +0xDC
};
}
SIZE_IS(Menus::OnlineServerList, 0xE0);
AT(Menus::OnlineServerList, m_flashJoinGameTable, 0xC4);
AT(Menus::OnlineServerList, m_unk_D0, 0xD0);
AT(Menus::OnlineServerList, m_unk_DC, 0xDC);
