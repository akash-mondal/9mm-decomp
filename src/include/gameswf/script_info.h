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
// size 0x20
struct script_info : gameswf::ref_counted {
    HEADER_INLINE virtual ~script_info(); // slot +0x00 0x3e6f34

    void read(gameswf::stream *, gameswf::abc_def *); // 0x3e5948

    int m_unk_C; // +0xC
    gameswf::array<gameswf::smart_ptr<gameswf::traits_info> > m_unk_10; // +0x10
};
}
SIZE_IS(gameswf::script_info, 0x20);
AT(gameswf::script_info, m_unk_C, 0xC);
AT(gameswf::script_info, m_unk_10, 0x10);
