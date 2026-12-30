#include "game/render_handler_glitch.h"
#include "game/bitmap_info_ogl.h"
#include "glitch/video/ITexture.h"
#include "gameswf/image_rgb.h"
#include "functions.h"
#include "globals.h"
#include "gameswf/membuf.h"

void render_handler_glitch::draw_mesh_strip(const void *data, int value)
{
    draw_mesh_primitive(4, data, value, 0, 0);
}

void render_handler_glitch::draw_triangle_list(const void *data, int value, const unsigned short *values, int value2)
{
    draw_mesh_primitive(6, data, value, values, value2);
}

bitmap_info_ogl *render_handler_glitch::create_bitmap_info_texture(glitch::video::ITexture *texture)
{
    bitmap_info_ogl *a_bitmap_info_ogl = new (swf::MEM_HINT_0) bitmap_info_ogl(m_videoDriver, texture);
    return a_bitmap_info_ogl;
}

bitmap_info_ogl *render_handler_glitch::create_bitmap_info_rgb(gameswf::image_rgb *a_image_rgb)
{
    bitmap_info_ogl *a_bitmap_info_ogl = new (swf::MEM_HINT_0) bitmap_info_ogl(m_videoDriver, a_image_rgb);
    return a_bitmap_info_ogl;
}

bitmap_info_ogl *render_handler_glitch::create_bitmap_info_target(int value, int value2)
{
    bitmap_info_ogl *a_bitmap_info_ogl = new (swf::MEM_HINT_0) bitmap_info_ogl(m_videoDriver, value, value2);
    return a_bitmap_info_ogl;
}

bitmap_info_ogl *render_handler_glitch::create_bitmap_info_native(int value, int value2, const gameswf::membuf *a_membuf)
{
    bitmap_info_ogl *a_bitmap_info_ogl = new (swf::MEM_HINT_0) bitmap_info_ogl(m_videoDriver, value, value2, a_membuf);
    return a_bitmap_info_ogl;
}

bitmap_info_ogl *render_handler_glitch::create_bitmap_info_alpha(int value, int value2, unsigned char *values)
{
    bitmap_info_ogl *a_bitmap_info_ogl = new (swf::MEM_HINT_0) bitmap_info_ogl(m_videoDriver, value, value2, values);
    return a_bitmap_info_ogl;
}
