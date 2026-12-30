#include "game/render_handler_glitch.h"
#include "functions.h"
#include "globals.h"
#include "game/BufferedRenderer.h"
#include "gameswf/render_handler.h"
#include "game/bitmap_info_ogl.h"
#include "gameswf/image_rgba.h"

void render_handler_glitch::begin_display_callback()
{
    m_bufferedRenderer.flush();
}

void render_handler_glitch::flush()
{
    m_bufferedRenderer.flush();
}

void render_handler_glitch::line_style_disable()
{
    m_unk_46C = 0;
}

void render_handler_glitch::set_buffer_capacity(gameswf::render_handler::buffer_mode buffer_mode2, int value)
{
    reinterpret_cast<unsigned int *>(this)[0x7b] = buffer_mode2;
    reinterpret_cast<BufferedRenderer *>(reinterpret_cast<int>(this) + 0x1ec)->ensureBufferCapacity(value);
}

bitmap_info_ogl *render_handler_glitch::create_bitmap_info_rgba(gameswf::image_rgba *a_image_rgba)
{
    bitmap_info_ogl *a_bitmap_info_ogl = new (swf::MEM_HINT_0) bitmap_info_ogl(m_videoDriver, a_image_rgba);
    return a_bitmap_info_ogl;
}

bitmap_info_ogl *render_handler_glitch::create_bitmap_info_empty()
{
    bitmap_info_ogl *a_bitmap_info_ogl = new (swf::MEM_HINT_0) bitmap_info_ogl(m_videoDriver);
    return a_bitmap_info_ogl;
}

void render_handler_glitch::end_display()
{
    m_bufferedRenderer.flush();
    m_videoDriver->setTransform(static_cast<glitch::video::E_TRANSFORMATION_STATE>(2), *reinterpret_cast<const glitch::core::matrix4 *>(&m_unk_34));
    m_videoDriver->setTransform(static_cast<glitch::video::E_TRANSFORMATION_STATE>(0), m_unk_34.m_unk_44);
    m_videoDriver->setTransform(static_cast<glitch::video::E_TRANSFORMATION_STATE>(1), m_unk_34.m_unk_88);
    m_videoDriver->setViewport(m_unk_34.m_unk_CC);
    m_videoDriver->setOption(0x100, m_unk_325);
    m_videoDriver->setRenderState(m_renderState);
}
