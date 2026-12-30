#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/array.h"
#include "gameswf/as_function.h"
#include "gameswf/as_transform.h"
#include "gameswf/character.h"
#include "gameswf/display_list.h"
#include "gameswf/smart_ptr.h"

namespace gameswf {
// size 0x100
struct sprite_instance : gameswf::character {
    struct init_actions;
    // size about 0x20 (never allocated alone)
    struct init_actions {
        HEADER_INLINE ~init_actions(); // 0x420176

        char pad_0[16]; // +0x0
        gameswf::array<bool> m_unk_10; // +0x10
    };
    virtual ~sprite_instance(); // slot +0x00 0x41c9ae
    HEADER_INLINE virtual bool is(int) const; // slot +0x08 0x41f74e
    HEADER_INLINE virtual const char *_typeof(); // slot +0x18 0x41f7b8
    virtual bool set_member(const gameswf::tu_stringi &, const gameswf::as_value &); // slot +0x1C 0x41e83a
    virtual bool get_member(const gameswf::tu_stringi &, gameswf::as_value *); // slot +0x20 0x41e378
    virtual bool on_event(const gameswf::event_id &); // slot +0x2C 0x41ccf6
    virtual void enumerate(gameswf::as_environment *) throw(); // slot +0x30 0x41c2c2
    virtual void clear_refs(gameswf::hash<gameswf::as_object *, bool, gameswf::fixed_size_hash<gameswf::as_object *> > *, gameswf::as_object *); // slot +0x40 0x41bd8a
    virtual void this_alive(); // slot +0x44 0x41ed6a
    virtual void dump(gameswf::tu_string &); // slot +0x4C 0x41c1e8
    virtual gameswf::as_environment *get_environment(); // slot +0x58 0x41f048
    virtual void advance(float); // slot +0x5C 0x41d09e
    virtual void notify_set_member(const gameswf::tu_stringi &, const gameswf::as_value &); // slot +0x60 0x41db64
    virtual void recycle(gameswf::character *, int); // slot +0x64 0x41c7d8
    virtual gameswf::character *get_topmost_mouse_entity(float, float); // slot +0x68 0x41d81a
    virtual bool hit_test(float, float); // slot +0x6C 0x41de10
    HEADER_INLINE virtual void get_mouse_state(int *, int *, int *); // slot +0x70 0x41f7a0
    HEADER_INLINE virtual float get_pixel_scale() const; // slot +0x78 0x41f788
    HEADER_INLINE virtual bool get_character(int); // slot +0x7C 0x41f780
    HEADER_INLINE virtual gameswf::movie_definition_sub *get_movie_definition(); // slot +0x80 0x41fc1e
    virtual gameswf::character_def *find_exported_resource(const gameswf::tu_string &); // slot +0x84 0x41ecca
    virtual int call_method_args(const char *, const char *, char *); // slot +0x8C 0x41cca2
    virtual gameswf::tu_string call_method(const char *, gameswf::as_value *, int); // slot +0x90 0x41be08
    virtual void set_play_state(gameswf::character::play_state); // slot +0x94 0x41dc72
    virtual gameswf::character::play_state get_play_state() const; // slot +0x98 0x41bcd0
    virtual bool goto_labeled_frame(const gameswf::tu_stringi &); // slot +0x9C 0x41bf0a
    virtual int find_previous_replace_or_add_tag(int, int, int); // slot +0xA0 0x41bfb2
    virtual void clear_display_objects(); // slot +0xA4 0x41be90
    virtual void remove_display_object(gameswf::character *); // slot +0xA8 0x41be56
    virtual gameswf::generic_character *replace_me(gameswf::character_def *); // slot +0xAC 0x41ea34
    virtual gameswf::character *replace_me(gameswf::movie_definition *); // slot +0xB0 0x41f598
    virtual gameswf::button_character_instance *add_display_object(unsigned short, const gameswf::tu_string &, const gameswf::array<gameswf::swf_event *> &, int, bool, const gameswf::cxform *, const gameswf::matrix *, const gameswf::effect *, float, unsigned short); // slot +0xB4 0x41d618
    virtual void move_display_object(int, const gameswf::cxform *, const gameswf::matrix *, const gameswf::effect *, float, unsigned short); // slot +0xB8 0x41beb4
    virtual void replace_display_object(unsigned short, const char *, int, const gameswf::cxform *, const gameswf::matrix *, const gameswf::effect *, float, unsigned short); // slot +0xBC 0x41e704
    virtual void replace_display_object(gameswf::character *, const char *, int, const gameswf::cxform *, const gameswf::matrix *, const gameswf::effect *, float, unsigned short); // slot +0xC0 0x41de3c
    virtual void remove_display_object(int, int); // slot +0xC4 0x41bea0
    virtual void execute_frame_tags(int, bool); // slot +0xC8 0x41cb0e
    virtual void add_action_buffer(gameswf::action_buffer *); // slot +0xCC 0x41bd6a
    virtual void do_actions(const gameswf::array<gameswf::action_buffer *> &); // slot +0xD0 0x41c0de
    virtual gameswf::sprite_instance *clone_display_object(const gameswf::tu_string &, int); // slot +0xD4 0x41f2be
    virtual void remove_display_object(const gameswf::tu_string &); // slot +0xD8 0x41c1a0
    virtual void get_drag_state(gameswf::character::drag_state *); // slot +0xDC 0x41bce0
    virtual void set_drag_state(const gameswf::character::drag_state &); // slot +0xE0 0x41d98e
    virtual void stop_drag(); // slot +0xE4 0x41be6a
    virtual void call_frame_actions(const gameswf::as_value &); // slot +0xE8 0x41c336
    HEADER_INLINE virtual void set_background_color(const gameswf::rgba &); // slot +0xEC 0x41f89e
    HEADER_INLINE virtual float get_background_alpha() const; // slot +0xF4 0x41f888
    virtual void set_variable(const char *, const char *); // slot +0x108 0x41e616
    virtual void set_variable(const char *, const wchar_t *); // slot +0x10C 0x41d536
    virtual const char *get_variable(const char *) const; // slot +0x110 0x41c6b6
    virtual void update_world_matrix(); // slot +0x118 0x41c15c
    virtual void update_world_cxform(); // slot +0x11C 0x41c118
    virtual void display(); // slot +0x120 0x41eb28
    virtual void get_bound(gameswf::rect *); // slot +0x12C 0x41c032
    HEADER_INLINE virtual gameswf::character_def *get_character_def(); // slot +0x130 0x41fc2c
    HEADER_INLINE virtual gameswf::character *get_root_movie(); // slot +0x134 0x41f872
    HEADER_INLINE virtual unsigned short get_current_frame() const; // slot +0x138 0x41f770
    HEADER_INLINE virtual int get_frame_count() const; // slot +0x13C 0x41fc06
    HEADER_INLINE virtual int get_loading_frame() const; // slot +0x140 0x41f7c2
    virtual void construct(); // slot +0x148 0x41bf5c
    virtual bool goto_frame(int); // slot +0x14C 0x41d9de
    virtual bool has_keypress_event(); // slot +0x158 0x41ca7a
    virtual bool can_handle_mouse_event(); // slot +0x15C 0x41bed0
    virtual bool is_enabled() const; // slot +0x170 0x41e5ba
    virtual void attach_display_callback(const char *, void (*)(gameswf::render_state &, void *), void *); // slot +0x174 0x41c5be

    sprite_instance(gameswf::player *, gameswf::movie_definition_sub *, gameswf::root *, gameswf::character *, int); // 0x41e07a
    void set_frame_script(int); // 0x41bd20
    int get_highest_depth(); // 0x41be80
    void set_fps(float); // 0x41bf9c
    bool goto_frame(const gameswf::tu_string &); // 0x41c266
    void add_script(int, gameswf::as_function *); // 0x41c48c
    void execute_frame_tags_reverse(int); // 0x41c546
    void do_init_actions(); // 0x41ce6e
    void do_actions(); // 0x41ced6
    int get_loaded_bytes() const; // 0x41d4ba
    int get_file_bytes() const; // 0x41d4f8
    bool hit_test(float, float, bool); // 0x41dcd6
    gameswf::sprite_instance *add_empty_movieclip(const char *, int); // 0x41df14
    gameswf::as_transform *get_transform(); // 0x41e2e6
    gameswf::canvas *get_canvas(); // 0x41e496
    gameswf::sprite_instance *attach_movie(const gameswf::tu_string &, gameswf::tu_string, int); // 0x41ee1e
    bool hit_test(gameswf::character *); // 0x41ef2c
    gameswf::edit_text_character *create_text_field(const char *, int, int, int, int, int); // 0x41f0d6

    gameswf::movie_definition_sub *m_movie_definition; // +0xA0
    gameswf::root *m_root; // +0xA4
    gameswf::display_list m_display_list; // +0xA8
    gameswf::array<gameswf::action_buffer *> m_unk_BC; // +0xBC
    gameswf::array<gameswf::action_buffer *> m_unk_CC; // +0xCC
    gameswf::as_object *m_unk_DC; // +0xDC
    gameswf::as_environment *m_as_environment; // +0xE0
    unsigned short m_current_frame; // +0xE4
    char m_play_state; // +0xE6
    bool m_unk_E7; // +0xE7
    bool m_unk_E8; // +0xE8
    bool m_unk_E9; // +0xE9
    bool m_unk_EA; // +0xEA
    bool m_unk_EB; // +0xEB
    bool m_unk_EC; // +0xEC
    gameswf::smart_ptr<gameswf::character> m_unk_F0; // +0xF0
    gameswf::smart_ptr<gameswf::as_transform> m_unk_F4; // +0xF4
    gameswf::as_object *m_unk_F8; // +0xF8
    gameswf::smart_ptr<gameswf::as_function> m_unk_FC; // +0xFC
};
}
SIZE_IS(gameswf::sprite_instance, 0x100);
AT(gameswf::sprite_instance, m_movie_definition, 0xA0);
AT(gameswf::sprite_instance, m_unk_E7, 0xE7);
AT(gameswf::sprite_instance, m_unk_FC, 0xFC);
SIZE_IS(gameswf::sprite_instance::init_actions, 0x20); // estimated
AT(gameswf::sprite_instance::init_actions, m_unk_10, 0x10);
