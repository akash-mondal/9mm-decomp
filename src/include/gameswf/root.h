#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/array.h"
#include "gameswf/character.h"
#include "gameswf/listener.h"
#include "gameswf/mouse_button_state.h"
#include "gameswf/movie_def_impl.h"
#include "gameswf/ref_counted.h"
#include "gameswf/rgba.h"
#include "gameswf/smart_ptr.h"
#include "gameswf/smart_ptr_proxy.h"
#include "gameswf/weak_ptr.h"

namespace gameswf {
// size 0xD0
struct root : gameswf::ref_counted {
    virtual ~root(); // slot +0x00 0x416030
    virtual void get_mouse_state(int *, int *, int *); // slot +0x08 0x415c28
    virtual float get_pixel_scale() const; // slot +0x0C 0x415c64
    virtual bool has_looped() const; // slot +0x10 0x415e42
    virtual bool goto_labeled_frame(const gameswf::tu_stringi &); // slot +0x14 0x415f7c
    virtual void set_play_state(gameswf::character::play_state); // slot +0x18 0x415e2a
    virtual gameswf::character::play_state get_play_state() const; // slot +0x1C 0x415e12
    virtual void set_variable(const char *, const char *); // slot +0x20 0x415dfa
    virtual void set_variable(const char *, const wchar_t *); // slot +0x24 0x415de2
    virtual void get_variable(const char *) const; // slot +0x28 0x415dca
    virtual void call_method(const char *, const char *, ...); // slot +0x2C 0x415d94
    virtual void call_method_args(const char *, const char *, char *); // slot +0x30 0x415d7c
    virtual gameswf::as_value call_method(const char *, gameswf::as_value *, int); // slot +0x34 0x415d3c
    virtual void set_visible(bool); // slot +0x38 0x415d28
    virtual bool get_visible() const; // slot +0x3C 0x415f08
    virtual void *get_userdata(); // slot +0x40 0x415cdc
    virtual void set_userdata(void *); // slot +0x44 0x415ce8
    virtual void attach_display_callback(const char *, void (*)(void *), void *); // slot +0x48 0x415d10
    virtual int get_movie_version(); // slot +0x4C 0x415cf6
    virtual int get_movie_width(); // slot +0x50 0x415eea
    virtual int get_movie_height(); // slot +0x54 0x415ecc
    virtual void get_movie_fps(); // slot +0x58 0x415eb8

    root(gameswf::player *, gameswf::movie_def_impl *); // 0x416fb2
    void screen_to_logical(gameswf::point &); // 0x415a06
    void logical_to_screen(gameswf::point &); // 0x415b08
    void notify_mouse_state(int, int, int); // 0x415c0e
    gameswf::character *get_root_movie(); // 0x415c48
    void stop_drag(); // 0x415c54
    void set_background_color(const gameswf::rgba &); // 0x415c70
    float get_background_alpha() const; // 0x415c80
    void end_display(); // 0x415ca4
    gameswf::movie_definition *get_movie_definition(); // 0x415e5e
    void set_frame_rate(float); // 0x415e76
    void set_root_movie(gameswf::character *); // 0x415f1a
    void start_drag(gameswf::character *, bool, bool, gameswf::rect &); // 0x415f2c
    void flush_buffered_text(); // 0x415fce
    void set_active_entity(gameswf::character *); // 0x416106
    int set_flash_vars(const gameswf::tu_string &); // 0x4162bc
    void begin_display(); // 0x416456
    void advance(float, bool); // 0x4165c8
    void display(); // 0x41689c
    void set_display_bounds(int, int, int, int, gameswf::scale_mode); // 0x416908
    void set_display_viewport(int, int, int, int); // 0x416f4e

    gameswf::smart_ptr<gameswf::movie_def_impl> m_unk_C; // +0xC
    gameswf::smart_ptr<gameswf::character> m_root_movie; // +0x10
    int m_unk_14; // +0x14
    int m_unk_18; // +0x18
    int m_unk_1C; // +0x1C
    int m_unk_20; // +0x20
    int m_unk_24; // +0x24
    int m_unk_28; // +0x28
    int m_unk_2C; // +0x2C
    int m_unk_30; // +0x30
    float m_pixel_scale; // +0x34
    gameswf::rgba m_background_color; // +0x38
    int m_unk_3C; // +0x3C
    int m_unk_40; // +0x40
    int m_unk_44; // +0x44
    float m_unk_48; // +0x48
    float m_unk_4C; // +0x4C
    int m_unk_50; // +0x50
    void *m_userdata; // +0x54
    gameswf::character::drag_state m_drag_state; // +0x58
    gameswf::mouse_button_state m_mouse_button_state; // +0x78
    bool m_unk_80; // +0x80
    bool m_unk_81; // +0x81
    bool m_unk_82; // +0x82
    char pad_83[1]; // +0x83
    bool m_unk_84; // +0x84
    bool m_unk_85; // +0x85
    bool m_unk_86; // +0x86
    bool m_unk_87; // +0x87
    gameswf::smart_ptr<gameswf::character> m_unk_88; // +0x88
    float m_unk_8C; // +0x8C
    float m_unk_90; // +0x90
    float m_unk_94; // +0x94
    gameswf::array<gameswf::smart_ptr<gameswf::character> > m_unk_98; // +0x98
    gameswf::listener m_unk_A8; // +0xA8
    int m_unk_B0; // +0xB0
    bool m_unk_B4; // +0xB4
    gameswf::listener m_unk_B8; // +0xB8
    int m_unk_C0; // +0xC0
    bool m_unk_C4; // +0xC4
    gameswf::weak_ptr<gameswf::player> m_smart_ptr_proxy; // +0xC8 the player
};
}
SIZE_IS(gameswf::root, 0xD0);
AT(gameswf::root, m_unk_C, 0xC);
AT(gameswf::root, m_mouse_button_state, 0x78);
AT(gameswf::root, m_smart_ptr_proxy, 0xC8);
