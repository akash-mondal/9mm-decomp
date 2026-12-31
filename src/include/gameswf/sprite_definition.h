#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/array.h"
#include "gameswf/hash.h"
#include "gameswf/jpeg.h"
#include "gameswf/movie_definition.h"
#include "gameswf/movie_definition_sub.h"
#include "gameswf/string_pointer_hash_functor.h"
#include "gameswf/stringi_pointer.h"

namespace gameswf {
// size 0x5C
struct sprite_definition : gameswf::movie_definition_sub {
    virtual ~sprite_definition(); // slot +0x00 0x420432
    HEADER_INLINE virtual bool is(int) const; // slot +0x08 0x4206cc
    virtual gameswf::character *create_character_instance(gameswf::character *, int); // slot +0x18 0x401cd4
    HEADER_INLINE virtual void output_cached_data(gameswf::tu_file *, const gameswf::cache_options &); // slot +0x1C 0x4205ca
    HEADER_INLINE virtual void input_cached_data(gameswf::tu_file *); // slot +0x20 0x4205d0
    HEADER_INLINE virtual int get_version() const; // slot +0x2C 0x4204ea
    HEADER_INLINE virtual float get_width_pixels() const; // slot +0x30 0x4204be
    HEADER_INLINE virtual float get_height_pixels() const; // slot +0x34 0x4204c6
    HEADER_INLINE virtual float get_frame_rate() const; // slot +0x3C 0x4204ce
    HEADER_INLINE virtual gameswf::root *create_instance(); // slot +0x40 0x4205d6
    HEADER_INLINE virtual void visit_imported_movies(gameswf::movie_definition::import_visitor *); // slot +0x44 0x4205b0
    HEADER_INLINE virtual int get_bitmap_info_count() const; // slot +0x48 0x420580
    HEADER_INLINE virtual gameswf::bitmap_info *get_bitmap_info(int) const; // slot +0x4C 0x420588
    HEADER_INLINE virtual gameswf::array<gameswf::execute_tag *> *get_playlist(int); // slot +0x50 0x4205ee
    HEADER_INLINE virtual gameswf::array<gameswf::execute_tag *> *get_init_actions(int); // slot +0x54 0x4205e6
    HEADER_INLINE virtual gameswf::font *get_exported_resource(const gameswf::tu_string &); // slot +0x58 0x420596
    HEADER_INLINE virtual gameswf::button_character_definition *get_character_def(int); // slot +0x5C 0x4205b6
    HEADER_INLINE virtual bool get_labeled_frame(const gameswf::tu_stringi &, int *); // slot +0x60 0x420684
    HEADER_INLINE virtual void add_symbol_class(int, const gameswf::tu_string &); // slot +0x64 0x42050c
    HEADER_INLINE virtual void add_scene(int, const gameswf::tu_string &); // slot +0x68 0x420512
    HEADER_INLINE virtual void add_frame_label(int, const gameswf::tu_string &); // slot +0x6C 0x420518
    HEADER_INLINE virtual void add_abc(gameswf::tu_string &, gameswf::abc_def *); // slot +0x70 0x420506
    HEADER_INLINE virtual void add_character(int, gameswf::character_def *); // slot +0x74 0x420650
    HEADER_INLINE virtual void add_font(int, gameswf::font *); // slot +0x78 0x420640
    HEADER_INLINE virtual gameswf::font *get_font(int); // slot +0x7C 0x42051e
    HEADER_INLINE virtual void add_execute_tag(gameswf::execute_tag *); // slot +0x80 0x420660
    HEADER_INLINE virtual void add_init_action(int, gameswf::execute_tag *); // slot +0x84 0x420600
    HEADER_INLINE virtual bool has_init_actions(); // slot +0x88 0x4205de
    HEADER_INLINE virtual int add_frame_name(const char *); // slot +0x8C 0x420746
    HEADER_INLINE virtual void set_jpeg_loader(gameswf::jpeg::input *); // slot +0x90 0x420532
    HEADER_INLINE virtual gameswf::jpeg::input *get_jpeg_loader(); // slot +0x94 0x420538
    HEADER_INLINE virtual gameswf::bitmap_character_def *get_bitmap_character(int); // slot +0x98 0x420540
    HEADER_INLINE virtual void add_bitmap_character(int, gameswf::bitmap_character_def *); // slot +0x9C 0x420630
    HEADER_INLINE virtual const gameswf::sound_sample *get_sound_sample(int); // slot +0xA0 0x420558
    HEADER_INLINE virtual void add_sound_sample(int, gameswf::sound_sample *); // slot +0xA4 0x420620
    HEADER_INLINE virtual void export_resource(const gameswf::tu_string &, gameswf::character_def *); // slot +0xA8 0x420610
    HEADER_INLINE virtual void add_import(const gameswf::tu_string &, int, const gameswf::tu_string &); // slot +0xAC 0x4205aa
    HEADER_INLINE virtual void add_bitmap_info(gameswf::bitmap_info *); // slot +0xB0 0x420590
    HEADER_INLINE virtual gameswf::create_bitmaps_flag get_create_bitmaps() const; // slot +0xB4 0x420570
    HEADER_INLINE virtual gameswf::create_font_shapes_flag get_create_font_shapes() const; // slot +0xB8 0x420578

    sprite_definition(gameswf::player *, gameswf::movie_definition_sub *); // 0x420228
    void read(gameswf::stream *); // 0x4202de

    int m_unk_38; // +0x38
    int m_unk_3C; // +0x3C
    char pad_40[1]; // +0x40
    bool m_unk_41; // +0x41
    gameswf::movie_definition_sub *m_movie_definition_sub; // +0x44
    gameswf::array<gameswf::array<gameswf::execute_tag *> > m_unk_48; // +0x48
    gameswf::hash<gameswf::stringi_pointer, int, gameswf::string_pointer_hash_functor<gameswf::stringi_pointer> > m_unk_58; // +0x58
};
}
SIZE_IS(gameswf::sprite_definition, 0x5C);
AT(gameswf::sprite_definition, m_unk_38, 0x38);
AT(gameswf::sprite_definition, m_movie_definition_sub, 0x44);
AT(gameswf::sprite_definition, m_unk_58, 0x58);
