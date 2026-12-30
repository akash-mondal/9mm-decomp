#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/FlashCharacter.h"
#include "game/MenuState.h"

namespace Menus {
// size 0x378
struct JoinGameMenu : MenuState {
    virtual ~JoinGameMenu(); // slot +0x00 0x13fd04
    virtual void GotFocus(); // slot +0x14 0x1401f4
    virtual void LostFocus(); // slot +0x18 0x13fcc0
    virtual void Update(); // slot +0x1C 0x1417ba
    virtual bool Notify(const MenuWidget *, int); // slot +0x3C 0x13f880
    virtual void HandleEvent(const SEventInfo &); // slot +0x40 0x1417fe
    virtual void FocusUpperControl(); // slot +0x58 0x13f88a
    virtual void FocusLowerControl(); // slot +0x5C 0x13f890
    virtual void FocusRightControl(); // slot +0x60 0x14010a
    virtual void FocusLeftControl(); // slot +0x64 0x14014a
    virtual void HandleMouseMoveEvent(const SEventInfo &); // slot +0x84 0x13fc98

    JoinGameMenu(); // 0x13fd72
    void DeterminePageCount(); // 0x13f896
    void LocalizePage(); // 0x13f94a
    int GetSelectedGame(); // 0x13fc2c
    int GetRealGameIndex(); // 0x14039e
    void HandleIncomingMessage(bool); // 0x140442
    void PrepParamsForJoinTable(const char *, int, int, int, int); // 0x140bc6
    void ShowTablePage(); // 0x140ede
    void UpdateInternalState(); // 0x14128c

    std::vector<DeviceDetails> m_unk_C4; // +0xC4
    unsigned int m_unk_D0; // +0xD0
    char pad_D4[604]; // +0xD4
    int m_unk_330; // +0x330
    bool m_unk_334; // +0x334
    bool m_unk_335; // +0x335
    bool m_unk_336; // +0x336
    FlashJoinGameTable *m_flashJoinGameTable; // +0x338
    int m_unk_33C; // +0x33C
    int m_unk_340; // +0x340
    int m_unk_344; // +0x344
    int m_unk_348; // +0x348
    FlashCharacter m_flashCharacter; // +0x34C
    int m_unk_374; // +0x374
};
}
SIZE_IS(Menus::JoinGameMenu, 0x378);
AT(Menus::JoinGameMenu, m_unk_C4, 0xC4);
AT(Menus::JoinGameMenu, m_flashJoinGameTable, 0x338);
AT(Menus::JoinGameMenu, m_unk_374, 0x374);
