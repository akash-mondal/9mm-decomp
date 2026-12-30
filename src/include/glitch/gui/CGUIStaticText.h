#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/gui/IGUIStaticText.h"
#include "glitch/video/SColor.h"

namespace glitch { namespace gui {
// size 0xF4
struct CGUIStaticText : glitch::gui::IGUIStaticText {
    virtual ~CGUIStaticText(); // slot +0x00 0x3122cc
    virtual void updateAbsolutePosition(); // slot +0x0C 0x312772
    virtual void draw(); // slot +0x20 0x312822
    virtual void setText(const wchar_t *); // slot +0x44 0x312792
    virtual void serializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions *) const; // slot +0x74 0x311dfc
    virtual void deserializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions *); // slot +0x78 0x3120ee
    virtual void setOverrideFont(glitch::gui::IGUIFont * = 0); // slot +0x7C 0x3127d6
    virtual glitch::gui::IGUIFont *getOverrideFont() const; // slot +0x80 0x311bf8
    virtual void setOverrideColor(glitch::video::SColor); // slot +0x84 0x311c06
    virtual const glitch::video::SColor &getOverrideColor() const; // slot +0x88 0x311c74
    virtual void enableOverrideColor(bool); // slot +0x8C 0x311c82
    virtual bool isOverrideColorEnabled() const; // slot +0x90 0x311c94
    virtual void setBackgroundColor(glitch::video::SColor); // slot +0x94 0x311c1e
    virtual void setDrawBackground(bool); // slot +0x98 0x311c36
    virtual void setDrawBorder(bool); // slot +0x9C 0x311c48
    virtual void setTextAlignment(glitch::gui::EGUI_ALIGNMENT, glitch::gui::EGUI_ALIGNMENT); // slot +0xA0 0x311c5a
    virtual void setWordWrap(bool); // slot +0xA4 0x3127be
    virtual bool isWordWrapEnabled() const; // slot +0xA8 0x311ca4
    virtual int getTextHeight() const; // slot +0xAC 0x311d5a
    virtual int getTextWidth() const; // slot +0xB0 0x311cb4

    CGUIStaticText(const wchar_t *, bool, glitch::gui::IGUIEnvironment *, glitch::gui::IGUIElement *, int, const glitch::core::recti &, bool = false); // 0x311f3c
    void breakText(); // 0x312346

    std::vector<glitch::core::stringw, glitch::core::SAllocator<glitch::core::stringw> > m_unk_BC; // +0xBC
    bool m_drawBorder; // +0xC8
    glitch::gui::EGUI_ALIGNMENT m_hTextAlign; // +0xCC
    glitch::gui::EGUI_ALIGNMENT m_vTextAlign; // +0xD0
    bool m_isOverrideColorEnabled; // +0xD4
    bool m_isWordWrapEnabled; // +0xD5
    bool m_drawBackground; // +0xD6
    glitch::video::SColor m_overrideColor; // +0xD7
    glitch::video::SColor m_unk_DB; // +0xDB
    glitch::gui::IGUIFont *m_overrideFont; // +0xE0
    glitch::gui::IGUIFont *m_referenceCounted; // +0xE4
};
}}
SIZE_IS(glitch::gui::CGUIStaticText, 0xF4);
AT(glitch::gui::CGUIStaticText, m_isWordWrapEnabled, 0xD5);
AT(glitch::gui::CGUIStaticText, m_referenceCounted, 0xE4);
