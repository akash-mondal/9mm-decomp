#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace gameswf {
// size 0x4
struct execute_tag {
    HEADER_INLINE virtual ~execute_tag() HEADER_EMPTY_BODY // slot +0x00 0x40247e
    HEADER_INLINE virtual void execute(gameswf::character *); // slot +0x08 0x4021c8
    HEADER_INLINE virtual void execute_state(gameswf::character *); // slot +0x0C 0x4021ce
    HEADER_INLINE virtual void execute_state_reverse(gameswf::character *, int); // slot +0x10 0x4021d4
    HEADER_INLINE virtual bool is_remove_tag() const; // slot +0x14 0x4021e2
    HEADER_INLINE virtual bool is_action_tag() const; // slot +0x18 0x4021ea
    HEADER_INLINE virtual unsigned int get_depth_id_of_replace_or_add_tag() const; // slot +0x1C 0x4021f2
    HEADER_INLINE virtual unsigned short get_depth() const; // slot +0x20 0x4021fc
    HEADER_INLINE virtual int get_action_offset() const; // slot +0x24 0x402206
    HEADER_INLINE virtual bool is_place_tag() const; // slot +0x28 0x402210
};
}
SIZE_IS(gameswf::execute_tag, 0x4);
