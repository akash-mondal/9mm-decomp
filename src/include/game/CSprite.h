#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size not seen
struct CSprite {
    static void ResetClip(); // 0x6f9c

    static unsigned char s_clipRect[16]; // 0x58db98
};
