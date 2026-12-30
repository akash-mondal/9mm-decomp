#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/cxform.h"
#include "gameswf/effect.h"
#include "gameswf/matrix.h"

namespace gameswf {
// size about 0x64 (never allocated alone)
struct button_record {
    HEADER_INLINE button_record(const gameswf::button_record &); // 0x3f1862
    HEADER_INLINE button_record(); // 0x3f2498
    bool read(gameswf::stream *, int, gameswf::movie_definition_sub *); // 0x3f101c

    bool m_unk_0; // +0x0
    bool m_unk_1; // +0x1
    bool m_unk_2; // +0x2
    bool m_unk_3; // +0x3
    bool m_unk_4; // +0x4
    bool m_unk_5; // +0x5
    int m_unk_8; // +0x8
    int m_unk_C; // +0xC
    int m_unk_10; // +0x10
    gameswf::matrix m_matrix; // +0x14
    gameswf::cxform m_cxform; // +0x2C
    gameswf::effect m_effect; // +0x4C
    int m_unk_60; // +0x60
};
}
SIZE_IS(gameswf::button_record, 0x64); // estimated
AT(gameswf::button_record, m_unk_0, 0x0);
AT(gameswf::button_record, m_unk_8, 0x8);
AT(gameswf::button_record, m_unk_60, 0x60);
