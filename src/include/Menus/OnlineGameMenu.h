#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuState.h"

namespace Menus {
// size 0xDC
struct OnlineGameMenu : MenuState {
    virtual ~OnlineGameMenu(); // slot +0x00 0x146cf6
    virtual void GotFocus(); // slot +0x14 0x146eba
    virtual void LostFocus(); // slot +0x18 0x146cc0
    virtual void Update(); // slot +0x1C 0x14978a
    virtual bool Notify(const MenuWidget *, int); // slot +0x3C 0x1467dc
    virtual void HandleEvent(const SEventInfo &); // slot +0x40 0x147eb8

    OnlineGameMenu(); // 0x149476
    void HideAllRankIcons(); // 0x1467e6
    void SetRankIcon(int); // 0x146842
    void LocalizePage(); // 0x146952
    std::string IntToString(int); // 0x146c3a
    void SetXpBar(int); // 0x146dd8
    void OnQuickPlayStarted(); // 0x1470b6
    void SetPlayerLevel(int); // 0x1488b2
    void SetDataFields(std::string, int, int, int, int, int, int); // 0x148a34
    void InitFlashCharacters(); // 0x148e0c

    bool m_unk_C1; // +0xC1
    bool m_unk_C2; // +0xC2
    std::vector<FlashCharacter> m_unk_C4; // +0xC4
    std::vector<FlashCharacter> m_unk_D0; // +0xD0
};
}
SIZE_IS(Menus::OnlineGameMenu, 0xDC);
AT(Menus::OnlineGameMenu, m_unk_C1, 0xC1);
AT(Menus::OnlineGameMenu, m_unk_D0, 0xD0);
