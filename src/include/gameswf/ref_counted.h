#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace gameswf {
// size about 0xC (never allocated alone)
struct ref_counted {
    virtual ~ref_counted(); // slot +0x00 0x3fed78

    ref_counted(); // 0x3fdbb2
    void add_ref() const; // 0x3fdbce
    void drop_ref(); // 0x3fdcb8
    gameswf::as_object *get_weak_proxy() const; // 0x3fe022
    void detach_weak_proxy(); // 0x3fec86

    float m_unk_4; // +0x4
    gameswf::as_object *m_as_object; // +0x8
};
}
SIZE_IS(gameswf::ref_counted, 0xC); // estimated
AT(gameswf::ref_counted, m_unk_4, 0x4);
AT(gameswf::ref_counted, m_as_object, 0x8);
