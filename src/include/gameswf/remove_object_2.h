#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/execute_tag.h"

namespace gameswf {
// size 0xC
struct remove_object_2 : gameswf::execute_tag {
    HEADER_INLINE virtual ~remove_object_2(); // slot +0x00 0x40245a
    HEADER_INLINE virtual void execute(gameswf::character *); // slot +0x08 0x402292
    HEADER_INLINE virtual void execute_state(gameswf::character *); // slot +0x0C 0x4022be
    HEADER_INLINE virtual void execute_state_reverse(gameswf::character *, int); // slot +0x10 0x402b72
    HEADER_INLINE virtual bool is_remove_tag() const; // slot +0x14 0x4022cc

    HEADER_INLINE void read(gameswf::stream *, int); // 0x402b36

    int m_unk_4; // +0x4
    int m_unk_8; // +0x8
};
}
SIZE_IS(gameswf::remove_object_2, 0xC);
AT(gameswf::remove_object_2, m_unk_4, 0x4);
AT(gameswf::remove_object_2, m_unk_8, 0x8);
