#include "game/render_handler_glitch.h"
#include "gameswf/player_context.h"
#include "functions.h"
#include "globals.h"
#include "gameswf/matrix.h"
#include "gameswf/cxform.h"
#include "glitch/video/CMaterial.h"

void render_handler_glitch::set_context(gameswf::player_context *value)
{
    m_player_context = value;
    m_bufferedRenderer.m_player_context = value;
}

void render_handler_glitch::read_frame_buffer(int value, int value2, int value3, int value4, unsigned char *values)
{
}

bool render_handler_glitch::create_video_handler()
{
    return 0;
}

void render_handler_glitch::line_style_width(float value)
{
    m_unk_4B4 = value;
}

void render_handler_glitch::set_wire_frame(bool value)
{
    m_bufferedRenderer.m_unk_4 = value;
}

void render_handler_glitch::clear_frame_buffer()
{
}

void render_handler_glitch::set_antialiased(bool value)
{
}

bool render_handler_glitch::get_orientation()
{
    return 0;
}

void render_handler_glitch::open()
{
}

void render_handler_glitch::set_matrix(const gameswf::matrix &value)
{
    m_matrix.m_unk_0 = value.m_unk_0;
    m_matrix.m_unk_4 = value.m_unk_4;
    m_matrix.m_unk_8 = value.m_unk_8;
    m_matrix.m_unk_C = value.m_unk_C;
    m_matrix.m_unk_10 = value.m_unk_10;
    m_matrix.m_unk_14 = value.m_unk_14;
}

void render_handler_glitch::set_cxform(const gameswf::cxform &value)
{
    m_cxform.m_unk_0 = value.m_unk_0;
    m_cxform.m_unk_4 = value.m_unk_4;
    m_cxform.m_unk_8 = value.m_unk_8;
    m_cxform.m_unk_C = value.m_unk_C;
    m_cxform.m_unk_10 = value.m_unk_10;
    m_cxform.m_unk_14 = value.m_unk_14;
    m_cxform.m_unk_18 = value.m_unk_18;
    m_cxform.m_unk_1C = value.m_unk_1C;
}

void render_handler_glitch::end_display_callback()
{
    m_videoDriver->setTransform(static_cast<glitch::video::E_TRANSFORMATION_STATE>(2), *reinterpret_cast<const glitch::core::matrix4 *>(&m_unk_110));
    m_videoDriver->setTransform(static_cast<glitch::video::E_TRANSFORMATION_STATE>(0), m_unk_110.m_unk_44);
    m_videoDriver->setTransform(static_cast<glitch::video::E_TRANSFORMATION_STATE>(1), m_unk_110.m_unk_88);
}

void glitch::video::setColorMask(const boost::intrusive_ptr<glitch::video::CMaterial> &a1, bool a2, bool a3, bool a4, bool a5)
{
    glitch::video::CMaterial *object = a1.get();
    glitch::video::setColorMask(a1, object->getTechnique(), a2, a3, a4, a5);
}
