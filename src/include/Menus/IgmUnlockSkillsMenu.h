#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuState.h"

namespace Menus {
// size 0xD0
struct IgmUnlockSkillsMenu : MenuState {
    virtual ~IgmUnlockSkillsMenu(); // slot +0x00 0x1834a0
    virtual void GotFocus(); // slot +0x14 0x198bd8
    virtual void LostFocus(); // slot +0x18 0x185348
    virtual void Update(); // slot +0x1C 0x18b8e6
    virtual bool Notify(const MenuWidget *, int); // slot +0x3C 0x182b7c
    virtual void HandleEvent(const SEventInfo &); // slot +0x40 0x18bbae
    virtual void FocusUpperControl(); // slot +0x58 0x183e2e
    virtual void FocusLowerControl(); // slot +0x5C 0x183d84
    virtual void HandleMouseMoveEvent(const SEventInfo &); // slot +0x84 0x184704

    IgmUnlockSkillsMenu(); // 0x19a564
    void ShowMoney(); // 0x1859fe
    void UpdateButtonPositions(); // 0x18b74a
    void ShowConfirmDialog(int); // 0x18b93a
    void SetItemTexts(); // 0x19821c
    void InitButtons(); // 0x19a256

    bool m_unk_C1; // +0xC1
    int m_unk_C4; // +0xC4
    int m_unk_C8; // +0xC8
    int m_unk_CC; // +0xCC
};
}
SIZE_IS(Menus::IgmUnlockSkillsMenu, 0xD0);
AT(Menus::IgmUnlockSkillsMenu, m_unk_C1, 0xC1);
AT(Menus::IgmUnlockSkillsMenu, m_unk_CC, 0xCC);
