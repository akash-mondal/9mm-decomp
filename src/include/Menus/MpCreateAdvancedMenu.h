#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuState.h"

namespace Menus {
// size 0xD0
struct MpCreateAdvancedMenu : MenuState {
    virtual ~MpCreateAdvancedMenu(); // slot +0x00 0x13b8b8
    virtual void GotFocus(); // slot +0x14 0x13da76
    virtual void LostFocus(); // slot +0x18 0x13b810
    virtual void Update(); // slot +0x1C 0x13b806
    virtual bool Notify(const MenuWidget *, int); // slot +0x3C 0x13b71e
    virtual void HandleEvent(const SEventInfo &); // slot +0x40 0x13d250
    virtual void FocusUpperControl(); // slot +0x58 0x13ccc8
    virtual void FocusLowerControl(); // slot +0x5C 0x13cc48
    virtual void FocusRightControl(); // slot +0x60 0x13b726
    virtual void FocusLeftControl(); // slot +0x64 0x13b77a
    virtual void HandleMouseMoveEvent(const SEventInfo &); // slot +0x84 0x13b788

    MpCreateAdvancedMenu(); // 0x13c008
    void SetAdvancedScreenDefautls(); // 0x13cd54

    int m_unk_C4; // +0xC4
    int m_unk_C8; // +0xC8
    int m_unk_CC; // +0xCC
};
}
SIZE_IS(Menus::MpCreateAdvancedMenu, 0xD0);
AT(Menus::MpCreateAdvancedMenu, m_unk_C4, 0xC4);
AT(Menus::MpCreateAdvancedMenu, m_unk_CC, 0xCC);
