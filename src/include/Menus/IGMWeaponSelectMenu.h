#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/FlashCharacter.h"
#include "game/MenuState.h"

namespace Menus {
// size 0x17C
struct IGMWeaponSelectMenu : MenuState {
    virtual ~IGMWeaponSelectMenu(); // slot +0x00 0x1579aa
    virtual void GotFocus(); // slot +0x14 0x1574c0
    virtual void LostFocus(); // slot +0x18 0x154b36
    virtual void Update(); // slot +0x1C 0x154046
    virtual bool Notify(const MenuWidget *, int); // slot +0x3C 0x15404c
    virtual void HandleEvent(const SEventInfo &); // slot +0x40 0x156b4c
    virtual void HandleKeyboardEvent(EvKeyboard *); // slot +0x4C 0x154176
    virtual void FocusUpperControl(); // slot +0x58 0x154976
    virtual void FocusLowerControl(); // slot +0x5C 0x154a58
    virtual void FocusRightControl(); // slot +0x60 0x1562b8
    virtual void FocusLeftControl(); // slot +0x64 0x15613a
    virtual void HandleMouseMoveEvent(const SEventInfo &); // slot +0x84 0x154056

    IGMWeaponSelectMenu(); // 0x157dc2
    bool CanPressBtn(); // 0x15413c
    void HideAllUnlockButtons(); // 0x154180
    void ShowTexts(int, bool); // 0x15420e
    void SetStaticTexts(); // 0x15447c
    void OnFirstRun(bool); // 0x154bd0
    void TryToBuyItem(int); // 0x154cf4
    bool IsItemUnlocked(int, int); // 0x154ea4
    void ProcessContinueButton(); // 0x154f78
    void PrepLockIcons(); // 0x155186
    void FillItemUnlockStatus(bool); // 0x1552d4
    void ShowUnlockButtonIfNeeded(); // 0x1555ce
    void SetWeaponData(); // 0x155968
    void ProcesSlide(int); // 0x156008
    void HideAllWeapons(); // 0x15646e
    void ActivateMode(int); // 0x1565ee
    void FillWeaponVectors(); // 0x157c6c

    bool m_unk_C1; // +0xC1
    bool m_unk_C2; // +0xC2
    int m_unk_C4; // +0xC4
    int m_unk_C8; // +0xC8
    int m_unk_CC; // +0xCC
    int m_unk_D0; // +0xD0
    int m_unk_D4; // +0xD4
    int m_unk_D8; // +0xD8
    std::vector<std::string> m_unk_DC; // +0xDC
    std::vector<std::string> m_unk_E8; // +0xE8
    std::vector<std::string> m_unk_F4; // +0xF4
    std::vector<std::vector<bool> > m_unk_100; // +0x100
    int m_unk_10C; // +0x10C
    std::string m_unk_110[3]; // +0x110
    FlashCharacter m_unk_11C; // +0x11C
    FlashCharacter m_unk_144; // +0x144
    int m_unk_16C; // +0x16C
    int m_unk_170; // +0x170
    FlashCharacter *m_unk_174; // +0x174
    FlashCharacter *m_unk_178; // +0x178
};
}
SIZE_IS(Menus::IGMWeaponSelectMenu, 0x17C);
AT(Menus::IGMWeaponSelectMenu, m_unk_C1, 0xC1);
AT(Menus::IGMWeaponSelectMenu, m_unk_D8, 0xD8);
AT(Menus::IGMWeaponSelectMenu, m_unk_110, 0x110);
