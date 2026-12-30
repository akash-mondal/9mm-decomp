#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/array.h"
#include "gameswf/as_object.h"
#include "gameswf/listener.h"

namespace gameswf {
// size 0x58
struct as_mcloader : gameswf::as_object {
    struct loadable_movie;
    // size about 0x10 (never allocated alone)
    struct loadable_movie {
        HEADER_INLINE ~loadable_movie(); // 0x3dd86e

        gameswf::ref_counted *m_ref_counted; // +0x0
        int m_unk_4; // +0x4
        int m_unk_8; // +0x8
        int m_unk_C; // +0xC
    };
    virtual ~as_mcloader(); // slot +0x00 0x3dcbe4
    HEADER_INLINE virtual bool is(int) const; // slot +0x08 0x3dd6aa
    virtual void advance(float); // slot +0x5C 0x3dcc22

    as_mcloader(gameswf::player *); // 0x3dcece

    gameswf::listener m_listener; // +0x38
    int m_unk_40; // +0x40
    bool m_unk_44; // +0x44
    gameswf::array<gameswf::as_mcloader::loadable_movie> m_unk_48; // +0x48
};
}
SIZE_IS(gameswf::as_mcloader, 0x58);
AT(gameswf::as_mcloader, m_listener, 0x38);
AT(gameswf::as_mcloader, m_unk_48, 0x48);
SIZE_IS(gameswf::as_mcloader::loadable_movie, 0x10); // estimated
AT(gameswf::as_mcloader::loadable_movie, m_ref_counted, 0x0);
AT(gameswf::as_mcloader::loadable_movie, m_unk_C, 0xC);
