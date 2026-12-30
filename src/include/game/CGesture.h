#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/vector2d.h"

// size 0x84
struct CGesture {
    struct SKey;
    // size 0xC
    struct SKey {

        glitch::core::vector2df m_unk_0; // +0x0
        int m_unk_8; // +0x8
    };
    virtual ~CGesture(); // slot +0x00 0x6691a

    CGesture(); // 0x66a42
    void Reset(); // 0x66d06

    static CGesture *Singleton[4]; // 0x516730

    int m_unk_4; // +0x4
    int m_unk_8; // +0x8
    int m_unk_C; // +0xC
    int m_unk_10; // +0x10
    int m_unk_14; // +0x14
    std::vector<CGesture::SKey> m_unk_18; // +0x18
    std::vector<CGesture::SKey> m_unk_24; // +0x24
    std::vector<glitch::core::vector2df> m_unk_30; // +0x30
    std::vector<int> m_unk_3C; // +0x3C
    std::vector<int> m_unk_48; // +0x48
    std::vector<glitch::core::vector2df> m_unk_54; // +0x54
    std::vector<int> m_unk_60; // +0x60
    std::vector<int> m_unk_6C; // +0x6C
    std::vector<int> m_unk_78; // +0x78
};
SIZE_IS(CGesture, 0x84);
AT(CGesture, m_unk_4, 0x4);
AT(CGesture, m_unk_30, 0x30);
AT(CGesture, m_unk_78, 0x78);
SIZE_IS(CGesture::SKey, 0xC);
AT(CGesture::SKey, m_unk_0, 0x0);
AT(CGesture::SKey, m_unk_8, 0x8);
