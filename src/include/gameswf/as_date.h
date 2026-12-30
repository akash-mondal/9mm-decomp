#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/as_object.h"

namespace gameswf {
// size 0x40
struct as_date : gameswf::as_object {
    HEADER_INLINE virtual ~as_date(); // slot +0x00 0x3d8f6a
    HEADER_INLINE virtual bool is(int) const; // slot +0x08 0x3d8f2a

    as_date(const gameswf::fn_call &); // 0x3d86ae

    int m_unk_38; // +0x38
    int m_unk_3C; // +0x3C
};
}
SIZE_IS(gameswf::as_date, 0x40);
AT(gameswf::as_date, m_unk_38, 0x38);
AT(gameswf::as_date, m_unk_3C, 0x3C);
