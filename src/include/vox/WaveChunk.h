#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace vox {
// size about 0x3C (never allocated alone)
struct WaveChunk {

    bool m_unk_0; // +0x0
    int m_unk_4; // +0x4
    bool m_unk_8; // +0x8
    char pad_9[3]; // +0x9
    char m_fmtTag[4]; // +0xC
    int m_unk_10; // +0x10
    unsigned short m_unk_14; // +0x14
    unsigned short m_unk_16; // +0x16
    int m_unk_18; // +0x18
    unsigned int m_avgBytesPerSec; // +0x1C
    unsigned short m_unk_20; // +0x20
    unsigned short m_unk_22; // +0x22
    char m_factTag[4]; // +0x24
    int m_unk_28; // +0x28
    unsigned int m_factValue; // +0x2C
    int m_unk_30; // +0x30
    int m_unk_34; // +0x34
    vox::DataNode *m_unk_38; // +0x38
};
}
SIZE_IS(vox::WaveChunk, 0x3C); // estimated
AT(vox::WaveChunk, m_unk_0, 0x0);
AT(vox::WaveChunk, m_unk_18, 0x18);
AT(vox::WaveChunk, m_unk_38, 0x38);
