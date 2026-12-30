#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace gameswf {
// size about 0x8 (never allocated alone)
struct listener {
    void enumerate(gameswf::as_environment *) const; // 0x40421e
    void advance(float); // 0x404294
    void notify(const gameswf::tu_string &, const gameswf::fn_call &); // 0x404326
    void notify(const gameswf::event_id &); // 0x4044f0
    gameswf::player &operator[](int) const; // 0x40457e
    gameswf::as_object &operator[](const gameswf::tu_stringi &) const; // 0x404628
    int size() const; // 0x404658
    void add(gameswf::as_object *); // 0x4046ba
    void alive(); // 0x4047a6
    void remove(gameswf::as_object *); // 0x404838

    gameswf::smart_ptr_proxy *m_smart_ptr_proxy; // +0x0
    int m_unk_4; // +0x4
};
}
SIZE_IS(gameswf::listener, 0x8); // estimated
AT(gameswf::listener, m_smart_ptr_proxy, 0x0);
AT(gameswf::listener, m_unk_4, 0x4);
