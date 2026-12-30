#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace gameswf {
// size about 0x18 (never allocated alone)
struct image_base {
    virtual ~image_base(); // slot +0x00 0x4301d8

    int m_unk_4; // +0x4
    unsigned char *m_unk_8; // +0x8
    int m_unk_C; // +0xC
    int m_unk_10; // +0x10
    int m_unk_14; // +0x14
};
}
SIZE_IS(gameswf::image_base, 0x18); // estimated
AT(gameswf::image_base, m_unk_4, 0x4);
AT(gameswf::image_base, m_unk_C, 0xC);
AT(gameswf::image_base, m_unk_14, 0x14);
