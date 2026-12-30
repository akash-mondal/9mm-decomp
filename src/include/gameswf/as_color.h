#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/as_object.h"
#include "gameswf/character.h"
#include "gameswf/cxform.h"
#include "gameswf/weak_ptr.h"

namespace gameswf {
// size 0x60
struct as_color : gameswf::as_object {
    HEADER_INLINE virtual ~as_color(); // slot +0x00 0x3d7638
    HEADER_INLINE virtual bool is(int) const; // slot +0x08 0x3d761e

    as_color(gameswf::player *, gameswf::character *); // 0x3d63be

    gameswf::weak_ptr<gameswf::character> m_unk_38; // +0x38
    gameswf::cxform m_cxform; // +0x40
};
}
SIZE_IS(gameswf::as_color, 0x60);
AT(gameswf::as_color, m_unk_38, 0x38);
AT(gameswf::as_color, m_cxform, 0x40);
