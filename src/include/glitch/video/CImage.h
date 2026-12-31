#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/IReferenceCounted.h"
#include "glitch/core/dimension2d.h"

namespace glitch { namespace video {
// size 0x2C
struct CImage : glitch::IReferenceCounted {
    virtual ~CImage(); // slot +0x00 0x368f40

    CImage(glitch::video::E_PIXEL_FORMAT, const boost::intrusive_ptr<glitch::video::CImage> &); // 0x369124
    CImage(glitch::video::E_PIXEL_FORMAT, const glitch::core::dimension2di &); // 0x369282
    CImage(glitch::video::E_PIXEL_FORMAT, const glitch::core::dimension2di &, void *, unsigned int, unsigned int, bool, bool); // 0x3692ee
    void initData(bool); // 0x368fc2
    glitch::video::SColor getPixel(unsigned int, unsigned int) const; // 0x369412
    void setPixel(unsigned int, unsigned int, const glitch::video::SColor &); // 0x369564
    void copyToScaling(void *, unsigned int, unsigned int, glitch::video::E_PIXEL_FORMAT, unsigned int, int); // 0x369692
    void fill(const glitch::video::SColor &); // 0x369c9a
    void copyTo(const boost::intrusive_ptr<glitch::video::CImage> &, const glitch::core::position2d<int> &, const glitch::core::recti &, const glitch::core::recti *, unsigned int); // 0x369dc8
    void copyToScaling(const boost::intrusive_ptr<glitch::video::CImage> &, int); // 0x36a042
    void copyToScalingBoxFilter(const boost::intrusive_ptr<glitch::video::CImage> &, int); // 0x36a0f4

    unsigned char *m_unk_8; // +0x8, the pixels
    unsigned char **m_unk_C; // +0xC, the smaller levels, with a null pointer at the end
    glitch::core::dimension2di m_unk_10; // +0x10
    unsigned int m_unk_18; // +0x18
    unsigned int m_unk_1C; // +0x1C
    glitch::video::E_PIXEL_FORMAT m_unk_20; // +0x20
    unsigned int m_unk_24; // +0x24
    bool m_unk_28; // +0x28
    bool m_unk_29; // +0x29
};
}}
SIZE_IS(glitch::video::CImage, 0x2C);
AT(glitch::video::CImage, m_unk_8, 0x8);
AT(glitch::video::CImage, m_unk_1C, 0x1C);
AT(glitch::video::CImage, m_unk_29, 0x29);
