#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/array.h"
#include "gameswf/as_object.h"
#include "gameswf/as_value.h"
#include "gameswf/blend_mode.h"
#include "gameswf/character.h"
#include "gameswf/character_def.h"
#include "gameswf/display_list.h"
#include "gameswf/hash.h"
#include "gameswf/permanent_string_cache.h"
#include "gameswf/ref_counted.h"
#include "gameswf/smart_ptr.h"
#include "gameswf/smart_ptr_proxy.h"
#include "gameswf/stringi_hash_functor.h"
#include "gameswf/tu_string.h"
#include "gameswf/tu_stringi.h"

namespace gameswf {
// size 0xDC
struct player : gameswf::ref_counted {
    virtual ~player(); // slot +0x00 0x40ea70

    player(gameswf::player_context *); // 0x40fd30
    gameswf::as_object *get_global() const; // 0x40e3ac
    void set_as_garbage(); // 0x40e3b8
    gameswf::as_object *get_stage() const; // 0x40e3c4
    void set_workdir(const char *); // 0x40e3d0
    const char *get_workdir() const; // 0x40e4b2
    gameswf::sprite_instance *create_sprite_instance(gameswf::movie_definition_sub *, gameswf::root *, gameswf::character *, int); // 0x40e4cc
    void clear_unused_instances(); // 0x40e5c6
    gameswf::edit_text_character *create_edit_text_character(gameswf::edit_text_character_def *, gameswf::character *, int); // 0x40e618
    gameswf::character *create_generic_character(gameswf::character_def *, gameswf::character *, int); // 0x40e6e6
    void set_root(gameswf::root *); // 0x40e7b4
    gameswf::root *get_root(); // 0x40e7c6
    void clear_heap(); // 0x40e804
    void clear_garbage(); // 0x40e868
    void clear_library(); // 0x40e962
    gameswf::movie_def_impl *create_movie(const char *); // 0x40ec08
    gameswf::smart_ptr<gameswf::root> load_file(const char *); // 0x40ee40
    void action_init(); // 0x40ef0e
    void notify_unused_instance(gameswf::character *); // 0x40fff4

    // marks an object as reached by the garbage collection of this round
    FORCE_INLINE void set_alive(gameswf::as_object *object) { object->m_unk_34 = m_unk_30; }

    gameswf::array<gameswf::smart_ptr<gameswf::as_object> > m_unk_C; // +0xC
    gameswf::array<gameswf::smart_ptr<gameswf::character> > m_unk_1C; // +0x1C
    gameswf::permanent_string_cache m_permanent_string_cache; // +0x2C
    int m_unk_30; // +0x30
    gameswf::smart_ptr<gameswf::as_object> m_global; // +0x34
    gameswf::smart_ptr<gameswf::as_object> m_stage; // +0x38
    unsigned long long m_unk_3C; // +0x3C start time in milliseconds
    gameswf::smart_ptr_proxy m_unk_44; // +0x44
    gameswf::tu_string m_unk_4C; // +0x4C
    gameswf::hash<gameswf::tu_stringi, gameswf::smart_ptr<gameswf::character_def>, gameswf::stringi_hash_functor<gameswf::tu_stringi> > m_unk_60; // +0x60
    gameswf::tu_string m_unk_64; // +0x64
    gameswf::as_value m_unk_78; // +0x78
    gameswf::as_value m_unk_84; // +0x84
    RenderFX *m_renderFX; // +0x90
    bool m_unk_94; // +0x94
    bool m_unk_95; // +0x95
    gameswf::array<gameswf::blend_mode::id> m_unk_98; // +0x98
    gameswf::player_context *m_context; // +0xA8
    gameswf::array<gameswf::smart_ptr<gameswf::character> > m_unk_AC; // +0xAC
    gameswf::array<gameswf::smart_ptr<gameswf::character> > m_unk_BC; // +0xBC
    gameswf::array<gameswf::smart_ptr<gameswf::character> > m_unk_CC; // +0xCC
};
}
SIZE_IS(gameswf::player, 0xDC);
AT(gameswf::player, m_unk_C, 0xC);
AT(gameswf::player, m_unk_64, 0x64);
AT(gameswf::player, m_unk_CC, 0xCC);
