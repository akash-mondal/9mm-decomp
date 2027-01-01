#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/array.h"
#include "gameswf/as_object.h"
#include "gameswf/as_value.h"
#include "gameswf/cxform.h"
#include "gameswf/filter.h"
#include "gameswf/matrix.h"
#include "gameswf/smart_ptr_proxy.h"
#include "gameswf/tu_string.h"

namespace gameswf {
// size about 0xA0 (never allocated alone)
struct character : gameswf::as_object {
    enum play_state { PLAY, STOP };
    struct custom;
    struct drag_state;
    // size 0x6C
    struct custom : gameswf::cxform {
        HEADER_INLINE custom(); // 0x47e92
        HEADER_INLINE ~custom(); // 0x403c52

        gameswf::matrix m_matrix; // +0x20
        int m_unk_38; // +0x38
        gameswf::array<gameswf::filter> m_unk_3C; // +0x3C
        gameswf::tu_string m_tu_string; // +0x4C
        void (*m_unk_60)(gameswf::render_state &, void *); // +0x60
        void *m_unk_64; // +0x64
        gameswf::scene_node *m_scene_node; // +0x68
    };
    // size about 0x20 (never allocated alone)
    struct drag_state {

        drag_state()
            : m_character(NULL), m_unk_4(false), m_unk_5(false), m_unk_6(false),
              m_unk_8(0.0f), m_unk_C(0.0f), m_unk_10(1.0f), m_unk_14(1.0f),
              m_unk_18(0.0f), m_unk_1C(0.0f)
        {
        }

        gameswf::character *m_character; // +0x0
        bool m_unk_4; // +0x4
        bool m_unk_5; // +0x5
        bool m_unk_6; // +0x6
        char pad_7[1]; // +0x7
        float m_unk_8; // +0x8
        float m_unk_C; // +0xC
        float m_unk_10; // +0x10
        float m_unk_14; // +0x14
        float m_unk_18; // +0x18
        float m_unk_1C; // +0x1C
    };
    HEADER_INLINE virtual ~character(); // slot +0x00 0x403f9c
    HEADER_INLINE virtual bool is(int) const; // slot +0x08 0x3f1526
    virtual bool set_member(const gameswf::tu_stringi &, const gameswf::as_value &); // slot +0x1C 0x3f313e
    virtual bool get_member(const gameswf::tu_stringi &, gameswf::as_value *); // slot +0x20 0x3f3a14
    virtual void enumerate(gameswf::as_environment *) throw(); // slot +0x30 0x3f2df8
    HEADER_INLINE virtual void advance(float); // slot +0x5C 0x402120
    virtual void recycle(gameswf::character *, int); // slot +0x64 0x3f3092
    HEADER_INLINE virtual gameswf::character *get_topmost_mouse_entity(float, float); // slot +0x68 0x3f41f2
    HEADER_INLINE virtual bool hit_test(float, float); // slot +0x6C 0x3f41fa
    HEADER_INLINE virtual void get_mouse_state(int *, int *, int *); // slot +0x70 0x403d06
    HEADER_INLINE virtual bool get_track_as_menu() const; // slot +0x74 0x401fbc
    HEADER_INLINE virtual float get_pixel_scale() const; // slot +0x78 0x401fc4
    HEADER_INLINE virtual bool get_character(int); // slot +0x7C 0x401fcc
    HEADER_INLINE virtual gameswf::movie_definition_sub *get_movie_definition(); // slot +0x80 0x403aac
    HEADER_INLINE virtual gameswf::character_def *find_exported_resource(const gameswf::tu_string &); // slot +0x84 0x403a48
    HEADER_INLINE virtual void call_method(const char *, const char *, ...); // slot +0x88 0x403464
    HEADER_INLINE virtual int call_method_args(const char *, const char *, char *); // slot +0x8C 0x401fd4
    HEADER_INLINE virtual gameswf::tu_string call_method(const char *, gameswf::as_value *, int); // slot +0x90 0x403492
    HEADER_INLINE virtual void set_play_state(gameswf::character::play_state); // slot +0x94 0x401fdc
    HEADER_INLINE virtual gameswf::character::play_state get_play_state() const; // slot +0x98 0x401fe2
    HEADER_INLINE virtual bool goto_labeled_frame(const gameswf::tu_stringi &); // slot +0x9C 0x401fec
    HEADER_INLINE virtual int find_previous_replace_or_add_tag(int, int, int); // slot +0xA0 0x401ff4
    HEADER_INLINE virtual void clear_display_objects(); // slot +0xA4 0x401ffc
    HEADER_INLINE virtual void remove_display_object(gameswf::character *); // slot +0xA8 0x402002
    HEADER_INLINE virtual gameswf::generic_character *replace_me(gameswf::character_def *); // slot +0xAC 0x402008
    HEADER_INLINE virtual gameswf::character *replace_me(gameswf::movie_definition *); // slot +0xB0 0x402010
    HEADER_INLINE virtual gameswf::button_character_instance *add_display_object(unsigned short, const gameswf::tu_string &, const gameswf::array<gameswf::swf_event *> &, int, bool, const gameswf::cxform *, const gameswf::matrix *, const gameswf::effect *, float, unsigned short); // slot +0xB4 0x402018
    HEADER_INLINE virtual void move_display_object(int, const gameswf::cxform *, const gameswf::matrix *, const gameswf::effect *, float, unsigned short); // slot +0xB8 0x402020
    HEADER_INLINE virtual void replace_display_object(unsigned short, const char *, int, const gameswf::cxform *, const gameswf::matrix *, const gameswf::effect *, float, unsigned short); // slot +0xBC 0x402026
    HEADER_INLINE virtual void replace_display_object(gameswf::character *, const char *, int, const gameswf::cxform *, const gameswf::matrix *, const gameswf::effect *, float, unsigned short); // slot +0xC0 0x40202c
    HEADER_INLINE virtual void remove_display_object(int, int); // slot +0xC4 0x402032
    HEADER_INLINE virtual void execute_frame_tags(int, bool); // slot +0xC8 0x402038
    HEADER_INLINE virtual void add_action_buffer(gameswf::action_buffer *); // slot +0xCC 0x40203e
    HEADER_INLINE virtual void do_actions(const gameswf::array<gameswf::action_buffer *> &); // slot +0xD0 0x402044
    HEADER_INLINE virtual gameswf::sprite_instance *clone_display_object(const gameswf::tu_string &, int); // slot +0xD4 0x40204a
    HEADER_INLINE virtual void remove_display_object(const gameswf::tu_string &); // slot +0xD8 0x402052
    HEADER_INLINE virtual void get_drag_state(gameswf::character::drag_state *); // slot +0xDC 0x403cb0
    HEADER_INLINE virtual void set_drag_state(const gameswf::character::drag_state &); // slot +0xE0 0x402058
    HEADER_INLINE virtual void stop_drag(); // slot +0xE4 0x40205e
    HEADER_INLINE virtual void call_frame_actions(const gameswf::as_value &); // slot +0xE8 0x402064
    HEADER_INLINE virtual void set_background_color(const gameswf::rgba &); // slot +0xEC 0x40206a
    HEADER_INLINE virtual void set_background_alpha(float); // slot +0xF0 0x402070
    HEADER_INLINE virtual float get_background_alpha() const; // slot +0xF4 0x402076
    HEADER_INLINE virtual void set_display_viewport(int, int, int, int); // slot +0xF8 0x40207e
    HEADER_INLINE virtual void set_display_bounds(int, int, int, int); // slot +0xFC 0x402084
    HEADER_INLINE virtual bool get_userdata(); // slot +0x100 0x40208a
    HEADER_INLINE virtual void set_userdata(void *); // slot +0x104 0x402092
    HEADER_INLINE virtual void set_variable(const char *, const char *); // slot +0x108 0x402098
    HEADER_INLINE virtual void set_variable(const char *, const wchar_t *); // slot +0x10C 0x40209e
    HEADER_INLINE virtual const char *get_variable(const char *) const; // slot +0x110 0x4020a4
    HEADER_INLINE virtual void attach_display_callback(const char *, void (*)(void *), void *); // slot +0x114 0x4020ae
    virtual void update_world_matrix(); // slot +0x118 0x3f3804
    virtual void update_world_cxform(); // slot +0x11C 0x3f2ed0
    HEADER_INLINE virtual void display(); // slot +0x120 0x3f4202
    virtual float get_height(); // slot +0x124 0x3f2db2
    virtual float get_width(); // slot +0x128 0x3f2d6c
    virtual void get_bound(gameswf::rect *); // slot +0x12C 0x3f2e02
    HEADER_INLINE virtual gameswf::character_def *get_character_def(); // slot +0x130 0x3f4208
    HEADER_INLINE virtual gameswf::character *get_root_movie(); // slot +0x134 0x403b02
    HEADER_INLINE virtual int get_current_frame() const; // slot +0x138 0x4020f4
    HEADER_INLINE virtual int get_frame_count() const; // slot +0x13C 0x4020fe
    HEADER_INLINE virtual int get_loading_frame() const; // slot +0x140 0x402108
    HEADER_INLINE virtual bool has_looped() const; // slot +0x144 0x402112
    HEADER_INLINE virtual void construct(); // slot +0x148 0x40211a
    HEADER_INLINE virtual bool goto_frame(int); // slot +0x14C 0x402130
    HEADER_INLINE virtual bool get_accept_anim_moves() const; // slot +0x150 0x402138
    HEADER_INLINE virtual void set_display_callback(void (*)(gameswf::render_state &, void *), void *); // slot +0x154 0x403d72
    HEADER_INLINE virtual bool has_keypress_event(); // slot +0x158 0x402142
    HEADER_INLINE virtual bool can_handle_mouse_event(); // slot +0x15C 0x40214a
    HEADER_INLINE virtual bool get_movie_version(); // slot +0x160 0x402152
    HEADER_INLINE virtual bool get_movie_width(); // slot +0x164 0x40215a
    HEADER_INLINE virtual bool get_movie_height(); // slot +0x168 0x402162
    HEADER_INLINE virtual float get_movie_fps(); // slot +0x16C 0x40216a
    HEADER_INLINE virtual bool is_enabled() const; // slot +0x170 0x402172

    FORCE_INLINE gameswf::character *get_parent() const { return m_smart_ptr_proxy.get_ptr(); } // from gameswf

    character(gameswf::player *, gameswf::character *, int, int); // 0x3f2f9a
    HEADER_INLINE void set_matrix(const gameswf::matrix &); // 0x47f1e
    HEADER_INLINE void set_cxform(const gameswf::cxform &); // 0x6cd30
    float *get_world_cxform(); // 0x3f2e68
    void do_display_callback(); // 0x3f38fa
    gameswf::matrix *get_world_matrix(); // 0x3f39ac
    HEADER_INLINE void set_name(const gameswf::tu_string &); // 0x3f426e
    HEADER_INLINE bool is_alive() const; // 0x3fd914
    void do_mouse_drag(); // 0x3ff346
    HEADER_INLINE void update_matrices(); // 0x4020b4
    HEADER_INLINE void notify_need_advance(); // 0x417408
    HEADER_INLINE void set_effect(const gameswf::effect &); // 0x435428

    int m_unk_38; // +0x38
    gameswf::weak_ptr<gameswf::character> m_smart_ptr_proxy; // +0x3C
    const gameswf::tu_string *m_tu_string; // +0x44
    const gameswf::cxform *m_unk_48; // +0x48
    gameswf::matrix *m_matrix; // +0x4C
    const gameswf::effect *m_effect; // +0x50
    gameswf::character::custom *m_custom; // +0x54
    gameswf::cxform m_unk_58; // +0x58
    gameswf::matrix m_unk_78; // +0x78
    int m_unk_90; // +0x90
    unsigned short m_unk_94; // +0x94
    unsigned short m_unk_96; // +0x96
    bool m_unk_98; // +0x98
    bool m_unk_99; // +0x99
    bool m_unk_9A; // +0x9A
    unsigned char m_unk_9B; // +0x9B
    bool m_unk_9C; // +0x9C
    bool m_unk_9D; // +0x9D
    char pad_9E[2]; // +0x9E
};
}
SIZE_IS(gameswf::character, 0xA0); // estimated
AT(gameswf::character, m_unk_38, 0x38);
AT(gameswf::character, m_unk_78, 0x78);
AT(gameswf::character, m_unk_9D, 0x9D);
SIZE_IS(gameswf::character::custom, 0x6C);
AT(gameswf::character::custom, m_matrix, 0x20);
AT(gameswf::character::custom, m_tu_string, 0x4C);
AT(gameswf::character::custom, m_scene_node, 0x68);
SIZE_IS(gameswf::character::drag_state, 0x20); // estimated
AT(gameswf::character::drag_state, m_character, 0x0);
AT(gameswf::character::drag_state, m_unk_10, 0x10);
AT(gameswf::character::drag_state, m_unk_1C, 0x1C);
