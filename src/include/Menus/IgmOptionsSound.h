#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuState.h"

namespace Menus {
// size 0xDC
struct IgmOptionsSound : MenuState {
    virtual ~IgmOptionsSound(); // slot +0x00 0x1716e4
    virtual void GotFocus(); // slot +0x14 0x171aa0
    virtual void LostFocus(); // slot +0x18 0x171688
    virtual void Update(); // slot +0x1C 0x17166a
    virtual bool Notify(const MenuWidget *, int); // slot +0x3C 0x171660
    virtual void HandleEvent(const SEventInfo &); // slot +0x40 0x172332
    virtual void UpdateFocusedSlider(int, int, int); // slot +0x7C 0x17210a

    IgmOptionsSound(); // 0x171704
    void SetMasterVolume(int, int); // 0x171968
    void SetVfxVolume(int, int); // 0x171d62
    void SetMusicVolume(int, int); // 0x171e9a
    void SetSfxVolume(int, int); // 0x171fd2

    bool m_unk_C1; // +0xC1
    FlashButton *m_flashButton; // +0xC4
    char pad_C8[4]; // +0xC8
    FlashSliderCopSt *m_unk_CC; // +0xCC
    FlashSliderCopSt *m_unk_D0; // +0xD0
    FlashSliderCopSt *m_unk_D4; // +0xD4
    FlashSliderCopSt *m_unk_D8; // +0xD8
};
}
SIZE_IS(Menus::IgmOptionsSound, 0xDC);
AT(Menus::IgmOptionsSound, m_unk_C1, 0xC1);
AT(Menus::IgmOptionsSound, m_unk_D0, 0xD0);
AT(Menus::IgmOptionsSound, m_unk_D8, 0xD8);
