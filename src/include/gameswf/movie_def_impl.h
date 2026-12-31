#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/abc_def.h"
#include "gameswf/array.h"
#include "gameswf/bitmap_character_def.h"
#include "gameswf/bitmap_info.h"
#include "gameswf/character_def.h"
#include "gameswf/font.h"
#include "gameswf/hash.h"
#include "gameswf/import_info.h"
#include "gameswf/jpeg.h"
#include "gameswf/movie_definition.h"
#include "gameswf/movie_definition_sub.h"
#include "gameswf/rect.h"
#include "gameswf/smart_ptr.h"
#include "gameswf/sound_sample.h"
#include "gameswf/string_pointer_hash_functor.h"
#include "gameswf/stringi_hash_functor.h"
#include "gameswf/stringi_pointer.h"
#include "gameswf/tu_string.h"
#include "gameswf/tu_stringi.h"

namespace gameswf {
// size 0x128
struct movie_def_impl : gameswf::movie_definition_sub {
    virtual ~movie_def_impl(); // slot +0x00 0x407748
    HEADER_INLINE virtual bool is(int) const; // slot +0x08 0x409682
    virtual void output_cached_data(gameswf::tu_file *, const gameswf::cache_options &); // slot +0x1C 0x406cba
    virtual void input_cached_data(gameswf::tu_file *); // slot +0x20 0x4074b6
    virtual gameswf::as_function *instanciate_class(gameswf::character *) const; // slot +0x28 0x407c42
    virtual int get_version() const; // slot +0x2C 0x406a1c
    virtual float get_width_pixels() const; // slot +0x30 0x406c18
    virtual float get_height_pixels() const; // slot +0x34 0x406bee
    virtual float get_frame_rate() const; // slot +0x3C 0x4069fc
    virtual gameswf::root *create_instance(); // slot +0x40 0x3ff124
    virtual void visit_imported_movies(gameswf::movie_definition::import_visitor *); // slot +0x44 0x407ee8
    virtual int get_bitmap_info_count() const; // slot +0x48 0x406a82
    virtual gameswf::bitmap_info *get_bitmap_info(int) const; // slot +0x4C 0x406a90
    virtual gameswf::array<gameswf::execute_tag *> *get_playlist(int); // slot +0x50 0x406c54
    virtual gameswf::array<gameswf::execute_tag *> *get_init_actions(int); // slot +0x54 0x406c42
    virtual gameswf::font *get_exported_resource(const gameswf::tu_string &); // slot +0x58 0x407bb4
    virtual gameswf::button_character_definition *get_character_def(int); // slot +0x5C 0x4075dc
    virtual bool get_labeled_frame(const gameswf::tu_stringi &, int *); // slot +0x60 0x406ba6
    virtual void add_symbol_class(int, const gameswf::tu_string &); // slot +0x64 0x4076b4
    virtual void add_scene(int, const gameswf::tu_string &); // slot +0x68 0x40768e
    virtual void add_frame_label(int, const gameswf::tu_string &); // slot +0x6C 0x407668
    virtual void add_abc(gameswf::tu_string &, gameswf::abc_def *); // slot +0x70 0x406af4
    virtual void add_character(int, gameswf::character_def *); // slot +0x74 0x40761e
    virtual void add_font(int, gameswf::font *); // slot +0x78 0x406e8a
    virtual gameswf::font *get_font(int); // slot +0x7C 0x406e48
    virtual void add_execute_tag(gameswf::execute_tag *); // slot +0x80 0x406c66
    virtual void add_init_action(int, gameswf::execute_tag *); // slot +0x84 0x406c8a
    HEADER_INLINE virtual bool has_init_actions(); // slot +0x88 0x408054
    virtual int add_frame_name(const char *); // slot +0x8C 0x407e2a
    virtual void set_jpeg_loader(gameswf::jpeg::input *); // slot +0x90 0x406a62
    virtual gameswf::jpeg::input *get_jpeg_loader(); // slot +0x94 0x406a74
    virtual gameswf::bitmap_character_def *get_bitmap_character(int); // slot +0x98 0x4070da
    virtual void add_bitmap_character(int, gameswf::bitmap_character_def *); // slot +0x9C 0x406dd8
    virtual const gameswf::sound_sample *get_sound_sample(int); // slot +0xA0 0x40711c
    virtual void add_sound_sample(int, gameswf::sound_sample *); // slot +0xA4 0x40715e
    virtual void export_resource(const gameswf::tu_string &, gameswf::character_def *); // slot +0xA8 0x407910
    virtual void add_import(const gameswf::tu_string &, int, const gameswf::tu_string &); // slot +0xAC 0x4076da
    virtual void add_bitmap_info(gameswf::bitmap_info *); // slot +0xB0 0x406b34
    virtual gameswf::create_bitmaps_flag get_create_bitmaps() const; // slot +0xB4 0x406a46
    virtual gameswf::create_font_shapes_flag get_create_font_shapes() const; // slot +0xB8 0x406a54
    HEADER_INLINE virtual bool is_multithread() const; // slot +0xBC 0x408064

    movie_def_impl(gameswf::player *, gameswf::create_bitmaps_flag, gameswf::create_font_shapes_flag); // 0x406ed4
    gameswf::root *create_root(); // 0x3fef1e
    void set_frame_rate(float); // 0x406a0a
    int get_file_bytes() const; // 0x406a2a
    int get_loaded_bytes() const; // 0x406a38
    void read_tags(); // 0x4071a8
    void read(gameswf::tu_file *); // 0x4072f4

    int m_unk_38; // +0x38
    int m_unk_3C; // +0x3C
    char pad_40[1]; // +0x40
    bool m_unk_41; // +0x41
    gameswf::hash<int, gameswf::smart_ptr<gameswf::character_def>, gameswf::fixed_size_hash<int> > m_unk_44; // +0x44
    gameswf::hash<int, gameswf::smart_ptr<gameswf::font>, gameswf::fixed_size_hash<int> > m_unk_48; // +0x48
    gameswf::hash<int, gameswf::smart_ptr<gameswf::bitmap_character_def>, gameswf::fixed_size_hash<int> > m_unk_4C; // +0x4C
    gameswf::hash<int, gameswf::smart_ptr<gameswf::sound_sample>, gameswf::fixed_size_hash<int> > m_unk_50; // +0x50
    gameswf::array<gameswf::array<gameswf::execute_tag *> > m_unk_54; // +0x54
    gameswf::array<gameswf::array<gameswf::execute_tag *> > m_unk_64; // +0x64
    gameswf::hash<gameswf::stringi_pointer, int, gameswf::string_pointer_hash_functor<gameswf::stringi_pointer> > m_unk_74; // +0x74
    gameswf::hash<gameswf::tu_stringi, gameswf::smart_ptr<gameswf::character_def>, gameswf::stringi_hash_functor<gameswf::tu_stringi> > m_unk_78; // +0x78
    gameswf::array<gameswf::import_info> m_unk_7C; // +0x7C
    gameswf::array<gameswf::smart_ptr<gameswf::movie_definition> > m_unk_8C; // +0x8C
    gameswf::array<gameswf::smart_ptr<gameswf::bitmap_info> > m_unk_9C; // +0x9C
    gameswf::create_bitmaps_flag m_create_bitmaps; // +0xAC
    gameswf::create_font_shapes_flag m_create_font_shapes; // +0xB0
    gameswf::rect m_rect; // +0xB4
    float m_frame_rate; // +0xC4
    int m_version; // +0xC8
    int m_loaded_bytes; // +0xCC
    gameswf::jpeg::input *m_jpeg_loader; // +0xD0
    gameswf::stream *m_stream; // +0xD4
    int m_file_bytes; // +0xD8
    gameswf::tu_file *m_unk_DC; // +0xDC
    gameswf::tu_file *m_unk_E0; // +0xE0
    int m_unk_E4; // +0xE4
    gameswf::smart_ptr<gameswf::root> m_root; // +0xE8
    bool m_has_init_actions; // +0xEC
    int m_unk_F0; // +0xF0
    int m_unk_F4; // +0xF4
    int m_unk_F8; // +0xF8
    int m_unk_FC; // +0xFC
    int m_unk_100; // +0x100
    gameswf::tu_string m_tu_string; // +0x104
    gameswf::smart_ptr<gameswf::abc_def> m_unk_118; // +0x118
    gameswf::hash<int, gameswf::tu_string, gameswf::fixed_size_hash<int> > m_unk_11C; // +0x11C
    gameswf::hash<int, gameswf::tu_string, gameswf::fixed_size_hash<int> > m_unk_120; // +0x120
    gameswf::hash<int, gameswf::tu_string, gameswf::fixed_size_hash<int> > m_unk_124; // +0x124
};
}
SIZE_IS(gameswf::movie_def_impl, 0x128);
AT(gameswf::movie_def_impl, m_unk_38, 0x38);
AT(gameswf::movie_def_impl, m_loaded_bytes, 0xCC);
AT(gameswf::movie_def_impl, m_unk_124, 0x124);
