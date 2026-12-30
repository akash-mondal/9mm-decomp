#include "game/bitmap_info_ogl.h"
#include "functions.h"
#include "globals.h"
#include "glitch/video/CImage.h"
#include "glitch/video/ITexture.h"

void bitmap_info_ogl::unlayout()
{
    release();
}

int bitmap_info_ogl::get_internal_height() const
{
    glitch::video::ITexture *texture = m_unk_10.get();
    if (texture) {
        return texture->m_unk_C.Height;
    }
    glitch::video::CImage *image = m_unk_18.get();
    if (image) {
        return image->m_unk_10.Height;
    }
    return m_width.Height;
}
