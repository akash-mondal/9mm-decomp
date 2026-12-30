#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/bitmap_info.h"
#include "glitch/core/dimension2d.h"

// size 0x34
struct bitmap_info_ogl : gameswf::bitmap_info {
    HEADER_INLINE virtual ~bitmap_info_ogl(); // slot +0x00 0x43b826
    virtual void layout(); // slot +0x08 0x438d88
    HEADER_INLINE virtual void unlayout(); // slot +0x0C 0x43b8ca
    HEADER_INLINE virtual void activate(); // slot +0x10 0x43931a
    HEADER_INLINE virtual void set_writable(); // slot +0x14 0x439320
    HEADER_INLINE virtual int lock(); // slot +0x18 0x43a6ac
    HEADER_INLINE virtual void unlock(); // slot +0x1C 0x4394f8
    HEADER_INLINE virtual void set_texture(glitch::video::ITexture *, int, int); // slot +0x20 0x43b882
    HEADER_INLINE virtual int get_width() const; // slot +0x24 0x43932c
    HEADER_INLINE virtual int get_height() const; // slot +0x28 0x439338
    HEADER_INLINE virtual void set_min_filter(gameswf::bitmap_info::filter_mode); // slot +0x2C 0x43a6e8
    HEADER_INLINE virtual void set_mag_filter(gameswf::bitmap_info::filter_mode); // slot +0x30 0x43a7da
    HEADER_INLINE virtual bool is_layout() const; // slot +0x34 0x43a758
    HEADER_INLINE virtual int get_internal_width() const; // slot +0x38 0x43a734
    HEADER_INLINE virtual int get_internal_height() const; // slot +0x3C 0x43a7a4
    HEADER_INLINE virtual gameswf::tu_string get_name() const; // slot +0x40 0x43a81e

    bitmap_info_ogl(glitch::video::IVideoDriver *, glitch::video::ITexture *); // 0x438958
    bitmap_info_ogl(glitch::video::IVideoDriver *); // 0x4389c2
    bitmap_info_ogl(glitch::video::IVideoDriver *, int, int, const gameswf::membuf *); // 0x438a26
    bitmap_info_ogl(glitch::video::IVideoDriver *, gameswf::image_rgba *); // 0x438a88
    bitmap_info_ogl(glitch::video::IVideoDriver *, int, int, unsigned char *); // 0x438b9e
    bitmap_info_ogl(glitch::video::IVideoDriver *, gameswf::image_rgb *); // 0x438c7e
    bitmap_info_ogl(glitch::video::IVideoDriver *, int, int); // 0x439112
    HEADER_INLINE void release(); // 0x43b74a

    bool m_unk_C; // +0xC
    bool m_unk_D; // +0xD
    boost::intrusive_ptr<glitch::video::ITexture> m_unk_10; // +0x10
    boost::intrusive_ptr<glitch::video::IRenderTarget> m_referenceCounted; // +0x14
    boost::intrusive_ptr<glitch::video::CImage> m_unk_18; // +0x18
    const gameswf::membuf *m_membuf; // +0x1C
    glitch::core::dimension2di m_width; // +0x20
    glitch::video::IVideoDriver *m_videoDriver; // +0x28
    gameswf::bitmap_info::filter_mode m_unk_2C; // +0x2C
    gameswf::bitmap_info::filter_mode m_mag_filter; // +0x30
};
SIZE_IS(bitmap_info_ogl, 0x34);
AT(bitmap_info_ogl, m_unk_C, 0xC);
AT(bitmap_info_ogl, m_membuf, 0x1C);
AT(bitmap_info_ogl, m_mag_filter, 0x30);
