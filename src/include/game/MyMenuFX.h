#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuFX.h"

// size 0x124
struct MyMenuFX : MenuFX {
    MyMenuFX() {}
    virtual ~MyMenuFX(); // slot +0x00 0x46f98

    bool GetPosition(gameswf::character *, int &, int &); // 0x45b56
    bool GetBounds(glitch::core::recti &, gameswf::character *); // 0x45b9c
    bool GetBounds(glitch::core::recti &, const char *); // 0x46ef2
    int GetPosition(const std::string &, int &, int &); // 0x46f28

};
SIZE_IS(MyMenuFX, 0x124);
