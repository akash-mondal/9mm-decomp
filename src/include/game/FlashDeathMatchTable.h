#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/FlashCharacter.h"
#include "game/FlashRankTable.h"
#include "glitch/core/rect.h"

// size 0xCC
struct FlashDeathMatchTable : FlashRankTable {
    virtual ~FlashDeathMatchTable(); // slot +0x04 0x1607cc
    virtual bool IsPointIn(int, int) const; // slot +0x10 0x15f07a
    virtual void Update(); // slot +0x14 0x15f1ea
    virtual void InitTable(std::string); // slot +0x38 0x161ca4

    FlashDeathMatchTable(const char *, int, int, bool); // 0x1623c8
    int GetMode(); // 0x15f06e
    void FillTableField(int, int, std::string, float); // 0x15f0a4
    std::string GetAddFriendName(); // 0x15f186
    void SetTableTitleFields(); // 0x15f25a
    void ShowTDMScore(); // 0x15f854
    void ShowSelector(bool); // 0x15f9f6
    void ShowSelectorForAddFriend(int, bool); // 0x15fd52
    void DetectSelection(int, int, bool); // 0x160162
    void SetMode(int); // 0x1602d8
    void UpdateTimeLeft(); // 0x1603c8
    void FillInTableRows(); // 0x160a02

    std::vector<std::string> m_unk_24; // +0x24
    int m_mode; // +0x30
    int m_unk_34; // +0x34
    glitch::core::recti m_unk_38; // +0x38
    bool m_unk_48; // +0x48
    int m_unk_4C; // +0x4C
    std::string m_unk_50; // +0x50
    std::string m_unk_54; // +0x54
    std::vector<glitch::core::recti> m_unk_58; // +0x58
    std::vector<std::string> m_unk_64; // +0x64
    int m_unk_70; // +0x70
    FlashCharacter m_unk_74; // +0x74
    FlashCharacter m_unk_9C; // +0x9C
    int m_unk_C4; // +0xC4
    bool m_unk_C8; // +0xC8
};
SIZE_IS(FlashDeathMatchTable, 0xCC);
AT(FlashDeathMatchTable, m_unk_24, 0x24);
AT(FlashDeathMatchTable, m_unk_54, 0x54);
AT(FlashDeathMatchTable, m_unk_C8, 0xC8);
