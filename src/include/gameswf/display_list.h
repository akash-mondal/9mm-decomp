#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/hash.h"
#include "gameswf/string_pointer_hash_functor.h"
#include "gameswf/stringi_pointer.h"

namespace gameswf {
// size about 0x14 (never allocated alone)
struct display_list {
    HEADER_INLINE ~display_list(); // 0x420154
    int find_display_index(int); // 0x3f45ee
    void remove_keypress_listener(gameswf::character *); // 0x3f4680
    void add_keypress_listener(gameswf::character *); // 0x3f46be
    gameswf::as_object *get_character_by_name_i(const gameswf::tu_stringi &); // 0x3f4706
    void clear_refs(gameswf::hash<gameswf::as_object *, bool, gameswf::fixed_size_hash<gameswf::as_object *> > *, gameswf::as_object *); // 0x3f4740
    int get_highest_depth(); // 0x3f4780
    gameswf::character *get_character_by_name(const gameswf::tu_string &); // 0x3f47b2
    void move_display_object(int, const gameswf::cxform *, const gameswf::matrix *, const gameswf::effect *, float, unsigned short); // 0x3f4814
    void dump(gameswf::tu_string &); // 0x3f4914
    void swap_characters(gameswf::character *, gameswf::character *); // 0x3f49e8
    void display(); // 0x3f4a92
    void construct(); // 0x3f4c2e
    bool advance(float); // 0x3f4cd4
    void change_character_depth(gameswf::character *, int); // 0x3f4da8
    void remove(int); // 0x3f4e32
    void clear_unaffected(gameswf::array<int> &); // 0x3f4f36
    void clear(); // 0x3f4f8e
    void remove_display_object(int, int); // 0x3f4fb8
    void remove_display_object(gameswf::character *); // 0x3f5098
    void add_display_object(gameswf::character *, int, bool, const gameswf::cxform *, const gameswf::matrix *, const gameswf::effect *, float, unsigned short); // 0x3f50ca
    void replace_display_object(gameswf::character *, int, const gameswf::cxform *, const gameswf::matrix *, const gameswf::effect *, float, unsigned short); // 0x3f528e
    gameswf::as_object *get_character_at_depth(int); // 0x3f54c6

    int m_unk_0; // +0x0
    int m_unk_4; // +0x4
    int m_unk_8; // +0x8
    bool m_unk_C; // +0xC
    gameswf::hash<gameswf::stringi_pointer, gameswf::character *, gameswf::string_pointer_hash_functor<gameswf::stringi_pointer> > m_unk_10; // +0x10
};
}
SIZE_IS(gameswf::display_list, 0x14); // estimated
AT(gameswf::display_list, m_unk_0, 0x0);
AT(gameswf::display_list, m_unk_8, 0x8);
AT(gameswf::display_list, m_unk_10, 0x10);
