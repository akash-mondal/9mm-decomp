#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/BufferedRenderer.h"
#include "game/bitmap_info_ogl.h"
#include "gameswf/array.h"
#include "gameswf/blend_mode.h"
#include "gameswf/cxform.h"
#include "gameswf/matrix.h"
#include "gameswf/rgba.h"
#include "gameswf/render_handler.h"
#include "gameswf/triangle_intersector.h"
#include "glitch/core/CMatrix4.h"
#include "glitch/core/rect.h"
#include "glitch/core/vector2d.h"
#include "glitch/video/detail/driver/SRenderState.h"

// size 0x4B8
struct render_handler_glitch : gameswf::render_handler {
    struct TransformState;
    struct fill_style;
    // size about 0xDC (never allocated alone)
    struct TransformState : glitch::core::matrix4 {
        HEADER_INLINE TransformState(); // 0x43a534

        glitch::core::matrix4 m_unk_44; // +0x44
        glitch::core::matrix4 m_unk_88; // +0x88
        glitch::core::recti m_unk_CC; // +0xCC
    };
    // size about 0x4C (never allocated alone)
    struct fill_style {
        HEADER_INLINE fill_style(); // 0x43d1be
        HEADER_INLINE void set_bitmap(gameswf::bitmap_info *, const gameswf::matrix &, gameswf::render_handler::bitmap_wrap_mode, const gameswf::cxform &); // 0x43a3e0
        HEADER_INLINE void apply(glitch::video::IVideoDriver *, BufferedRenderer &, const gameswf::matrix &, float, const gameswf::point *, Vertex *, int) const; // 0x43c30c
        FORCE_INLINE void set_color(gameswf::rgba color)
        {
            m_unk_0 = 1;
            m_unk_4 = color;
        }

        int m_unk_0; // +0x0
        gameswf::rgba m_unk_4; // +0x4
        gameswf::bitmap_info *m_bitmap_info; // +0x8
        gameswf::matrix m_matrix; // +0xC
        gameswf::cxform m_cxform; // +0x24
        bool m_unk_44; // +0x44
        char pad_45[3]; // +0x45
        float m_unk_48; // +0x48 line width
    };
    HEADER_INLINE virtual ~render_handler_glitch(); // slot +0x00 0x43cc9c
    HEADER_INLINE virtual bitmap_info_ogl *create_bitmap_info_empty(); // slot +0x08 0x43b468
    HEADER_INLINE virtual bitmap_info_ogl *create_bitmap_info_alpha(int, int, unsigned char *); // slot +0x0C 0x43b4de
    HEADER_INLINE virtual bitmap_info_ogl *create_bitmap_info_rgb(gameswf::image_rgb *); // slot +0x10 0x43b52a
    HEADER_INLINE virtual bitmap_info_ogl *create_bitmap_info_rgba(gameswf::image_rgba *); // slot +0x14 0x43b4a0
    HEADER_INLINE virtual bitmap_info_ogl *create_bitmap_info_texture(glitch::video::ITexture *); // slot +0x18 0x43b568
    HEADER_INLINE virtual bitmap_info_ogl *create_bitmap_info_native(int, int, const gameswf::membuf *); // slot +0x1C 0x43b5a6
    HEADER_INLINE virtual bitmap_info_ogl *create_bitmap_info_target(int, int); // slot +0x20 0x43c800
    HEADER_INLINE virtual bool create_video_handler(); // slot +0x24 0x439358
    HEADER_INLINE virtual void begin_display(gameswf::rgba, int, int, int, int, float, float, float, float); // slot +0x28 0x43aa22
    HEADER_INLINE virtual void end_display(); // slot +0x2C 0x43af54
    HEADER_INLINE virtual void set_blend_mode(gameswf::blend_mode::id); // slot +0x30 0x43b392
    HEADER_INLINE virtual void set_target(gameswf::bitmap_info *); // slot +0x34 0x43b41c
    HEADER_INLINE virtual void clear_frame_buffer(); // slot +0x38 0x439360
    HEADER_INLINE virtual void read_frame_buffer(int, int, int, int, unsigned char *); // slot +0x3C 0x439366
    HEADER_INLINE virtual void set_wire_frame(bool); // slot +0x40 0x43936c
    HEADER_INLINE virtual void set_buffer_capacity(gameswf::render_handler::buffer_mode, int); // slot +0x44 0x439dde
    HEADER_INLINE virtual void set_context(gameswf::player_context *); // slot +0x48 0x43937e
    HEADER_INLINE virtual void set_matrix(const gameswf::matrix &); // slot +0x4C 0x4393fa
    HEADER_INLINE virtual void set_cxform(const gameswf::cxform &); // slot +0x50 0x43943a
    HEADER_INLINE virtual void draw_mesh_strip(const void *, int); // slot +0x54 0x43c6f6
    HEADER_INLINE virtual void draw_triangle_list(const void *, int, const unsigned short *, int); // slot +0x58 0x43c6be
    HEADER_INLINE virtual void draw_line_strip(const void *, int); // slot +0x5C 0x43c846
    HEADER_INLINE virtual void draw(gameswf::render_cache *, gameswf::character *); // slot +0x60 0x43bf84
    HEADER_INLINE virtual void fill_style_disable(int); // slot +0x64 0x43948c
    HEADER_INLINE virtual void fill_style_color(int, const gameswf::rgba &); // slot +0x68 0x43d120
    HEADER_INLINE virtual void fill_style_bitmap(int, gameswf::bitmap_info *, const gameswf::matrix &, gameswf::render_handler::bitmap_wrap_mode); // slot +0x6C 0x43a4e4
    HEADER_INLINE virtual void line_style_disable(); // slot +0x70 0x43a7c8
    HEADER_INLINE virtual void line_style_color(gameswf::rgba); // slot +0x74 0x43a76e
    HEADER_INLINE virtual void line_style_width(float); // slot +0x78 0x4394a2
    HEADER_INLINE virtual void draw_bitmap(const gameswf::matrix &, gameswf::bitmap_info *, const gameswf::rect &, const gameswf::rect &, gameswf::rgba); // slot +0x7C 0x43bbd6
    HEADER_INLINE virtual void set_antialiased(bool); // slot +0x80 0x439352
    HEADER_INLINE virtual void begin_submit_mask(); // slot +0x84 0x43b2da
    HEADER_INLINE virtual void end_submit_mask(); // slot +0x88 0x43bb74
    HEADER_INLINE virtual void disable_mask(); // slot +0x8C 0x43ba20
    HEADER_INLINE virtual void flush(); // slot +0x90 0x43af34
    HEADER_INLINE virtual bool is_visible(const gameswf::rect &); // slot +0x98 0x4394b4
    HEADER_INLINE virtual void open(); // slot +0x9C 0x439344
    HEADER_INLINE virtual void reset(); // slot +0xA0 0x43c79c
    HEADER_INLINE virtual bool get_orientation(); // slot +0xA8 0x43934a
    HEADER_INLINE virtual void begin_display_callback(); // slot +0xAC 0x43af44
    HEADER_INLINE virtual void end_display_callback(); // slot +0xB0 0x439392

    HEADER_INLINE render_handler_glitch(glitch::video::IVideoDriver *); // 0x43d21a
    HEADER_INLINE bool process_mask_intersection(Vertex *, int, const unsigned short *, int, glitch::video::E_PRIMITIVE_TYPE); // 0x43a064
    HEADER_INLINE glitch::core::matrix4 get_matrix(const gameswf::matrix &); // 0x43a5a6
    HEADER_INLINE void ensureBufferCapacity(int); // 0x43a62a
    HEADER_INLINE void setOrtho(float, float, float, float, float, float, glitch::core::matrix4 &); // 0x43a856
    HEADER_INLINE void render_mask_intersection(); // 0x43b928
    HEADER_INLINE void draw_mesh_primitive(int, const void *, int, const unsigned short *, int); // 0x43c578

    gameswf::player_context *m_player_context; // +0x8
    glitch::video::IVideoDriver *m_videoDriver; // +0xC
    glitch::video::detail::driver::SRenderState m_renderState; // +0x10
    render_handler_glitch::TransformState m_unk_34; // +0x34
    render_handler_glitch::TransformState m_unk_110; // +0x110
    BufferedRenderer m_bufferedRenderer; // +0x1EC
    bool m_unk_324; // +0x324
    bool m_unk_325; // +0x325
    float m_unk_328; // +0x328
    float m_unk_32C; // +0x32C
    gameswf::matrix m_matrix; // +0x330
    gameswf::cxform m_cxform; // +0x348
    int m_unk_368; // +0x368
    float m_unk_36C; // +0x36C
    gameswf::array<gameswf::array<glitch::core::vector2df> > m_unk_370; // +0x370
    gameswf::array<glitch::core::vector2df> m_unk_380; // +0x380
    gameswf::triangle_intersector m_triangle_intersector; // +0x390
    int m_unk_394; // +0x394
    Vertex *m_unk_398; // +0x398
    boost::intrusive_ptr<glitch::video::CVertexStreams> m_unk_39C; // +0x39C
    bitmap_info_ogl m_bitmap_info_ogl; // +0x3A0
    render_handler_glitch::fill_style m_fill_style[3]; // +0x3D4 left, right, line
};
SIZE_IS(render_handler_glitch, 0x4B8);
AT(render_handler_glitch, m_renderState, 0x10);
AT(render_handler_glitch, m_unk_36C, 0x36C);
AT(render_handler_glitch, m_fill_style, 0x3D4);
SIZE_IS(render_handler_glitch::TransformState, 0xDC); // estimated
AT(render_handler_glitch::TransformState, m_unk_44, 0x44);
AT(render_handler_glitch::TransformState, m_unk_CC, 0xCC);
SIZE_IS(render_handler_glitch::fill_style, 0x4C); // estimated
AT(render_handler_glitch::fill_style, m_unk_0, 0x0);
AT(render_handler_glitch::fill_style, m_unk_4, 0x4);
AT(render_handler_glitch::fill_style, m_unk_44, 0x44);
