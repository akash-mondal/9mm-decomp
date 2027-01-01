#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/execute_tag.h"

namespace gameswf {
// size 0x54
struct place_object_2 : gameswf::execute_tag {
    HEADER_INLINE virtual ~place_object_2(); // slot +0x00 0x403548
    virtual void execute(gameswf::character *); // slot +0x08 0x3fe92c
    virtual void execute_state(gameswf::character *); // slot +0x0C 0x3fdc6e
    virtual void execute_state_reverse(gameswf::character *, int); // slot +0x10 0x3fe7e0
    virtual unsigned int get_depth_id_of_replace_or_add_tag() const; // slot +0x1C 0x3fdc7c
    HEADER_INLINE virtual unsigned short get_depth() const; // slot +0x20 0x402218
    HEADER_INLINE virtual bool is_place_tag() const; // slot +0x28 0x402224

    static gameswf::place_object_2 *read(gameswf::player *, gameswf::stream *, int, int, gameswf::movie_definition_sub *); // 0x3ff7a8

    bool m_unk_4; // +0x4
    unsigned char m_unk_5; // +0x5
    unsigned char m_unk_6; // +0x6
    bool m_unk_7; // +0x7
    bool m_unk_8; // +0x8
    unsigned char m_unk_9; // +0x9
    unsigned short m_unk_A; // +0xA
    unsigned short m_depth; // +0xC
    unsigned short m_unk_E; // +0xE
    unsigned short m_unk_10; // +0x10
    unsigned short m_unk_12; // +0x12
    const gameswf::cxform *m_cxform; // +0x14
    const gameswf::matrix *m_matrix; // +0x18
    int m_unk_1C; // +0x1C
    int m_unk_20; // +0x20
    int m_unk_24; // +0x24
    int m_unk_28; // +0x28
    float m_unk_2C; // +0x2C
    int m_unk_30; // +0x30
    int m_unk_34; // +0x34
    int m_unk_38; // +0x38
    int m_unk_3C; // +0x3C
    int m_unk_40; // +0x40
    int m_unk_44; // +0x44
    int m_unk_48; // +0x48
    int m_unk_4C; // +0x4C
    int m_unk_50; // +0x50
};
}
SIZE_IS(gameswf::place_object_2, 0x54);
AT(gameswf::place_object_2, m_unk_4, 0x4);
AT(gameswf::place_object_2, m_unk_1C, 0x1C);
AT(gameswf::place_object_2, m_unk_50, 0x50);
