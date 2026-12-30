#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/as_object.h"
#include "gameswf/matrix.h"

namespace gameswf {
// size 0x50
struct as_matrix : gameswf::as_object {
    HEADER_INLINE virtual ~as_matrix(); // slot +0x00 0x3dca08
    HEADER_INLINE virtual bool is(int) const; // slot +0x08 0x3dc9c8

    as_matrix(gameswf::player *, const gameswf::matrix *); // 0x3dbd38

    gameswf::matrix m_matrix; // +0x38
};
}
SIZE_IS(gameswf::as_matrix, 0x50);
AT(gameswf::as_matrix, m_matrix, 0x38);
