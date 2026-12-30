#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/video/SColor.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/gui/IGUIElement.h"

namespace glitch { namespace gui {
// size about 0xC8 (never allocated alone)
struct IGUIImage : glitch::gui::IGUIElement {
    HEADER_INLINE virtual ~IGUIImage(); // slot +0x00 0x307478
    virtual void setImage(const boost::intrusive_ptr<glitch::video::ITexture> &) = 0; // slot +0x7C
    virtual void setColor(glitch::video::SColor) = 0; // slot +0x80
    virtual void setScaleImage(bool) = 0; // slot +0x84
    virtual void setUseAlphaChannel(bool) = 0; // slot +0x88
    virtual bool isImageScaled() const = 0; // slot +0x8C
    virtual bool isAlphaChannelUsed() const = 0; // slot +0x90

    HEADER_INLINE IGUIImage(glitch::gui::IGUIEnvironment *, glitch::gui::IGUIElement *, int, glitch::core::recti); // 0x3072fa
};
}}
SIZE_IS(glitch::gui::IGUIImage, 0xC8); // estimated
