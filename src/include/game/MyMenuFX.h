#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuFX.h"

// size 0x124
struct MyMenuFX : MenuFX {
    MyMenuFX() {}
    HEADER_INLINE virtual ~MyMenuFX() HEADER_EMPTY_BODY // slot +0x00 0x46f98

    HEADER_INLINE bool GetPosition(gameswf::character *, int &, int &); // 0x45b56
    HEADER_INLINE bool GetBounds(glitch::core::recti &, gameswf::character *); // 0x45b9c
    HEADER_INLINE bool GetBounds(glitch::core::recti &, const char *); // 0x46ef2
    HEADER_INLINE bool GetPosition(const std::string &, int &, int &); // 0x46f28

};
SIZE_IS(MyMenuFX, 0x124);
