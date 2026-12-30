#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/video/SColor.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/rect.h"
#include "glitch/gui/IGUIButton.h"

namespace glitch { namespace gui {
// size 0x148
struct CGUIButton : glitch::gui::IGUIButton {
    struct ButtonSprite {
        int Index;
        glitch::video::SColor Color;
        bool Loop;
    };
    virtual ~CGUIButton(); // slot +0x00 0x2f4d66
    virtual bool onEvent(const glitch::SEvent &); // slot +0x08 0x2f4776
    virtual void draw(); // slot +0x20 0x2f4308
    virtual void serializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions *) const; // slot +0x74 0x2f4a94
    virtual void deserializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions *); // slot +0x78 0x2f4ea0
    virtual void setOverrideFont(glitch::gui::IGUIFont * = 0); // slot +0x7C 0x2f40f8
    virtual void setImage(const boost::intrusive_ptr<glitch::video::ITexture> &); // slot +0x80 0x2f50e2
    virtual void setImage(const boost::intrusive_ptr<glitch::video::ITexture> &, const glitch::core::recti &); // slot +0x84 0x2f4e08
    virtual void setPressedImage(const boost::intrusive_ptr<glitch::video::ITexture> &); // slot +0x88 0x2f470e
    virtual void setPressedImage(const boost::intrusive_ptr<glitch::video::ITexture> &, const glitch::core::recti &); // slot +0x8C 0x2f516a
    virtual void setSpriteBank(glitch::gui::IGUISpriteBank *); // slot +0x90 0x2f4132
    virtual void setSprite(glitch::gui::EGUI_BUTTON_STATE, int, glitch::video::SColor = video::SColor(255,255,255,255), bool = false); // slot +0x94 0x2f4018
    virtual void setIsPushButton(bool); // slot +0x98 0x2f405e
    virtual void setPressed(bool); // slot +0x9C 0x2f40c2
    virtual bool isPressed() const; // slot +0xA0 0x2f4070
    virtual void setUseAlphaChannel(bool); // slot +0xA4 0x2f4090
    virtual bool isAlphaChannelUsed() const; // slot +0xA8 0x2f40a2
    virtual bool isPushButton() const; // slot +0xAC 0x2f4080
    virtual void setDrawBorder(bool); // slot +0xB0 0x2f4006
    virtual bool isDrawingBorder() const; // slot +0xB4 0x2f40b2

    CGUIButton(glitch::gui::IGUIEnvironment *, glitch::gui::IGUIElement *, int, glitch::core::recti, bool = false); // 0x2f416c

    bool m_unk_BC; // +0xBC
    bool m_unk_BD; // +0xBD
    bool m_unk_BE; // +0xBE
    bool m_unk_BF; // +0xBF
    unsigned int m_unk_C0; // +0xC0
    glitch::gui::IGUISpriteBank *m_iguiSpriteBank; // +0xC4
    glitch::gui::IGUIFont *m_iguiFont; // +0xC8
    glitch::gui::CGUIButton::ButtonSprite m_unk_CC[6]; // +0xCC
    boost::intrusive_ptr<glitch::video::ITexture> m_unk_114; // +0x114
    boost::intrusive_ptr<glitch::video::ITexture> m_unk_118; // +0x118
    glitch::core::recti m_imageRect; // +0x11C
    glitch::core::recti m_pressedImageRect; // +0x12C
};
}}
SIZE_IS(glitch::gui::CGUIButton, 0x148);
AT(glitch::gui::CGUIButton, m_unk_C0, 0xC0);
AT(glitch::gui::CGUIButton, m_pressedImageRect, 0x12C);
