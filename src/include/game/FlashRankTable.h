#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/FlashEventableObject.h"

// size 0x24
struct FlashRankTable : FlashEventableObject {
    virtual ~FlashRankTable(); // slot +0x04 0x14f992
    virtual void Move(int, int); // slot +0x0C 0x14f3aa
    virtual bool IsPointIn(int, int) const; // slot +0x10 0x14f3a0
    virtual void Update(); // slot +0x14 0x14f39a
    virtual void SetPos(int, int); // slot +0x18 0x14f3b6
    virtual glitch::core::position2d<int> GetPos() const; // slot +0x1C 0x14f3bc
    virtual void SetBounds(int, int, int, int, bool); // slot +0x34 0x14f3b0
    virtual void InitTable(std::string); // slot +0x38 0x14fa70

    FlashRankTable(const char *, int, int, bool); // 0x14fdba
    void SetScaleRatio(float); // 0x14f37c
    std::string IntToString(int); // 0x14f430
    std::string XPIntToString(int); // 0x14f4a2
    void ClearTable(int, int); // 0x14f522
    void FillInTableNameField(int, int, std::string, int, float); // 0x14f586
    void FillInTableField(int, int, std::string, int, float); // 0x14f800
    void SetVisible(bool); // 0x14f90e

    std::string m_unk_10; // +0x10
    std::vector<std::vector<std::string> > m_unk_14; // +0x14
    float m_scaleRatio; // +0x20
};
SIZE_IS(FlashRankTable, 0x24);
AT(FlashRankTable, m_unk_10, 0x10);
AT(FlashRankTable, m_scaleRatio, 0x20);
