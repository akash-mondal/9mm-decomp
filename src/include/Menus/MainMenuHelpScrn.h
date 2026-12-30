#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/FlashCharacter.h"
#include "game/MenuState.h"

namespace Menus {
// size 0x124
struct MainMenuHelpScrn : MenuState {
    virtual ~MainMenuHelpScrn(); // slot +0x00 0x1afc84
    virtual void GotFocus(); // slot +0x14 0x1b097a
    virtual void LostFocus(); // slot +0x18 0x1afd04
    virtual void Update(); // slot +0x1C 0x1afbe8
    virtual bool Notify(const MenuWidget *, int); // slot +0x3C 0x1afbca
    virtual void HandleEvent(const SEventInfo &); // slot +0x40 0x1b074a
    virtual void FocusUpperControl(); // slot +0x58 0x1afbde
    virtual void FocusLowerControl(); // slot +0x5C 0x1afbd4
    virtual void FocusRightControl(); // slot +0x60 0x1b069e
    virtual void FocusLeftControl(); // slot +0x64 0x1b0592

    MainMenuHelpScrn(); // 0x1b1338
    void FormatHelpString(char *, int, int); // 0x1afd54
    void DisplayHelpMessage(int); // 0x1b02bc
    void GoBackward(); // 0x1b0542
    void GoForward(); // 0x1b063e
    void InitHelpMessages(); // 0x1b0a86

    FlashCharacter m_unk_C4; // +0xC4
    FlashCharacter m_unk_EC; // +0xEC
    int m_unk_114; // +0x114
    std::vector<std::vector<int> > m_unk_118; // +0x118
};
}
SIZE_IS(Menus::MainMenuHelpScrn, 0x124);
AT(Menus::MainMenuHelpScrn, m_unk_C4, 0xC4);
AT(Menus::MainMenuHelpScrn, m_unk_118, 0x118);
