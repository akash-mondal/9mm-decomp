#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/as_object.h"

namespace gameswf {
// size 0x40
struct as_point : gameswf::as_object {
    HEADER_INLINE virtual ~as_point(); // slot +0x00 0x3de84c
    HEADER_INLINE virtual bool is(int) const; // slot +0x08 0x3de80c
    virtual bool set_member(const gameswf::tu_stringi &, const gameswf::as_value &); // slot +0x1C 0x3de39a
    virtual bool get_member(const gameswf::tu_stringi &, gameswf::as_value *); // slot +0x20 0x3de442

    as_point(gameswf::player *, float, float); // 0x3de126

    float m_unk_38; // +0x38
    float m_unk_3C; // +0x3C
};
}
SIZE_IS(gameswf::as_point, 0x40);
AT(gameswf::as_point, m_unk_38, 0x38);
AT(gameswf::as_point, m_unk_3C, 0x3C);
