#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/array.h"
#include "gameswf/ref_counted.h"
#include "gameswf/smart_ptr.h"
#include "gameswf/traits_info.h"

namespace gameswf {
// size 0x40
struct instance_info : gameswf::ref_counted {
    HEADER_INLINE virtual ~instance_info(); // slot +0x00 0x3e6e94

    HEADER_INLINE instance_info(); // 0x3e6dac
    void read(gameswf::stream *, gameswf::abc_def *); // 0x3e5220

    int m_unk_C; // +0xC
    int m_unk_10; // +0x10
    bool m_unk_14; // +0x14
    int m_unk_18; // +0x18
    gameswf::array<int> m_unk_1C; // +0x1C
    int m_unk_2C; // +0x2C
    gameswf::array<gameswf::smart_ptr<gameswf::traits_info> > m_unk_30; // +0x30
};
}
SIZE_IS(gameswf::instance_info, 0x40);
AT(gameswf::instance_info, m_unk_C, 0xC);
AT(gameswf::instance_info, m_unk_18, 0x18);
AT(gameswf::instance_info, m_unk_30, 0x30);
