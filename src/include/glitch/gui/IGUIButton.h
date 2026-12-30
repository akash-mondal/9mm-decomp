#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/video/SColor.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/gui/IGUIElement.h"

namespace glitch { namespace gui {
// size about 0xC8 (never allocated alone)
struct IGUIButton : glitch::gui::IGUIElement {
    HEADER_INLINE virtual ~IGUIButton(); // slot +0x00 0x2f5344
    virtual void setOverrideFont(glitch::gui::IGUIFont * = 0) = 0; // slot +0x7C
    virtual void setImage(const boost::intrusive_ptr<glitch::video::ITexture> &) = 0; // slot +0x80
    virtual void setImage(const boost::intrusive_ptr<glitch::video::ITexture> &, const glitch::core::recti &) = 0; // slot +0x84
    virtual void setPressedImage(const boost::intrusive_ptr<glitch::video::ITexture> &) = 0; // slot +0x88
    virtual void setPressedImage(const boost::intrusive_ptr<glitch::video::ITexture> &, const glitch::core::recti &) = 0; // slot +0x8C
    virtual void setSpriteBank(glitch::gui::IGUISpriteBank *) = 0; // slot +0x90
    virtual void setSprite(glitch::gui::EGUI_BUTTON_STATE, int, glitch::video::SColor = video::SColor(255,255,255,255), bool = false) = 0; // slot +0x94
    virtual void setIsPushButton(bool) = 0; // slot +0x98
    virtual void setPressed(bool) = 0; // slot +0x9C
    virtual bool isPressed() const = 0; // slot +0xA0
    virtual void setUseAlphaChannel(bool) = 0; // slot +0xA4
    virtual bool isAlphaChannelUsed() const = 0; // slot +0xA8
    virtual bool isPushButton() const = 0; // slot +0xAC
    virtual void setDrawBorder(bool) = 0; // slot +0xB0
    virtual bool isDrawingBorder() const = 0; // slot +0xB4

    HEADER_INLINE IGUIButton(glitch::gui::IGUIEnvironment *, glitch::gui::IGUIElement *, int, glitch::core::recti); // 0x2f51c6
};
}}
SIZE_IS(glitch::gui::IGUIButton, 0xC8); // estimated
