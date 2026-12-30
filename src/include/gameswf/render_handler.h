#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/blend_mode.h"

namespace gameswf {
// size about 0x10 (never allocated alone)
struct render_handler {
    enum bitmap_wrap_mode { BITMAP_WRAP_MODE_0 = 0 }; // values seen in the code, names unknown
    enum buffer_mode { BUFFER_MODE_0 = 0, BUFFER_MODE_1 = 1 }; // values seen in the code, names unknown
    enum cursor_type { CURSOR_TYPE_0 = 0 }; // values seen in the code, names unknown
    render_handler() : m_unk_4(true), m_player_context(NULL) {}
    virtual ~render_handler() {} // slot +0x00
    virtual bitmap_info_ogl *create_bitmap_info_empty() = 0; // slot +0x08
    virtual bitmap_info_ogl *create_bitmap_info_alpha(int, int, unsigned char *) = 0; // slot +0x0C
    virtual bitmap_info_ogl *create_bitmap_info_rgb(gameswf::image_rgb *) = 0; // slot +0x10
    virtual bitmap_info_ogl *create_bitmap_info_rgba(gameswf::image_rgba *) = 0; // slot +0x14
    virtual bitmap_info_ogl *create_bitmap_info_texture(glitch::video::ITexture *) = 0; // slot +0x18
    virtual bitmap_info_ogl *create_bitmap_info_native(int, int, const gameswf::membuf *) = 0; // slot +0x1C
    virtual bitmap_info_ogl *create_bitmap_info_target(int, int) = 0; // slot +0x20
    virtual bool create_video_handler() = 0; // slot +0x24
    virtual void begin_display(gameswf::rgba, int, int, int, int, float, float, float, float) = 0; // slot +0x28
    virtual void end_display() = 0; // slot +0x2C
    virtual void set_blend_mode(gameswf::blend_mode::id) = 0; // slot +0x30
    virtual void set_target(gameswf::bitmap_info *) = 0; // slot +0x34
    virtual void clear_frame_buffer() = 0; // slot +0x38
    virtual void read_frame_buffer(int, int, int, int, unsigned char *) = 0; // slot +0x3C
    virtual void set_wire_frame(bool) = 0; // slot +0x40
    virtual void set_buffer_capacity(gameswf::render_handler::buffer_mode, int) = 0; // slot +0x44
    virtual void set_context(gameswf::player_context *) = 0; // slot +0x48
    virtual void set_matrix(const gameswf::matrix &) = 0; // slot +0x4C
    virtual void set_cxform(const gameswf::cxform &) = 0; // slot +0x50
    virtual void draw_mesh_strip(const void *, int) = 0; // slot +0x54
    virtual void draw_triangle_list(const void *, int, const unsigned short *, int) = 0; // slot +0x58
    virtual void draw_line_strip(const void *, int) = 0; // slot +0x5C
    virtual void draw(gameswf::render_cache *, gameswf::character *) = 0; // slot +0x60
    virtual void fill_style_disable(int) = 0; // slot +0x64
    virtual void fill_style_color(int, const gameswf::rgba &) = 0; // slot +0x68
    virtual void fill_style_bitmap(int, gameswf::bitmap_info *, const gameswf::matrix &, gameswf::render_handler::bitmap_wrap_mode) = 0; // slot +0x6C
    virtual void line_style_disable() = 0; // slot +0x70
    virtual void line_style_color(gameswf::rgba) = 0; // slot +0x74
    virtual void line_style_width(float) = 0; // slot +0x78
    virtual void draw_bitmap(const gameswf::matrix &, gameswf::bitmap_info *, const gameswf::rect &, const gameswf::rect &, gameswf::rgba) = 0; // slot +0x7C
    virtual void set_antialiased(bool) = 0; // slot +0x80
    virtual void begin_submit_mask() = 0; // slot +0x84
    virtual void end_submit_mask() = 0; // slot +0x88
    virtual void disable_mask() = 0; // slot +0x8C
    virtual void flush() = 0; // slot +0x90
    HEADER_INLINE virtual void set_cursor(gameswf::render_handler::cursor_type); // slot +0x94 0x439266
    virtual bool is_visible(const gameswf::rect &) = 0; // slot +0x98
    virtual void open() = 0; // slot +0x9C
    virtual void reset() = 0; // slot +0xA0
    HEADER_INLINE virtual void set_orientation(gameswf::orientation_mode); // slot +0xA4 0x43926c

    bool m_unk_4; // +0x4
    gameswf::player_context *m_player_context; // +0x8
    glitch::video::IVideoDriver *m_videoDriver; // +0xC
};
}
SIZE_IS(gameswf::render_handler, 0x10); // estimated
AT(gameswf::render_handler, m_unk_4, 0x4);
AT(gameswf::render_handler, m_videoDriver, 0xC);
