#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/array.h"
#include "gameswf/character_def.h"
#include "gameswf/hash.h"
#include "gameswf/shape_character_def.h"
#include "gameswf/smart_ptr.h"
#include "gameswf/tu_string.h"

namespace gameswf {
// size 0x88
struct font : gameswf::character_def {
    struct kerning_pair;
    template<typename T0> struct simple_code_hash;
    struct zone_record;
    // size about 0x4 (never allocated alone)
    struct kerning_pair {

        int m_unk_0; // +0x0
    };
    // size not seen
    struct zone_record {
        struct zone_data;
    };
    virtual ~font(); // slot +0x00 0x3f87ec
    HEADER_INLINE virtual bool is(int) const; // slot +0x08 0x3f91b4
    virtual void output_cached_data(gameswf::tu_file *, const gameswf::cache_options &); // slot +0x1C 0x3f8284
    virtual void input_cached_data(gameswf::tu_file *); // slot +0x20 0x3f828a

    font(gameswf::player *); // 0x3f85ac
    float get_kerning_adjustment(int, int) const; // 0x3f8290
    void copy_from(gameswf::font *); // 0x3f82d2
    void read_code_table(gameswf::stream *); // 0x3f833c
    void read_font_info(gameswf::stream *, int); // 0x3f83c0
    gameswf::shape_character_def *get_glyph_by_index(int) const; // 0x3f8450
    void read_font_alignzones(gameswf::stream *, int); // 0x3f8468
    float get_units_per_em() const; // 0x3f867c
    bool get_glyph(gameswf::glyph *, unsigned short, int) const; // 0x3f8874
    float get_height() const; // 0x3f8a86
    void read(gameswf::stream *, int, gameswf::movie_definition_sub *); // 0x3f8b7e

    gameswf::array<gameswf::smart_ptr<gameswf::shape_character_def> > m_unk_20; // +0x20
    gameswf::tu_string m_tu_string; // +0x30
    gameswf::movie_definition_sub *m_movie_definition_sub; // +0x44
    char pad_48[1]; // +0x48
    bool m_unk_49; // +0x49
    bool m_unk_4A; // +0x4A
    bool m_unk_4B; // +0x4B
    bool m_unk_4C; // +0x4C
    bool m_unk_4D; // +0x4D
    bool m_unk_4E; // +0x4E
    gameswf::hash<unsigned short, short, gameswf::font::simple_code_hash<unsigned short> > m_unk_50; // +0x50
    float m_unk_54; // +0x54
    float m_unk_58; // +0x58
    float m_unk_5C; // +0x5C
    gameswf::array<float> m_unk_60; // +0x60
    gameswf::hash<gameswf::font::kerning_pair, float, gameswf::fixed_size_hash<gameswf::font::kerning_pair> > m_unk_70; // +0x70
    bool m_unk_74; // +0x74
    gameswf::array<gameswf::font::zone_record> m_unk_78; // +0x78
};
}
SIZE_IS(gameswf::font, 0x88);
AT(gameswf::font, m_unk_20, 0x20);
AT(gameswf::font, m_unk_4E, 0x4E);
AT(gameswf::font, m_unk_78, 0x78);
SIZE_IS(gameswf::font::kerning_pair, 0x4); // estimated
AT(gameswf::font::kerning_pair, m_unk_0, 0x0);
