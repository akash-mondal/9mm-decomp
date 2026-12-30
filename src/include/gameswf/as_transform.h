#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/as_object.h"
#include "gameswf/smart_ptr_proxy.h"
#include "gameswf/weak_ptr.h"

namespace gameswf {
// size 0x40
struct as_transform : gameswf::as_object {
    HEADER_INLINE virtual ~as_transform(); // slot +0x00 0x3e11ea
    HEADER_INLINE virtual bool is(int) const; // slot +0x08 0x3e11d0
    virtual bool set_member(const gameswf::tu_stringi &, const gameswf::as_value &); // slot +0x1C 0x3e1062
    virtual bool get_member(const gameswf::tu_stringi &, gameswf::as_value *); // slot +0x20 0x3e09ec

    as_transform(gameswf::player *, gameswf::character *); // 0x3e0f16
    void init(); // 0x3e0b00

    gameswf::weak_ptr<gameswf::character> m_smart_ptr_proxy; // +0x38
};
}
SIZE_IS(gameswf::as_transform, 0x40);
AT(gameswf::as_transform, m_smart_ptr_proxy, 0x38);
