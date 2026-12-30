#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuState.h"

namespace Menus {
// size 0xD4
struct OptionsState : MenuState {
    virtual ~OptionsState(); // slot +0x00 0x4a3ba
    virtual void GotFocus(); // slot +0x14 0x4a078
    virtual void LostFocus(); // slot +0x18 0x495c8
    virtual void Update(); // slot +0x1C 0x49ffa
    virtual bool Notify(const MenuWidget *, int); // slot +0x3C 0x483c4
    virtual void HandleEvent(const SEventInfo &); // slot +0x40 0x4e874
    virtual void HandleKeyboardEvent(EvKeyboard *); // slot +0x4C 0x4dc44

    OptionsState(); // 0x4aa7a
    void ShowTexts(bool); // 0x48764
    void EnableCheats(); // 0x4e4f0
    void ProcessInputCheats(int); // 0x4e5ec

    std::vector<int> m_unk_C4; // +0xC4
    bool m_unk_D0; // +0xD0
    bool m_unk_D1; // +0xD1
};
}
SIZE_IS(Menus::OptionsState, 0xD4);
AT(Menus::OptionsState, m_unk_C4, 0xC4);
AT(Menus::OptionsState, m_unk_D1, 0xD1);
