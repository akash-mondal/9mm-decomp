#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/hash.h"
#include "gameswf/jpeg.h"
#include "gameswf/movie_definition.h"

namespace gameswf {
// size about 0x38 (never allocated alone)
struct movie_definition_sub : gameswf::movie_definition {
    HEADER_INLINE virtual ~movie_definition_sub(); // slot +0x00 0x409a8a
    HEADER_INLINE virtual bool is(int) const; // slot +0x08 0x408026
    HEADER_INLINE virtual int get_frame_count() const; // slot +0x38 0x408040
    virtual gameswf::array<gameswf::execute_tag *> *get_playlist(int) = 0; // slot +0x50
    virtual gameswf::array<gameswf::execute_tag *> *get_init_actions(int) = 0; // slot +0x54
    virtual gameswf::font *get_exported_resource(const gameswf::tu_string &) = 0; // slot +0x58
    virtual gameswf::button_character_definition *get_character_def(int) = 0; // slot +0x5C
    virtual bool get_labeled_frame(const gameswf::tu_stringi &, int *) = 0; // slot +0x60
    virtual void add_symbol_class(int, const gameswf::tu_string &) = 0; // slot +0x64
    virtual void add_scene(int, const gameswf::tu_string &) = 0; // slot +0x68
    virtual void add_frame_label(int, const gameswf::tu_string &) = 0; // slot +0x6C
    virtual void add_abc(gameswf::tu_string &, gameswf::abc_def *) = 0; // slot +0x70
    virtual void add_character(int, gameswf::character_def *) = 0; // slot +0x74
    virtual void add_font(int, gameswf::font *) = 0; // slot +0x78
    virtual gameswf::font *get_font(int) = 0; // slot +0x7C
    virtual void add_execute_tag(gameswf::execute_tag *) = 0; // slot +0x80
    virtual void add_init_action(int, gameswf::execute_tag *) = 0; // slot +0x84
    virtual bool has_init_actions() = 0; // slot +0x88
    virtual int add_frame_name(const char *) = 0; // slot +0x8C
    virtual void set_jpeg_loader(gameswf::jpeg::input *) = 0; // slot +0x90
    virtual gameswf::jpeg::input *get_jpeg_loader() = 0; // slot +0x94
    virtual gameswf::bitmap_character_def *get_bitmap_character(int) = 0; // slot +0x98
    virtual void add_bitmap_character(int, gameswf::bitmap_character_def *) = 0; // slot +0x9C
    virtual const gameswf::sound_sample *get_sound_sample(int) = 0; // slot +0xA0
    virtual void add_sound_sample(int, gameswf::sound_sample *) = 0; // slot +0xA4
    virtual void export_resource(const gameswf::tu_string &, gameswf::character_def *) = 0; // slot +0xA8
    virtual void add_import(const gameswf::tu_string &, int, const gameswf::tu_string &) = 0; // slot +0xAC
    virtual void add_bitmap_info(gameswf::bitmap_info *) = 0; // slot +0xB0
    virtual gameswf::create_bitmaps_flag get_create_bitmaps() const = 0; // slot +0xB4
    virtual gameswf::create_font_shapes_flag get_create_font_shapes() const = 0; // slot +0xB8
    HEADER_INLINE virtual bool is_multithread() const; // slot +0xBC 0x40804c

    HEADER_INLINE movie_definition_sub(gameswf::player *); // 0x409ec2

    int m_unk_20; // +0x20
    int m_unk_24; // +0x24
    int m_unk_28; // +0x28
    bool m_unk_2C; // +0x2C
    bool m_unk_2D; // +0x2D
    bool m_unk_2E; // +0x2E
    gameswf::hash<int, gameswf::cxform *, gameswf::fixed_size_hash<int> > m_unk_30; // +0x30
    gameswf::hash<int, gameswf::matrix *, gameswf::fixed_size_hash<int> > m_unk_34; // +0x34
};
}
SIZE_IS(gameswf::movie_definition_sub, 0x38); // estimated
AT(gameswf::movie_definition_sub, m_unk_20, 0x20);
AT(gameswf::movie_definition_sub, m_unk_2D, 0x2D);
AT(gameswf::movie_definition_sub, m_unk_34, 0x34);
