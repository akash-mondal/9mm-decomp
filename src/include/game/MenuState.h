#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuFX.h"
#include "game/RenderFX.h"
#include "game/SEventInfo.h"

// size about 0xC4 (never allocated alone)
struct MenuState : MenuFX::State {
    virtual ~MenuState(); // slot +0x00 0x4a25a
    virtual void Create(); // slot +0x08 0x497ec
    virtual void Show(); // slot +0x0C 0x497f2
    virtual void Hide(); // slot +0x10 0x49988
    virtual void GotFocus(); // slot +0x14 0x490dc
    virtual void LostFocus(); // slot +0x18 0x481c6
    virtual void Update(); // slot +0x1C 0x49040
    virtual void OnEvent(RenderFX::Event &); // slot +0x2C 0x497e6
    virtual void UpdateLocalization(); // slot +0x38 0x481de
    virtual bool Notify(const MenuWidget *, int); // slot +0x3C 0x481d6
    virtual void HandleEvent(const SEventInfo &); // slot +0x40 0x481b0
    virtual void ConsumeEvent(); // slot +0x44 0x481b6
    HEADER_INLINE virtual bool IsModal() const; // slot +0x48 0x4f55a
    virtual void HandleKeyboardEvent(EvKeyboard *); // slot +0x4C 0x4d654
    virtual void FocusButton(int); // slot +0x50 0x49684
    virtual void FocusButtonById(int); // slot +0x54 0x497a2
    virtual void FocusUpperControl(); // slot +0x58 0x481ea
    virtual void FocusLowerControl(); // slot +0x5C 0x48270
    virtual void FocusRightControl(); // slot +0x60 0x49390
    virtual void FocusLeftControl(); // slot +0x64 0x49326
    virtual void FocusFirstButton(); // slot +0x68 0x492de
    virtual void DoClickOnButton(FlashEventableObject *); // slot +0x6C 0x493f2
    virtual void DoClickOnButton(FlashEventableObject *, int, int); // slot +0x70 0x494b8
    virtual void FindAndRegisterBackButton(); // slot +0x74 0x4975a
    virtual void SetupMenuForInput(); // slot +0x78 0x48304
    virtual void UpdateFocusedSlider(int, int, int); // slot +0x7C 0x48336
    virtual void SetEnableOtherFlashObjects(bool) const; // slot +0x80 0x49618
    virtual void HandleMouseMoveEvent(const SEventInfo &); // slot +0x84 0x4d382
    virtual bool WidgetAnimationPlaying() const; // slot +0x88 0x49922
    virtual bool AllButtonsReady() const; // slot +0x8C 0x49714
    virtual void OnBoundsTaken(); // slot +0x90 0x481e4
    virtual void TakeBounds(); // slot +0x94 0x4ed24

    MenuState(const char *); // 0x4a4cc
    void HideAllElements(); // 0x49820
    bool UpdateLobbyConnectionStatus(); // 0x4ba80

    std::vector<FlashEventableObject *> m_unk_5C; // +0x5C
    SEventInfo m_eventInfo; // +0x68
    std::vector<int> m_unk_90; // +0x90
    int m_unk_9C; // +0x9C
    bool m_unk_A0; // +0xA0
    int m_unk_A4; // +0xA4
    int m_unk_A8; // +0xA8
    FlashEventableObject *m_flashEventableObject; // +0xAC
    int m_unk_B0; // +0xB0
    int m_unk_B4; // +0xB4
    bool m_unk_B8; // +0xB8
    int m_unk_BC; // +0xBC
    bool m_unk_C0; // +0xC0
};
SIZE_IS(MenuState, 0xC4); // estimated
AT(MenuState, m_unk_5C, 0x5C);
AT(MenuState, m_unk_A8, 0xA8);
AT(MenuState, m_unk_C0, 0xC0);
