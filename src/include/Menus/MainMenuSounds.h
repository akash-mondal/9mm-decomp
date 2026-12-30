#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuState.h"

namespace Menus {
// size 0xDC
struct MainMenuSounds : MenuState {
    virtual ~MainMenuSounds(); // slot +0x00 0x177734
    virtual void GotFocus(); // slot +0x14 0x179aac
    virtual void LostFocus(); // slot +0x18 0x1776a2
    virtual void Update(); // slot +0x1C 0x17767a
    virtual bool Notify(const MenuWidget *, int); // slot +0x3C 0x177670
    virtual void HandleEvent(const SEventInfo &); // slot +0x40 0x17949e
    virtual void UpdateFocusedSlider(int, int, int); // slot +0x7C 0x17926e

    MainMenuSounds(); // 0x17779a
    void SetVfxVolume(int, int); // 0x178d8e
    void SetMusicVolume(int, int); // 0x178ec6
    void SetSfxVolume(int, int); // 0x178ffe
    void SetMasterVolume(int, int); // 0x179136

    bool m_unk_C1; // +0xC1
    FlashButton *m_flashButton; // +0xC4
    char pad_C8[4]; // +0xC8
    FlashSliderCopSt *m_unk_CC; // +0xCC
    FlashSliderCopSt *m_unk_D0; // +0xD0
    FlashSliderCopSt *m_unk_D4; // +0xD4
    FlashSliderCopSt *m_unk_D8; // +0xD8
};
}
SIZE_IS(Menus::MainMenuSounds, 0xDC);
AT(Menus::MainMenuSounds, m_unk_C1, 0xC1);
AT(Menus::MainMenuSounds, m_unk_D0, 0xD0);
AT(Menus::MainMenuSounds, m_unk_D8, 0xD8);
