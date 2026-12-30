#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace gameswf {
// size about 0x8 (never allocated alone)
struct with_stack_entry {

    gameswf::ref_counted *m_ref_counted; // +0x0
    int m_unk_4; // +0x4
};
}
SIZE_IS(gameswf::with_stack_entry, 0x8); // estimated
AT(gameswf::with_stack_entry, m_ref_counted, 0x0);
AT(gameswf::with_stack_entry, m_unk_4, 0x4);
