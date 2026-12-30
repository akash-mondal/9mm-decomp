#include "game/render_handler_glitch.h"

render_handler_glitch::fill_style::fill_style()
    : m_unk_0(0),
      m_unk_4(0xff),
      m_unk_5(0xff),
      m_unk_6(0xff),
      m_unk_7(0xff)
{
    m_matrix.m_unk_0 = 1.0f;
    m_matrix.m_unk_4 = 0.0f;
    m_matrix.m_unk_8 = 0.0f;
    m_matrix.m_unk_C = 0.0f;
    m_matrix.m_unk_10 = 1.0f;
    m_matrix.m_unk_14 = 0.0f;
    m_unk_44 = false;
}

void render_handler_glitch::fill_style::set_bitmap(
    gameswf::bitmap_info *bitmap_info,
    const gameswf::matrix &matrix,
    gameswf::render_handler::bitmap_wrap_mode wrap_mode,
    const gameswf::cxform &cxform)
{
    m_unk_0 = wrap_mode == gameswf::render_handler::BITMAP_WRAP_MODE_0 ? 2 : 3;
    m_bitmap_info = bitmap_info;
    m_matrix = matrix;
    m_cxform = cxform;
    m_cxform.clamp();

    m_unk_4 = static_cast<unsigned char>(m_cxform.m_unk_0 * 255.0f);
    m_unk_5 = static_cast<unsigned char>(m_cxform.m_unk_18 * 255.0f);
    m_unk_6 = static_cast<unsigned char>(m_cxform.m_unk_8 * 255.0f);
    m_unk_7 = static_cast<unsigned char>(m_cxform.m_unk_10 * 255.0f);
    m_unk_44 = m_cxform.m_unk_4 > 1.0f ||
               m_cxform.m_unk_C > 1.0f ||
               m_cxform.m_unk_14 > 1.0f ||
               m_cxform.m_unk_1C > 1.0f;
}
