#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuState.h"

namespace Menus {
// size 0x114
struct LanguageSelectMenu : MenuState {
    virtual ~LanguageSelectMenu(); // slot +0x00 0x17c666
    virtual void GotFocus(); // slot +0x14 0x17cc2c
    virtual void LostFocus(); // slot +0x18 0x17cfc4
    virtual void Update(); // slot +0x1C 0x17cdc8
    virtual bool Notify(const MenuWidget *, int); // slot +0x3C 0x17c444
    virtual void HandleEvent(const SEventInfo &); // slot +0x40 0x17d04a
    virtual void FocusUpperControl(); // slot +0x58 0x17c522
    virtual void FocusLowerControl(); // slot +0x5C 0x17c44e
    virtual void FocusRightControl(); // slot +0x60 0x17c4a2
    virtual void FocusLeftControl(); // slot +0x64 0x17c4e2

    LanguageSelectMenu(); // 0x17c686
    void ShowHighlight(int); // 0x17c580

    bool m_unk_C1; // +0xC1
    bool m_unk_C2; // +0xC2
    bool m_unk_C3; // +0xC3
    // for each language the button that the keys left and right select
    struct Neighbours
    {
        int left;
        int right;
    };
    Neighbours m_unk_C4[10]; // +0xC4
};
}
SIZE_IS(Menus::LanguageSelectMenu, 0x114);
AT(Menus::LanguageSelectMenu, m_unk_C1, 0xC1);
