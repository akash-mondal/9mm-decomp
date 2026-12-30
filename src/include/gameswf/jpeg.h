#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace gameswf {
// size not seen
struct jpeg {
    struct input;
    // size about 0x4 (never allocated alone)
    struct input {

        int m_unk_0; // +0x0
    };
};
}
SIZE_IS(gameswf::jpeg::input, 0x4); // estimated
AT(gameswf::jpeg::input, m_unk_0, 0x0);
