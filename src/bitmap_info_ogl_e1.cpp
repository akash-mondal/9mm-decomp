#include "game/bitmap_info_ogl.h"
#include "functions.h"
#include "gameswf/image_rgb.h"
#include "gameswf/image_rgba.h"
#include "gameswf/membuf.h"
#include "glitch/video/CImage.h"
#include "glitch/video/CTextureManager.h"
#include "glitch/video/IRenderTarget.h"
#include "glitch/video/ITexture.h"
#include "glitch/video/IVideoDriver.h"

extern int g_004970c0[];

bitmap_info_ogl::bitmap_info_ogl(glitch::video::IVideoDriver *videoDriver,
                                 glitch::video::ITexture *texture)
{
    m_unk_C = false;
    m_unk_D = false;
    m_unk_10 = texture;
    m_referenceCounted = 0;
    m_unk_18 = 0;
    m_membuf = 0;
    m_width.Width = texture->m_unk_C.Width;
    m_width.Height = texture->m_unk_C.Height;
    m_videoDriver = videoDriver;
    m_unk_2C = static_cast<gameswf::bitmap_info::filter_mode>(1);
    m_mag_filter = static_cast<gameswf::bitmap_info::filter_mode>(1);
}

bitmap_info_ogl::bitmap_info_ogl(glitch::video::IVideoDriver *videoDriver)
{
    m_unk_C = false;
    m_unk_D = false;
    m_unk_10 = 0;
    m_referenceCounted = 0;
    m_unk_18 = 0;
    m_membuf = 0;
    m_width.Width = 0;
    m_width.Height = 0;
    m_videoDriver = videoDriver;
    m_unk_2C = static_cast<gameswf::bitmap_info::filter_mode>(1);
    m_mag_filter = static_cast<gameswf::bitmap_info::filter_mode>(1);
}

bitmap_info_ogl::bitmap_info_ogl(glitch::video::IVideoDriver *videoDriver,
                                 int width,
                                 int height,
                                 const gameswf::membuf *membuf)
{
    m_unk_C = false;
    m_unk_D = false;
    m_unk_10 = 0;
    m_referenceCounted = 0;
    m_unk_18 = 0;
    m_membuf = membuf;
    m_width.Width = width;
    m_width.Height = height;
    m_videoDriver = videoDriver;
    m_unk_2C = static_cast<gameswf::bitmap_info::filter_mode>(1);
    m_mag_filter = static_cast<gameswf::bitmap_info::filter_mode>(1);
}

bitmap_info_ogl::bitmap_info_ogl(glitch::video::IVideoDriver *videoDriver,
                                 gameswf::image_rgba *image)
{
    m_unk_C = false;
    m_unk_D = false;
    m_unk_10 = 0;
    m_referenceCounted = 0;
    m_unk_18 = 0;
    m_membuf = 0;
    m_width.Width = image->m_unk_C;
    m_width.Height = image->m_unk_10;
    m_videoDriver = videoDriver;
    m_unk_2C = static_cast<gameswf::bitmap_info::filter_mode>(1);
    m_mag_filter = static_cast<gameswf::bitmap_info::filter_mode>(1);

    glitch::core::dimension2di size;
    size.Width = image->m_unk_C;
    size.Height = image->m_unk_10;
    m_unk_18 = m_videoDriver->m_textureManager->createImage(
        glitch::video::EPF_A8_R8_G8_B8, size);

    unsigned char *destination =
        reinterpret_cast<unsigned char *>(m_unk_18->m_unk_8);
    const unsigned char *source = image->m_unk_8;
    const int pixelCount = image->m_unk_10 * image->m_unk_C;
    for (int i = 0; i < pixelCount; ++i) {
        const unsigned char red = source[i * 4];
        const unsigned char green = source[i * 4 + 1];
        const unsigned char blue = source[i * 4 + 2];
        destination[i * 4] = source[i * 4 + 3];
        destination[i * 4 + 1] = red;
        destination[i * 4 + 2] = green;
        destination[i * 4 + 3] = blue;
    }
}

bitmap_info_ogl::bitmap_info_ogl(glitch::video::IVideoDriver *videoDriver,
                                 int width,
                                 int height,
                                 unsigned char *data)
{
    m_unk_C = false;
    m_unk_D = false;
    m_unk_10 = 0;
    m_referenceCounted = 0;
    m_unk_18 = 0;
    m_membuf = 0;
    m_width.Width = width;
    m_width.Height = height;
    m_videoDriver = videoDriver;
    m_unk_2C = static_cast<gameswf::bitmap_info::filter_mode>(1);
    m_mag_filter = static_cast<gameswf::bitmap_info::filter_mode>(1);

    glitch::core::dimension2di size;
    size.Width = width;
    size.Height = height;
    m_unk_18 = m_videoDriver->m_textureManager->createImage(
        glitch::video::EPF_A8, size);

    if (data) {
        memcpy(m_unk_18->m_unk_8, data, height * width);
    }
}

bitmap_info_ogl::bitmap_info_ogl(glitch::video::IVideoDriver *videoDriver,
                                 gameswf::image_rgb *image)
{
    m_unk_C = false;
    m_unk_D = false;
    m_unk_10 = 0;
    m_referenceCounted = 0;
    m_unk_18 = 0;
    m_membuf = 0;
    m_width.Width = image->m_unk_C;
    m_width.Height = image->m_unk_10;
    m_videoDriver = videoDriver;
    m_unk_2C = static_cast<gameswf::bitmap_info::filter_mode>(1);
    m_mag_filter = static_cast<gameswf::bitmap_info::filter_mode>(1);

    glitch::core::dimension2di size;
    size.Width = image->m_unk_C;
    size.Height = image->m_unk_10;
    m_unk_18 = m_videoDriver->m_textureManager->createImage(
        glitch::video::EPF_A8_R8_G8_B8, size);

    unsigned char *destination =
        reinterpret_cast<unsigned char *>(m_unk_18->m_unk_8);
    for (int y = 0; y < image->m_unk_10; ++y) {
        const unsigned char *source = reinterpret_cast<const unsigned char *>(
            gameswf::scanline(image, y));
        for (int x = 0; x < image->m_unk_C; ++x) {
            destination[0] = 0xff;
            destination[1] = source[0];
            destination[2] = source[1];
            destination[3] = source[2];
            destination += 4;
            source += 3;
        }
    }
}

bitmap_info_ogl::bitmap_info_ogl(glitch::video::IVideoDriver *videoDriver,
                                 int width,
                                 int height)
{
    m_unk_C = false;
    m_unk_D = true;
    m_unk_10 = 0;
    m_referenceCounted = 0;
    m_unk_18 = 0;
    m_membuf = 0;
    m_width.Width = width;
    m_width.Height = height;
    m_videoDriver = videoDriver;
    m_unk_2C = static_cast<gameswf::bitmap_info::filter_mode>(1);
    m_mag_filter = static_cast<gameswf::bitmap_info::filter_mode>(1);

    glitch::core::dimension2di size;
    size.Width = width;
    size.Height = height;
    m_unk_10 = m_videoDriver->m_textureManager->addTexture(
        size, "gameswf_target", glitch::video::EPF_R8_G8_B8_A8, true);

    boost::intrusive_ptr<glitch::video::IRenderTarget> renderTarget =
        m_videoDriver->createRenderTarget(m_unk_10, 0);
    m_referenceCounted = renderTarget.get();
    if (m_referenceCounted) {
        glitch::intrusive_ptr_add_ref(m_referenceCounted);
    }
}

void bitmap_info_ogl::activate()
{
}

void bitmap_info_ogl::set_writable()
{
    m_unk_C = true;
}

int bitmap_info_ogl::get_width() const
{
    return m_width.Width;
}

int bitmap_info_ogl::get_height() const
{
    return m_width.Height;
}

void bitmap_info_ogl::unlock()
{
    m_unk_10.get()->unmap();
}

bool bitmap_info_ogl::lock()
{
    layout();
    return m_unk_10.get()->map(glitch::video::EBMA_5,
                               glitch::video::ETCMF_0,
                               0) != 0;
}

void bitmap_info_ogl::set_min_filter(gameswf::bitmap_info::filter_mode mode)
{
    m_unk_2C = mode;
    if (!m_unk_10) {
        return;
    }

    const int mappedFilter = g_004970c0[static_cast<int>(mode)];
    if (static_cast<unsigned int>(mappedFilter) ==
        ((m_unk_10->m_unk_24 >> 12) & 7u)) {
        return;
    }
    if (m_unk_10->m_unk_2A <= 1 && mappedFilter > 1) {
        return;
    }

    m_unk_10->m_unk_24 =
        (m_unk_10->m_unk_24 & ~(7u << 12)) |
        ((static_cast<unsigned int>(mappedFilter) & 7u) << 12);
    m_unk_10->m_unk_2C |= 4;
}
