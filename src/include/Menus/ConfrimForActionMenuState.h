#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuState.h"

namespace Menus {
// size 0xF4
struct ConfrimForActionMenuState : MenuState {
    virtual ~ConfrimForActionMenuState(); // slot +0x00 0x5d672
    virtual void GotFocus(); // slot +0x14 0x609ac
    virtual void LostFocus(); // slot +0x18 0x56202
    virtual void Update(); // slot +0x1C 0x546ca
    virtual bool Notify(const MenuWidget *, int); // slot +0x3C 0x545d6
    virtual void HandleEvent(const SEventInfo &); // slot +0x40 0x60676
    virtual void HandleKeyboardEvent(EvKeyboard *); // slot +0x4C 0x5adf0
    virtual void FocusUpperControl(); // slot +0x58 0x5463a
    virtual void FocusLowerControl(); // slot +0x5C 0x54640
    virtual void FocusRightControl(); // slot +0x60 0x54684
    virtual void FocusLeftControl(); // slot +0x64 0x5467a

    ConfrimForActionMenuState(); // 0x5d6ce
    void SetWantedItemId(int); // 0x545de
    void SetWantedCashPackageId(int); // 0x545fa
    void LevelsGained(int, int, bool); // 0x54616
    void SetAddFriendName(const std::string &); // 0x54666
    void SetConfirmActionType(int); // 0x548fc
    bool AlreadyFriend(const char *); // 0x597c6
    void ShowConfirmText(); // 0x5dcca
    void DetermineAndDoPropperAction(int); // 0x5f07e

    int m_unk_C4; // +0xC4
    std::string m_unk_C8; // +0xC8
    int m_unk_CC; // +0xCC
    int m_unk_D0; // +0xD0
    int m_unk_D4; // +0xD4
    int m_unk_D8; // +0xD8
    bool m_unk_DC; // +0xDC
    FlashButton *m_unk_E0; // +0xE0
    FlashButton *m_unk_E4; // +0xE4
    FlashButton *m_unk_E8; // +0xE8
    FlashButton *m_unk_EC; // +0xEC
    FlashCharacter *m_flashCharacter; // +0xF0
};
}
SIZE_IS(Menus::ConfrimForActionMenuState, 0xF4);
AT(Menus::ConfrimForActionMenuState, m_unk_C4, 0xC4);
AT(Menus::ConfrimForActionMenuState, m_unk_DC, 0xDC);
AT(Menus::ConfrimForActionMenuState, m_flashCharacter, 0xF0);
