#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/action_buffer.h"
#include "gameswf/execute_tag.h"

namespace gameswf {
// size 0x10
struct do_action : gameswf::execute_tag {
    HEADER_INLINE virtual ~do_action(); // slot +0x00 0x3ecd7e
    HEADER_INLINE virtual void execute(gameswf::character *); // slot +0x08 0x3ec6ac
    HEADER_INLINE virtual bool is_action_tag() const; // slot +0x18 0x3ec6ca
    HEADER_INLINE virtual int get_action_offset() const; // slot +0x24 0x3ec6d4

    gameswf::action_buffer m_action_buffer; // +0x4
};
}
SIZE_IS(gameswf::do_action, 0x10);
AT(gameswf::do_action, m_action_buffer, 0x4);
