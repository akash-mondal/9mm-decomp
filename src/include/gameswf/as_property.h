#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/as_function.h"
#include "gameswf/ref_counted.h"
#include "gameswf/smart_ptr.h"

namespace gameswf {
// size 0x14
struct as_property : gameswf::ref_counted {
    virtual ~as_property(); // slot +0x00 0x42edf8

    as_property(const gameswf::as_value &, const gameswf::as_value &); // 0x42ef76
    void get(const gameswf::as_value &, gameswf::as_value *) const; // 0x42ecde
    void get(gameswf::as_object *, gameswf::as_value *) const; // 0x42f25a
    void set(gameswf::as_object *, const gameswf::as_value &); // 0x42f8b6

    gameswf::smart_ptr<gameswf::as_function> m_unk_C; // +0xC
    gameswf::smart_ptr<gameswf::as_function> m_unk_10; // +0x10
};
}
SIZE_IS(gameswf::as_property, 0x14);
AT(gameswf::as_property, m_unk_C, 0xC);
AT(gameswf::as_property, m_unk_10, 0x10);
