#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/as_object.h"

namespace gameswf {
// size 0x38
struct as_netconnection : gameswf::as_object {
    HEADER_INLINE virtual ~as_netconnection(); // slot +0x00 0x3ddcf0
    HEADER_INLINE virtual bool is(int) const; // slot +0x08 0x3ddcb0

    as_netconnection(gameswf::player *); // 0x3ddb3e
};
}
SIZE_IS(gameswf::as_netconnection, 0x38);
