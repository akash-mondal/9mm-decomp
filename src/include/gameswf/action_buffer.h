#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/counted_buffer.h"
#include "gameswf/smart_ptr.h"

namespace gameswf {
// size 0xC
struct action_buffer {
    action_buffer(); // 0x3e70e2
    void operator=(const gameswf::action_buffer &); // 0x3e7154
    static void enumerate(gameswf::as_environment *, gameswf::as_object *); // 0x3e71a8
    void read(gameswf::stream *); // 0x3e7208
    static gameswf::as_object *load_as_plugin(gameswf::player *, const gameswf::tu_string &, const gameswf::array<gameswf::as_value> &); // 0x3e745c
    int process_decl_dict(int, int, gameswf::player *); // 0x3e752c
    void execute(gameswf::as_environment *, int, int, gameswf::as_value *, const gameswf::array<gameswf::with_stack_entry> &, bool) const throw(); // 0x3e7c0a
    void execute(gameswf::as_environment *); // 0x3ec644

    gameswf::smart_ptr<gameswf::counted_buffer> m_membuf; // +0x0
    int m_unk_4; // +0x4
    int m_unk_8; // +0x8
};
}
SIZE_IS(gameswf::action_buffer, 0xC);
AT(gameswf::action_buffer, m_membuf, 0x0);
AT(gameswf::action_buffer, m_unk_8, 0x8);
