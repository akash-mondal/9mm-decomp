#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/FlashRankTable.h"
#include "glitch/core/rect.h"

// size 0x5C
struct FlashJoinGameTable : FlashRankTable {
    virtual ~FlashJoinGameTable(); // slot +0x04 0x151676
    virtual void Move(int, int); // slot +0x0C 0x15139a
    virtual bool IsPointIn(int, int) const; // slot +0x10 0x1513b8
    virtual void Update(); // slot +0x14 0x151394
    virtual void SetPos(int, int); // slot +0x18 0x1513a6
    virtual glitch::core::position2d<int> GetPos() const; // slot +0x1C 0x1513e2
    virtual void SetBounds(int, int, int, int, bool); // slot +0x34 0x1513a0
    virtual void InitTable(std::string); // slot +0x38 0x151a6c

    FlashJoinGameTable(const char *, const char *, int, int); // 0x151fb0
    int GetActiveRow(); // 0x1513ac
    void SelectRow(int); // 0x151424
    void DetectSelection(); // 0x1514aa
    void SetTableTouched(int, int); // 0x151532
    void ResetTable(); // 0x15156c
    void AddTableVisibleRow(std::string, std::string, int, int, std::string); // 0x1516c4

    glitch::core::recti m_unk_24; // +0x24
    std::vector<std::pair<std::string, glitch::core::recti> > m_unk_34; // +0x34
    int m_activeRow; // +0x40
    int m_unk_44; // +0x44
    int m_unk_48; // +0x48
    int m_unk_4C; // +0x4C
    int m_unk_50; // +0x50
    bool m_unk_54; // +0x54
    char pad_55[7]; // +0x55
};
SIZE_IS(FlashJoinGameTable, 0x5C);
AT(FlashJoinGameTable, m_unk_24, 0x24);
AT(FlashJoinGameTable, m_unk_48, 0x48);
AT(FlashJoinGameTable, m_unk_54, 0x54);
