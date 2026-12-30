#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IEventRecv.h"
#include "game/MenuState.h"

namespace Menus {
// size 0x154
struct MainMenuCustomizeControls : MenuState, IEventRecv {
    virtual ~MainMenuCustomizeControls(); // slot +0x00 0xa1768
    virtual void GotFocus(); // slot +0x14 0xa2afa
    virtual void LostFocus(); // slot +0x18 0xa1ffc
    virtual void Update(); // slot +0x1C 0xa170c
    virtual bool Notify(const MenuWidget *, int); // slot +0x3C 0xa13a6
    virtual void HandleEvent(const SEventInfo &); // slot +0x40 0xa2826
    virtual void HandleKeyboardEvent(EvKeyboard *); // slot +0x4C 0xa2280
    virtual void FocusUpperControl(); // slot +0x58 0xa1432
    virtual void FocusLowerControl(); // slot +0x5C 0xa1488
    virtual void FocusRightControl(); // slot +0x60 0xa14de
    virtual void FocusLeftControl(); // slot +0x64 0xa153a
    virtual void onEvent(const IEvent *, const EventManager *); // slot +0x98 0xa26a6

    MainMenuCustomizeControls(); // 0xa179e
    bool IsValidKeycode(int) const; // 0xa13b0
    void UpdateButtonText(int, const char *); // 0xa1548
    void Load(); // 0xa1660
    void EnterKeyMode(); // 0xa207c
    void Save(); // 0xa21d4
    void ExitKeyMode(); // 0xa24da
    void SetDefaultControls(); // 0xa278a

    const char *m_unk_C8[15]; // +0xC8
    int m_unk_104[15]; // +0x104
    int m_unk_140; // +0x140
    bool m_unk_144; // +0x144
    bool m_unk_145; // +0x145
    FlashButton *m_unk_148; // +0x148
    FlashButton *m_unk_14C; // +0x14C
    FlashButton *m_unk_150; // +0x150
};
}
SIZE_IS(Menus::MainMenuCustomizeControls, 0x154);
AT(Menus::MainMenuCustomizeControls, m_unk_C8, 0xC8);
AT(Menus::MainMenuCustomizeControls, m_unk_145, 0x145);
AT(Menus::MainMenuCustomizeControls, m_unk_150, 0x150);
