#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/weak_proxy.h"

namespace gameswf {
// size about 0xC (never allocated alone)
struct ref_counted {
    virtual ~ref_counted(); // slot +0x00 0x3fed78

    ref_counted(); // 0x3fdbb2
    void add_ref() const; // 0x3fdbce
    void drop_ref() throw(); // 0x3fdcb8
    gameswf::weak_proxy *get_weak_proxy() const; // 0x3fe022
    void detach_weak_proxy(); // 0x3fec86

    mutable int m_unk_4; // +0x4 number of references
    mutable gameswf::weak_proxy *m_as_object; // +0x8 made by get_weak_proxy, NULL before
};
}
SIZE_IS(gameswf::ref_counted, 0xC); // estimated
AT(gameswf::ref_counted, m_unk_4, 0x4);
AT(gameswf::ref_counted, m_as_object, 0x8);
