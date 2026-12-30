#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IUpdatable.h"

// size about 0x5C (never allocated alone)
struct AccelerometerBase : IUpdatable {
    virtual ~AccelerometerBase(); // slot +0x00 0x6a5a
    virtual void update(float); // slot +0x08 0x6ac2
    virtual void moved(float, float, float); // slot +0x0C 0x693a

    AccelerometerBase(); // 0x6a68
    void _calcAngles(); // 0x67a8

    float m_unk_4; // +0x4
    float m_unk_8; // +0x8
    float m_unk_C; // +0xC
    float m_unk_10; // +0x10
    float m_unk_14; // +0x14
    float m_unk_18; // +0x18
    float m_unk_1C; // +0x1C
    float m_unk_20; // +0x20
    float m_unk_24; // +0x24
    float m_unk_28; // +0x28
    float m_unk_2C; // +0x2C
    float m_unk_30; // +0x30
    float m_unk_34; // +0x34
    float m_unk_38; // +0x38
    float m_unk_3C; // +0x3C
    float m_unk_40; // +0x40
    float m_unk_44; // +0x44
    float m_unk_48; // +0x48
    float m_unk_4C; // +0x4C
    float m_unk_50; // +0x50
    float m_unk_54; // +0x54
    GyroscopeControl *m_unk_58; // +0x58
};
SIZE_IS(AccelerometerBase, 0x5C); // estimated
AT(AccelerometerBase, m_unk_4, 0x4);
AT(AccelerometerBase, m_unk_30, 0x30);
AT(AccelerometerBase, m_unk_58, 0x58);
