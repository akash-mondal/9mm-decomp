#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/character_def.h"

namespace gameswf {
// size 0x24
struct sound_sample : gameswf::character_def {
    virtual ~sound_sample(); // slot +0x00 0x41b954
    virtual bool is(int) const; // slot +0x08 0x41b994

    int m_unk_20; // +0x20
};
}
SIZE_IS(gameswf::sound_sample, 0x24);
AT(gameswf::sound_sample, m_unk_20, 0x20);
