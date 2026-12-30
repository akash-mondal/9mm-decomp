#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/array.h"
#include "gameswf/as_object.h"
#include "gameswf/weak_ptr.h"

namespace gameswf {
// size 0x68
struct as_key : gameswf::as_object {
    HEADER_INLINE virtual ~as_key(); // slot +0x00 0x3dab28
    HEADER_INLINE virtual bool is(int) const; // slot +0x08 0x3dab0e

    as_key(gameswf::player *); // 0x3d9a92

    int m_unk_38; // +0x38
    int m_unk_3C; // +0x3C
    int m_unk_40; // +0x40
    int m_unk_44; // +0x44
    int m_unk_48; // +0x48
    int m_unk_4C; // +0x4C
    int m_unk_50; // +0x50
    int m_unk_54; // +0x54
    gameswf::array<gameswf::weak_ptr<gameswf::as_object> > m_unk_58; // +0x58
};
}
SIZE_IS(gameswf::as_key, 0x68);
AT(gameswf::as_key, m_unk_38, 0x38);
AT(gameswf::as_key, m_unk_48, 0x48);
AT(gameswf::as_key, m_unk_58, 0x58);
