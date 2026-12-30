#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/gui/IGUITab.h"
#include "glitch/video/SColor.h"

namespace glitch { namespace gui {
// size 0xD8
struct CGUITab : glitch::gui::IGUITab {
    HEADER_INLINE virtual ~CGUITab(); // slot +0x00 0x315258
    virtual void draw(); // slot +0x20 0x31302e
    virtual void serializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions *) const; // slot +0x74 0x3146f6
    virtual void deserializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions *); // slot +0x78 0x3148ae
    virtual int getNumber() const; // slot +0x7C 0x31300e
    virtual void setDrawBackground(bool = true); // slot +0x80 0x313096
    virtual void setBackgroundColor(glitch::video::SColor); // slot +0x84 0x3130a8
    virtual bool isDrawingBackground() const; // slot +0x88 0x3130da
    virtual glitch::video::SColor getBackgroundColor() const; // slot +0x8C 0x3130ea
    virtual void setTextColor(glitch::video::SColor); // slot +0x90 0x3130ba
    virtual glitch::video::SColor getTextColor() const; // slot +0x94 0x3130cc
    virtual void setNumber(int); // slot +0x98 0x31301c

    CGUITab(int, glitch::gui::IGUIEnvironment *, glitch::gui::IGUIElement *, const glitch::core::recti &, int); // 0x312f00

    int m_unk_BC; // +0xBC
    bool m_drawBackground; // +0xC0
    glitch::video::SColor m_backgroundColor; // +0xC1
    glitch::video::SColor m_textColor; // +0xC5
};
}}
SIZE_IS(glitch::gui::CGUITab, 0xD8);
AT(glitch::gui::CGUITab, m_drawBackground, 0xC0);
AT(glitch::gui::CGUITab, m_textColor, 0xC5);
