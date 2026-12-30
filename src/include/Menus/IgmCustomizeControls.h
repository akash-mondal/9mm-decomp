#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IEventRecv.h"
#include "game/MenuState.h"

namespace Menus {
// size 0x154
struct IgmCustomizeControls : MenuState, IEventRecv {
    virtual ~IgmCustomizeControls(); // slot +0x00 0x9f610
    virtual void GotFocus(); // slot +0x14 0xa083c
    virtual void LostFocus(); // slot +0x18 0x9fea4
    virtual void Update(); // slot +0x1C 0x9f5b4
    virtual bool Notify(const MenuWidget *, int); // slot +0x3C 0x9f0ee
    virtual void HandleEvent(const SEventInfo &); // slot +0x40 0xa0576
    virtual void HandleKeyboardEvent(EvKeyboard *); // slot +0x4C 0x9ffd0
    virtual void FocusUpperControl(); // slot +0x58 0x9f17a
    virtual void FocusLowerControl(); // slot +0x5C 0x9f1d0
    virtual void FocusRightControl(); // slot +0x60 0x9f226
    virtual void FocusLeftControl(); // slot +0x64 0x9f282
    virtual void onEvent(const IEvent *, const EventManager *); // slot +0x98 0xa03f6

    IgmCustomizeControls(); // 0x9f646
    bool IsValidKeycode(int) const; // 0x9f0f8
    void UpdateButtonText(int, const char *); // 0x9f290
    void EnterKeyMode(); // 0x9f3a8
    void Load(); // 0x9f508
    void Save(); // 0x9ff24
    void ExitKeyMode(); // 0xa022a
    void SetDefaultControls(); // 0xa04da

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
SIZE_IS(Menus::IgmCustomizeControls, 0x154);
AT(Menus::IgmCustomizeControls, m_unk_C8, 0xC8);
AT(Menus::IgmCustomizeControls, m_unk_145, 0x145);
AT(Menus::IgmCustomizeControls, m_unk_150, 0x150);
