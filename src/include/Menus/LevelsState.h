#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuState.h"
#include "game/SEventInfo.h"

namespace Menus {
// size 0x12C
struct LevelsState : MenuState {
    virtual ~LevelsState(); // slot +0x00 0x1449d8
    virtual void GotFocus(); // slot +0x14 0x143a4c
    virtual void LostFocus(); // slot +0x18 0x1437a6
    virtual void Update(); // slot +0x1C 0x1441f6
    virtual bool Notify(const MenuWidget *, int); // slot +0x3C 0x143358
    virtual void HandleEvent(const SEventInfo &); // slot +0x40 0x144346
    virtual void FocusUpperControl(); // slot +0x58 0x143478
    virtual void FocusLowerControl(); // slot +0x5C 0x14346e
    virtual void FocusRightControl(); // slot +0x60 0x14342c
    virtual void FocusLeftControl(); // slot +0x64 0x1433fa
    virtual void HandleMouseMoveEvent(const SEventInfo &); // slot +0x84 0x1437dc

    LevelsState(); // 0x144aba
    void UpdateLevelIndexAfterRelease(); // 0x143360
    void SetButtonPosition(int, int); // 0x143482
    void InitButtons(); // 0x14353a
    void UpdateButtonPositions(); // 0x1438f6
    void UpdateLockedLevels(); // 0x1439ae
    void StartLevel(int); // 0x143f8a

    int m_unk_C4; // +0xC4
    int m_unk_C8; // +0xC8
    SEventInfo m_eventInfo; // +0xCC
    int m_unk_F4; // +0xF4
    bool m_unk_F8; // +0xF8
    int m_unk_FC; // +0xFC
    int m_unk_100; // +0x100
    int m_unk_104; // +0x104
    int m_unk_108; // +0x108
    std::vector<std::string> m_unk_10C; // +0x10C
    std::vector<std::string> m_unk_118; // +0x118
    bool m_unk_124; // +0x124
    int m_unk_128; // +0x128
};
}
SIZE_IS(Menus::LevelsState, 0x12C);
AT(Menus::LevelsState, m_unk_C4, 0xC4);
AT(Menus::LevelsState, m_unk_100, 0x100);
AT(Menus::LevelsState, m_unk_128, 0x128);
