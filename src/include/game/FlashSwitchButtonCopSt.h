#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/FlashEventableObject.h"
#include "game/FlashSwitchButton.h"

// size 0x40
struct FlashSwitchButtonCopSt : FlashSwitchButton {
    virtual ~FlashSwitchButtonCopSt(); // slot +0x04 0x14d792
    virtual void Update(); // slot +0x14 0x14d39a
    virtual void OnStateChange(FlashEventableObject::eState); // slot +0x28 0x14d6f2

    FlashSwitchButtonCopSt(bool, int, const char *, const char *, const char *, const char *, int, int, bool); // 0x14d81a
    void SetVisible(bool, bool); // 0x14d2f8
    int SetSwitcherText(bool); // 0x14d4e2
    void PrepSwitcher(); // 0x14d676

    bool m_unk_10; // +0x10
    const char *m_unk_14; // +0x14
    const char *m_unk_18; // +0x18
    char pad_1C[16]; // +0x1C
    std::string m_unk_2C; // +0x2C
    std::string m_unk_30; // +0x30
    int m_unk_34; // +0x34
    int m_unk_38; // +0x38
    bool m_unk_3C; // +0x3C
};
SIZE_IS(FlashSwitchButtonCopSt, 0x40);
AT(FlashSwitchButtonCopSt, m_unk_10, 0x10);
AT(FlashSwitchButtonCopSt, m_unk_30, 0x30);
AT(FlashSwitchButtonCopSt, m_unk_3C, 0x3C);
