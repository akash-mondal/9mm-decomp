#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/array.h"
#include "gameswf/character.h"
#include "gameswf/fill_style.h"
#include "gameswf/font.h"
#include "gameswf/line_style.h"
#include "gameswf/rect.h"
#include "gameswf/render_cache.h"
#include "gameswf/rgba.h"
#include "gameswf/smart_ptr.h"
#include "gameswf/text_glyph_record.h"
#include "gameswf/tu_string.h"

namespace gameswf {
// size 0x1BC
struct edit_text_character : gameswf::character {
    struct text_attributes;
    // size about 0x10 (never allocated alone)
    struct text_attributes {
        FORCE_INLINE text_attributes() : m_font(), m_unk_4(12), m_unk_C(false)
        {
            reinterpret_cast<rgba *>(&m_unk_8)->set(0, 0, 0, 1);
        }

        gameswf::smart_ptr<gameswf::font> m_font; // +0x0
        int m_unk_4; // +0x4
        int m_unk_8; // +0x8
        bool m_unk_C; // +0xC
        char pad_D[3]; // +0xD
    };
    virtual ~edit_text_character(); // slot +0x00 0x4279c8
    HEADER_INLINE virtual bool is(int) const; // slot +0x08 0x42aadc
    virtual const char *to_string(); // slot +0x0C 0x42997a
    virtual bool set_member(const gameswf::tu_stringi &, const gameswf::as_value &); // slot +0x1C 0x429738
    virtual bool get_member(const gameswf::tu_stringi &, gameswf::as_value *); // slot +0x20 0x428f70
    virtual bool on_event(const gameswf::event_id &); // slot +0x2C 0x42917c
    virtual void advance(float); // slot +0x5C 0x424172
    virtual void recycle(gameswf::character *, int); // slot +0x64 0x4281b4
    virtual gameswf::character *get_topmost_mouse_entity(float, float); // slot +0x68 0x42458c
    virtual bool hit_test(float, float); // slot +0x6C 0x424148
    HEADER_INLINE virtual void update_world_matrix(); // slot +0x118 0x42b424
    HEADER_INLINE virtual void update_world_cxform(); // slot +0x11C 0x42b404
    virtual void display(); // slot +0x120 0x426f94
    HEADER_INLINE virtual gameswf::character_def *get_character_def(); // slot +0x130 0x42aafe
    virtual bool can_handle_mouse_event(); // slot +0x15C 0x424574

    edit_text_character(gameswf::player *, gameswf::character *, gameswf::edit_text_character_def *, int); // 0x4281f2
    void Resize(const float &); // 0x424118
    void show_cursor(); // 0x42460e
    void append_image(const gameswf::tu_string &, int, int); // 0x424d64
    gameswf::root *get_root(); // 0x425074
    void preload_glyphs(const gameswf::filter *); // 0x42622e
    void preload_glyphs(); // 0x426360
    void append_text(const gameswf::tu_string &, gameswf::edit_text_character::text_attributes &, bool); // 0x4263a8
    void format_text(bool); // 0x427a6c
    void set_text(const gameswf::tu_string &, bool); // 0x427cea
    int set_text_value(const gameswf::tu_string &, bool); // 0x427daa
    void init(const gameswf::character *, bool); // 0x427f48
    void reset_format(gameswf::as_textformat *); // 0x4284c6

    static unsigned char m_SharedCachePool[64]; // 0x5990a0

    gameswf::edit_text_character_def *m_character_def; // +0xA0
    gameswf::array<gameswf::text_glyph_record> m_unk_A4; // +0xA4
    gameswf::array<gameswf::fill_style> m_unk_B4; // +0xB4
    gameswf::array<gameswf::line_style> m_unk_C4; // +0xC4
    gameswf::render_cache m_render_cache; // +0xD4
    gameswf::rect m_rect; // +0x148
    gameswf::tu_string m_tu_string; // +0x158
    bool m_unk_16C; // +0x16C
    bool m_unk_16D; // +0x16D
    int m_unk_170; // +0x170
    float m_unk_174; // +0x174
    float m_unk_178; // +0x178
    float m_unk_17C; // +0x17C
    float m_unk_180; // +0x180
    int m_unk_184; // +0x184
    int m_unk_188; // +0x188
    int m_unk_18C; // +0x18C
    unsigned char m_unk_190; // +0x190
    unsigned char m_unk_191; // +0x191
    unsigned char m_unk_192; // +0x192
    unsigned char m_unk_193; // +0x193
    float m_unk_194; // +0x194
    gameswf::smart_ptr<gameswf::font> m_unk_198; // +0x198
    int m_unk_19C; // +0x19C
    float m_unk_1A0; // +0x1A0
    float m_unk_1A4; // +0x1A4
    float m_unk_1A8; // +0x1A8
    float m_unk_1AC; // +0x1AC
    float m_unk_1B0; // +0x1B0
    unsigned char m_unk_1B4; // +0x1B4
    unsigned char m_unk_1B5; // +0x1B5
    unsigned char m_unk_1B6; // +0x1B6
    unsigned char m_unk_1B7; // +0x1B7
    bool m_unk_1B8; // +0x1B8
};
}
SIZE_IS(gameswf::edit_text_character, 0x1BC);
AT(gameswf::edit_text_character, m_character_def, 0xA0);
AT(gameswf::edit_text_character, m_unk_190, 0x190);
AT(gameswf::edit_text_character, m_unk_1B8, 0x1B8);
SIZE_IS(gameswf::edit_text_character::text_attributes, 0x10); // estimated
AT(gameswf::edit_text_character::text_attributes, m_font, 0x0);
AT(gameswf::edit_text_character::text_attributes, m_unk_C, 0xC);
