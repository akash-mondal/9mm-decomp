#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0x48
struct CLobbyParameterAndQuery {
    virtual ~CLobbyParameterAndQuery(); // slot +0x00 0x216770
    virtual void SetParameterValue(int, char *); // slot +0x08 0x2165f4
    virtual void AddQueryCondition(int, compareOptT, char *); // slot +0x0C 0x2164ea
    virtual int AddQueryCondition(int, compareOptT, int); // slot +0x10 0x2162ae
    virtual void AddQueryMaxPlayerCount(compareOptT, int); // slot +0x14 0x21629a
    virtual glitch::core::stringw *PackParameter(int &); // slot +0x18 0x21633a

    CLobbyParameterAndQuery(); // 0x2167e2

    int m_unk_4; // +0x4
    unsigned char m_unk_8[12]; // +0x8
    glitch::core::stringw *m_unk_14; // +0x14
    int m_unk_18[10]; // +0x18
    compareOptT m_unk_40; // +0x40
    int m_unk_44; // +0x44
};
SIZE_IS(CLobbyParameterAndQuery, 0x48);
AT(CLobbyParameterAndQuery, m_unk_4, 0x4);
AT(CLobbyParameterAndQuery, m_unk_18, 0x18);
AT(CLobbyParameterAndQuery, m_unk_44, 0x44);
