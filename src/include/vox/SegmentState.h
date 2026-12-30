#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace vox {
// size about 0x44 (never allocated alone)
struct SegmentState {

    int m_unk_0; // +0x0
    int m_unk_4; // +0x4
    int m_unk_8; // +0x8
    int m_unk_C; // +0xC
    int m_unk_10; // +0x10
    int m_unk_14; // +0x14
    int m_unk_18; // +0x18
    int m_unk_1C; // +0x1C
    int m_unk_20; // +0x20
    int m_unk_24; // +0x24
    int m_unk_28; // +0x28
    int m_unk_2C; // +0x2C
    int m_unk_30; // +0x30
    int m_unk_34; // +0x34
    float m_unk_38; // +0x38
    int m_unk_3C; // +0x3C
    bool m_unk_40; // +0x40
    char pad_41[3]; // +0x41
};
}
SIZE_IS(vox::SegmentState, 0x44); // estimated
AT(vox::SegmentState, m_unk_0, 0x0);
AT(vox::SegmentState, m_unk_20, 0x20);
AT(vox::SegmentState, m_unk_40, 0x40);
