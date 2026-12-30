#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/FlashCharacter.h"
#include "game/MenuState.h"

namespace Menus {
// size 0x124
struct IgmHelp : MenuState {
    virtual ~IgmHelp(); // slot +0x00 0x1b2696
    virtual void GotFocus(); // slot +0x14 0x1b3438
    virtual void LostFocus(); // slot +0x18 0x1b2716
    virtual void Update(); // slot +0x1C 0x1b25fa
    virtual bool Notify(const MenuWidget *, int); // slot +0x3C 0x1b25dc
    virtual void HandleEvent(const SEventInfo &); // slot +0x40 0x1b320e
    virtual void FocusUpperControl(); // slot +0x58 0x1b25f0
    virtual void FocusLowerControl(); // slot +0x5C 0x1b25e6
    virtual void FocusRightControl(); // slot +0x60 0x1b3162
    virtual void FocusLeftControl(); // slot +0x64 0x1b3056

    IgmHelp(); // 0x1b3e2c
    void FormatHelpString(char *, int, int); // 0x1b278c
    void DisplayHelpMessage(int); // 0x1b2cee
    void GoBackward(); // 0x1b3006
    void GoForward(); // 0x1b3102
    void InitHelpMessages(); // 0x1b357a

    FlashCharacter m_unk_C4; // +0xC4
    FlashCharacter m_unk_EC; // +0xEC
    int m_unk_114; // +0x114
    std::vector<std::vector<int> > m_unk_118; // +0x118
};
}
SIZE_IS(Menus::IgmHelp, 0x124);
AT(Menus::IgmHelp, m_unk_C4, 0xC4);
AT(Menus::IgmHelp, m_unk_118, 0x118);
