#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/as_object.h"
#include "gameswf/character.h"
#include "gameswf/weak_ptr.h"

namespace gameswf {
// size 0x48
struct as_sound : gameswf::as_object {
    as_sound(gameswf::player *p) : as_object(p), m_unk_38(-1), m_unk_3C(false) {}
    HEADER_INLINE virtual ~as_sound(); // slot +0x00 0x3df328
    HEADER_INLINE virtual bool is(int) const; // slot +0x08 0x3df2cc

    HEADER_INLINE void clear(); // 0x3df2e6

    int m_unk_38; // +0x38
    bool m_unk_3C; // +0x3C
    gameswf::weak_ptr<gameswf::character> m_unk_40; // +0x40
};
}
SIZE_IS(gameswf::as_sound, 0x48);
AT(gameswf::as_sound, m_unk_38, 0x38);
AT(gameswf::as_sound, m_unk_40, 0x40);
