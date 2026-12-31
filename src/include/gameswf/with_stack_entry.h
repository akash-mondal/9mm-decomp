#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/as_object.h"
#include "gameswf/smart_ptr.h"

namespace gameswf {
// size about 0x8 (never allocated alone)
struct with_stack_entry {
    FORCE_INLINE with_stack_entry() : m_unk_4(0) {}
    FORCE_INLINE with_stack_entry(gameswf::as_object *object, int block_end_pc) : m_ref_counted(object), m_unk_4(block_end_pc) {}

    gameswf::smart_ptr<gameswf::as_object> m_ref_counted; // +0x0
    int m_unk_4; // +0x4
};
}
SIZE_IS(gameswf::with_stack_entry, 0x8); // estimated
AT(gameswf::with_stack_entry, m_ref_counted, 0x0);
AT(gameswf::with_stack_entry, m_unk_4, 0x4);
