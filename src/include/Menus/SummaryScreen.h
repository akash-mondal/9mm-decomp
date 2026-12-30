#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/FlashCharacter.h"
#include "game/MenuState.h"

namespace Menus {
// size 0x424
struct SummaryScreen : MenuState {
    virtual ~SummaryScreen(); // slot +0x00 0x1aca6a
    virtual void GotFocus(); // slot +0x14 0x1aeca0
    virtual void LostFocus(); // slot +0x18 0x1ad0e8
    virtual void Update(); // slot +0x1C 0x1ae4e2
    virtual bool Notify(const MenuWidget *, int); // slot +0x3C 0x1ac790
    virtual void HandleEvent(const SEventInfo &); // slot +0x40 0x1addfc
    virtual void FocusUpperControl(); // slot +0x58 0x1ac79a
    virtual void FocusLowerControl(); // slot +0x5C 0x1ac7a0
    virtual void FocusRightControl(); // slot +0x60 0x1add56
    virtual void FocusLeftControl(); // slot +0x64 0x1adcb2
    virtual void HandleMouseMoveEvent(const SEventInfo &); // slot +0x84 0x1ac7a6

    SummaryScreen(); // 0x1ad17a
    void ShowAchievements(); // 0x1ac7c0
    void ChangePage(int); // 0x1aca12
    void FocusAchievement(int); // 0x1adaba

    static bool s_bIsOnlineGame[3]; // 0x519091
    static int s_nMultiplayerLevel; // 0x519094
    static bool s_bIsSingleplayerGame; // 0x519090

    int m_unk_C4; // +0xC4
    int m_unk_C8; // +0xC8
    bool m_unk_CC; // +0xCC
    int m_unk_D0; // +0xD0
    int m_unk_D4; // +0xD4
    int m_unk_D8; // +0xD8
    bool m_unk_DC; // +0xDC
    bool m_unk_DD; // +0xDD
    int *m_unk_E0; // +0xE0
    FlashCharacter m_unk_E4; // +0xE4
    FlashCharacter m_unk_10C; // +0x10C
    FlashCharacter m_unk_134; // +0x134
    FlashCharacter m_unk_15C; // +0x15C
    FlashCharacter m_unk_184; // +0x184
    FlashCharacter m_unk_1AC; // +0x1AC
    FlashCharacter m_unk_1D4; // +0x1D4
    FlashCharacter m_unk_1FC; // +0x1FC
    FlashCharacter m_unk_224; // +0x224
    FlashCharacter m_unk_24C; // +0x24C
    FlashCharacter m_unk_274; // +0x274
    FlashCharacter m_unk_29C; // +0x29C
    FlashCharacter m_unk_2C4; // +0x2C4
    FlashCharacter m_unk_2EC; // +0x2EC
    FlashCharacter m_unk_314; // +0x314
    FlashCharacter m_unk_33C; // +0x33C
    FlashCharacter m_unk_364; // +0x364
    FlashCharacter m_unk_38C; // +0x38C
    FlashButton *m_unk_3B4; // +0x3B4
    FlashButton *m_unk_3B8; // +0x3B8
    FlashButton *m_unk_3BC; // +0x3BC
    int m_unk_3C0; // +0x3C0
    int m_unk_3C4; // +0x3C4
    int m_unk_3C8; // +0x3C8
    std::vector<int> m_unk_3CC; // +0x3CC
    std::vector<FlashButton *> m_unk_3D8; // +0x3D8
    std::vector<FlashCharacter *> m_unk_3E4; // +0x3E4
    FlashCharacter m_unk_3F0; // +0x3F0
    int m_unk_418; // +0x418
    int m_unk_41C; // +0x41C
    FlashCharacter *m_unk_420; // +0x420
};
}
SIZE_IS(Menus::SummaryScreen, 0x424);
AT(Menus::SummaryScreen, m_unk_C4, 0xC4);
AT(Menus::SummaryScreen, m_unk_29C, 0x29C);
AT(Menus::SummaryScreen, m_unk_420, 0x420);
