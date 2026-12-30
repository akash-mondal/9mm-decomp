#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuState.h"

namespace Menus {
// size 0xC4
struct MainMenuFlashScreen : MenuState {
    virtual ~MainMenuFlashScreen(); // slot +0x00 0x4a4a2
    virtual void GotFocus(); // slot +0x14 0x49ae0
    virtual void LostFocus(); // slot +0x18 0x4957c
    virtual void Update(); // slot +0x1C 0x490d2
    virtual bool Notify(const MenuWidget *, int); // slot +0x3C 0x4833c
    virtual void HandleEvent(const SEventInfo &); // slot +0x40 0x4b47e
    virtual void HandleKeyboardEvent(EvKeyboard *); // slot +0x4C 0x492c8

    MainMenuFlashScreen(); // 0x4b36c
};
}
SIZE_IS(Menus::MainMenuFlashScreen, 0xC4);
