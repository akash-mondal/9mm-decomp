#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuState.h"

namespace Menus {
// size 0x4E8
struct IgmControlsMenu : MenuState {
    virtual ~IgmControlsMenu(); // slot +0x00 0x165c3c
    virtual void GotFocus(); // slot +0x14 0x1661f0
    virtual void LostFocus(); // slot +0x18 0x1660f4
    virtual void Update(); // slot +0x1C 0x165bf8
    virtual bool Notify(const MenuWidget *, int); // slot +0x3C 0x165bf0
    virtual void HandleEvent(const SEventInfo &); // slot +0x40 0x1666fa
    virtual void UpdateFocusedSlider(int, int, int); // slot +0x7C 0x1661da

    IgmControlsMenu(); // 0x165c5c
    void SetSensitivity(int, int); // 0x16614e

    bool m_unk_C1; // +0xC1
    FlashSwitchButtonCopSt *m_unk_C4; // +0xC4
    FlashSwitchButtonCopSt *m_unk_C8; // +0xC8
    FlashSwitchButtonCopSt *m_unk_CC; // +0xCC
    FlashSwitchButtonCopSt *m_unk_D0; // +0xD0
    FlashButton *m_unk_D4; // +0xD4
    FlashSwitchButtonCopSt *m_unk_D8; // +0xD8
    FlashSliderCopSt *m_flashSliderCopSt; // +0xDC
    FlashButton *m_unk_E0; // +0xE0
    FlashButton *m_unk_E4; // +0xE4
    char m_unk_E8; // +0xE8
    char pad_E9[511]; // +0xE9
    char m_unk_2E8; // +0x2E8
    char pad_2E9[511]; // +0x2E9
};
}
SIZE_IS(Menus::IgmControlsMenu, 0x4E8);
AT(Menus::IgmControlsMenu, m_unk_C1, 0xC1);
AT(Menus::IgmControlsMenu, m_unk_D8, 0xD8);
AT(Menus::IgmControlsMenu, m_unk_2E8, 0x2E8);
