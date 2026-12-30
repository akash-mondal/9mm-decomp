#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace gameswf {
// size about 0x5 (never allocated alone)
struct gradient_record {
    gradient_record(); // 0x421186
    void read(gameswf::stream *, int); // 0x421480

    bool m_unk_0; // +0x0
    unsigned char m_unk_1; // +0x1
    unsigned char m_unk_2; // +0x2
    unsigned char m_unk_3; // +0x3
    unsigned char m_unk_4; // +0x4
};
}
SIZE_IS(gameswf::gradient_record, 0x5); // estimated
AT(gameswf::gradient_record, m_unk_0, 0x0);
AT(gameswf::gradient_record, m_unk_2, 0x2);
AT(gameswf::gradient_record, m_unk_4, 0x4);
