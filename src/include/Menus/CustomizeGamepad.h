#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IEventRecv.h"
#include "game/MenuState.h"

namespace Menus {
// size 0x138
struct CustomizeGamepad : MenuState, IEventRecv {
    virtual ~CustomizeGamepad(); // slot +0x00 0xa9020
    virtual int GotFocus(); // slot +0x14 0xa95ac
    virtual void LostFocus(); // slot +0x18 0xa93c8
    virtual int Update(); // slot +0x1C 0xa9002
    virtual bool Notify(const MenuWidget *, int); // slot +0x3C 0xa8dfc
    virtual int HandleEvent(const SEventInfo &); // slot +0x40 0xaa03c
    virtual void HandleKeyboardEvent(EvKeyboard *); // slot +0x4C 0xa8f1a
    virtual void FocusUpperControl(); // slot +0x58 0xa8e04
    virtual void FocusLowerControl(); // slot +0x5C 0xa8e5a
    virtual void FocusRightControl(); // slot +0x60 0xa8eb0
    virtual void FocusLeftControl(); // slot +0x64 0xa8f0c
    virtual unsigned int onEvent(const IEvent *, const EventManager *); // slot +0x98 0xa9f0c

    CustomizeGamepad(int); // 0xaa4aa
    void UpdateButtonImage(int); // 0xa8f32
    void UpdateButtonsImages(); // 0xa8f9c
    void EnterListenerMode(); // 0xa90d2
    bool IsValidButton(int) const; // 0xa92c2
    void Save(); // 0xa931c
    void Load(); // 0xa948e
    void SetDefaultControls(); // 0xa953a
    void ExitListenerMode(); // 0xa9ccc

    FlashButton *m_unk_C8; // +0xC8
    FlashButton *m_unk_CC; // +0xCC
    FlashButton *m_unk_D0; // +0xD0
    FlashButton *m_unk_D4; // +0xD4
    std::vector<FlashCharacter *> m_unk_D8; // +0xD8
    std::vector<FlashCharacter *> m_unk_E4; // +0xE4
    int m_unk_F0; // +0xF0
    int m_unk_F4; // +0xF4
    int m_unk_F8[15]; // +0xF8
    bool m_unk_134; // +0x134
};
}
SIZE_IS(Menus::CustomizeGamepad, 0x138);
AT(Menus::CustomizeGamepad, m_unk_C8, 0xC8);
AT(Menus::CustomizeGamepad, m_unk_E4, 0xE4);
AT(Menus::CustomizeGamepad, m_unk_134, 0x134);
