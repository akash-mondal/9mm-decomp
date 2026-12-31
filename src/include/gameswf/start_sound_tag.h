#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/array.h"
#include "gameswf/execute_tag.h"
#include "gameswf/sound_envelope.h"

namespace gameswf {
// size 0x20
struct start_sound_tag : gameswf::execute_tag {
    HEADER_INLINE virtual ~start_sound_tag(); // slot +0x00 0x41bb14
    HEADER_INLINE virtual void execute(gameswf::character *); // slot +0x08 0x41b9ae

    HEADER_INLINE void read(gameswf::stream *, int, gameswf::movie_definition_sub *, const gameswf::sound_sample *); // 0x41bb5e

    start_sound_tag() : m_unk_4(0), m_unk_8(0), m_unk_C(false) {}

    unsigned short m_unk_4; // +0x4, id of the handler
    int m_unk_8; // +0x8, loop count
    bool m_unk_C; // +0xC, stop playback
    gameswf::array<gameswf::sound_envelope> m_unk_10; // +0x10
};
}
SIZE_IS(gameswf::start_sound_tag, 0x20);
AT(gameswf::start_sound_tag, m_unk_4, 0x4);
AT(gameswf::start_sound_tag, m_unk_10, 0x10);
