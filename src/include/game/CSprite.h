#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size not seen
struct CSprite {
    static void ResetClip(); // 0x6f9c

    static glitch::core::recti s_clipRect; // 0x58db98
};
