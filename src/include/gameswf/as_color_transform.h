#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/as_object.h"
#include "gameswf/cxform.h"

namespace gameswf {
// size 0x58
struct as_color_transform : gameswf::as_object {
    HEADER_INLINE virtual ~as_color_transform(); // slot +0x00 0x3d80ae
    HEADER_INLINE virtual bool is(int) const; // slot +0x08 0x3d806e
    virtual bool set_member(const gameswf::tu_stringi &, const gameswf::as_value &); // slot +0x1C 0x3d7e04
    virtual bool get_member(const gameswf::tu_stringi &, gameswf::as_value *); // slot +0x20 0x3d7d52

    as_color_transform(gameswf::player *, const gameswf::cxform *); // 0x3d76c6

    gameswf::cxform m_cxform; // +0x38
};
}
SIZE_IS(gameswf::as_color_transform, 0x58);
AT(gameswf::as_color_transform, m_cxform, 0x38);
