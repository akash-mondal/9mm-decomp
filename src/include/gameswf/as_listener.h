#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/array.h"
#include "gameswf/as_object.h"
#include "gameswf/as_value.h"
#include "gameswf/listener.h"
#include "game/tu_queue.h"

namespace gameswf {
// size 0x58
struct as_listener : gameswf::as_object {
    HEADER_INLINE virtual ~as_listener(); // slot +0x00 0x3d6304
    HEADER_INLINE virtual bool is(int) const; // slot +0x08 0x3d61fe
    virtual bool get_member(const gameswf::tu_stringi &, gameswf::as_value *); // slot +0x20 0x3d5862
    virtual void enumerate(gameswf::as_environment *) throw(); // slot +0x30 0x3d5850

    void broadcast(const gameswf::fn_call &); // 0x3d58dc

    gameswf::listener m_listener; // +0x38
    int m_unk_40; // +0x40
    bool m_unk_44; // +0x44
    char pad_45[3]; // +0x45
    bool m_unk_48; // +0x48
    tu_queue<gameswf::array<gameswf::as_value> > m_unk_4C; // +0x4C
};
}
SIZE_IS(gameswf::as_listener, 0x58);
AT(gameswf::as_listener, m_listener, 0x38);
AT(gameswf::as_listener, m_unk_44, 0x44);
AT(gameswf::as_listener, m_unk_4C, 0x4C);
