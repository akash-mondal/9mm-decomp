#pragma once
#include "std.h"
#include "fwd.h"

namespace gameswf {
// size 0x8, from gameswf (gameswf_sound.h)
struct sound_envelope {
    unsigned int m_mark44; // +0x0
    unsigned short m_level0; // +0x4
    unsigned short m_level1; // +0x6
};
}
SIZE_IS(gameswf::sound_envelope, 0x8);
