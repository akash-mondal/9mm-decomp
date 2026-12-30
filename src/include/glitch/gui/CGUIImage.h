#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/video/SColor.h"
#include "glitch/gui/IGUIImage.h"

namespace glitch { namespace gui {
// size 0xD4
struct CGUIImage : glitch::gui::IGUIImage {
    virtual ~CGUIImage(); // slot +0x00 0x30728e
    virtual void draw(); // slot +0x20 0x306d7a
    virtual void serializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions *) const; // slot +0x74 0x306ff6
    virtual void deserializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions *); // slot +0x78 0x3070e4
    virtual void setImage(const boost::intrusive_ptr<glitch::video::ITexture> &); // slot +0x7C 0x306fb6
    virtual void setColor(glitch::video::SColor); // slot +0x80 0x306d24
    virtual void setScaleImage(bool); // slot +0x84 0x306d48
    virtual void setUseAlphaChannel(bool); // slot +0x88 0x306d36
    virtual bool isImageScaled() const; // slot +0x8C 0x306d5a
    virtual bool isAlphaChannelUsed() const; // slot +0x90 0x306d6a

    CGUIImage(glitch::gui::IGUIEnvironment *, glitch::gui::IGUIElement *, int, glitch::core::recti); // 0x306ee4

    glitch::video::SColor m_unk_BC; // +0xBC
    boost::intrusive_ptr<glitch::video::ITexture> m_texture; // +0xC0
    bool m_useAlphaChannel; // +0xC4
    bool m_scaleImage; // +0xC5
};
}}
SIZE_IS(glitch::gui::CGUIImage, 0xD4);
AT(glitch::gui::CGUIImage, m_texture, 0xC0);
AT(glitch::gui::CGUIImage, m_scaleImage, 0xC5);
