#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuState.h"

namespace Menus {
// size 0x2D0
struct MainMenuCredits : MenuState {
    virtual ~MainMenuCredits(); // slot +0x00 0x19fdce
    virtual void GotFocus(); // slot +0x14 0x1a0574
    virtual void LostFocus(); // slot +0x18 0x19edfc
    virtual void Update(); // slot +0x1C 0x19eaea
    virtual bool Notify(const MenuWidget *, int); // slot +0x3C 0x19e88e
    virtual void HandleEvent(const SEventInfo &); // slot +0x40 0x19f554
    virtual void HandleKeyboardEvent(EvKeyboard *); // slot +0x4C 0x19eb76
    virtual void HandleMouseMoveEvent(const SEventInfo &); // slot +0x84 0x19e898

    MainMenuCredits(); // 0x19fefc
    void RefreshTextPositions(); // 0x19e8f2
    void CalculateTextParameters(); // 0x19f158
    void EnableGoreMode(); // 0x19f278
    void ProcessInputCheats(int); // 0x19f334
    void LoadTexts(); // 0x1a034e

    int m_unk_C4; // +0xC4
    int m_unk_C8; // +0xC8
    std::vector<int> m_unk_CC; // +0xCC
    std::vector<int> m_unk_D8; // +0xD8
    int m_unk_E4; // +0xE4
    int m_unk_E8; // +0xE8
    int m_unk_EC; // +0xEC
    int m_unk_F0; // +0xF0
    int m_unk_F4; // +0xF4
    int m_unk_F8; // +0xF8
    int m_unk_FC; // +0xFC
    int m_unk_100; // +0x100
    union {
        char m_fieldNames[6][64]; // +0x104
        struct {
            int m_unk_104; // +0x104
            int m_unk_108; // +0x108
            unsigned short m_unk_10C; // +0x10C
            bool m_unk_10E; // +0x10E
            char pad_10F[53]; // +0x10F
            int m_unk_144; // +0x144
            int m_unk_148; // +0x148
            unsigned short m_unk_14C; // +0x14C
            bool m_unk_14E; // +0x14E
            char pad_14F[53]; // +0x14F
            int m_unk_184; // +0x184
            int m_unk_188; // +0x188
            unsigned short m_unk_18C; // +0x18C
            bool m_unk_18E; // +0x18E
            char pad_18F[53]; // +0x18F
            int m_unk_1C4; // +0x1C4
            int m_unk_1C8; // +0x1C8
            unsigned short m_unk_1CC; // +0x1CC
            bool m_unk_1CE; // +0x1CE
            char pad_1CF[53]; // +0x1CF
            int m_unk_204; // +0x204
            int m_unk_208; // +0x208
            unsigned short m_unk_20C; // +0x20C
            bool m_unk_20E; // +0x20E
            char pad_20F[53]; // +0x20F
            int m_unk_244; // +0x244
            int m_unk_248; // +0x248
            unsigned short m_unk_24C; // +0x24C
            bool m_unk_24E; // +0x24E
            char pad_24F[53]; // +0x24F
        };
    };
    int m_unk_284[6]; // +0x284
    bool m_unk_29C; // +0x29C
    int m_unk_2A0; // +0x2A0
    int m_unk_2A4; // +0x2A4
    float m_unk_2A8; // +0x2A8
    int m_unk_2AC; // +0x2AC
    char pad_2B0[8]; // +0x2B0
    std::vector<std::string> m_unk_2B8; // +0x2B8
    std::vector<int> m_unk_2C4; // +0x2C4
};
}
SIZE_IS(Menus::MainMenuCredits, 0x2D0);
AT(Menus::MainMenuCredits, m_unk_C4, 0xC4);
AT(Menus::MainMenuCredits, m_unk_18C, 0x18C);
AT(Menus::MainMenuCredits, m_unk_2C4, 0x2C4);
