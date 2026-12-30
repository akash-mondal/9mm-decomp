#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/array.h"
#include "gameswf/as_function.h"
#include "gameswf/except_info.h"
#include "gameswf/membuf.h"
#include "gameswf/smart_ptr.h"
#include "gameswf/traits_info.h"

namespace gameswf {
// size 0xBC
struct as_3_function : gameswf::as_function {
    virtual ~as_3_function(); // slot +0x00 0x3efa16
    virtual bool is(int) const; // slot +0x08 0x3f0d94
    virtual void operator()(const gameswf::fn_call &); // slot +0x64 0x3f07da

    as_3_function(gameswf::abc_def *, int, gameswf::player *); // 0x3efaac
    void read_body(gameswf::stream *); // 0x3ef6fa
    bool read(gameswf::stream *); // 0x3ef89e
    void execute(gameswf::array<gameswf::as_value> &, gameswf::array<gameswf::as_value> &, gameswf::array<gameswf::as_value> &, gameswf::as_value *); // 0x3efc42

    int m_unk_38; // +0x38
    int m_unk_3C; // +0x3C
    int m_unk_40; // +0x40
    gameswf::abc_def *m_abc_def; // +0x44
    int m_unk_48; // +0x48
    gameswf::array<int> m_unk_4C; // +0x4C
    int m_unk_5C; // +0x5C
    bool m_unk_60; // +0x60
    gameswf::array<gameswf::option_detail> m_unk_64; // +0x64
    int m_unk_74; // +0x74
    int m_unk_78; // +0x78
    int m_unk_7C; // +0x7C
    int m_unk_80; // +0x80
    int m_unk_84; // +0x84
    gameswf::membuf m_membuf; // +0x88
    gameswf::array<gameswf::smart_ptr<gameswf::except_info> > m_unk_98; // +0x98
    gameswf::array<gameswf::smart_ptr<gameswf::traits_info> > m_unk_A8; // +0xA8
    char pad_B8[4]; // +0xB8
};
}
SIZE_IS(gameswf::as_3_function, 0xBC);
AT(gameswf::as_3_function, m_unk_38, 0x38);
AT(gameswf::as_3_function, m_unk_64, 0x64);
AT(gameswf::as_3_function, m_unk_A8, 0xA8);
