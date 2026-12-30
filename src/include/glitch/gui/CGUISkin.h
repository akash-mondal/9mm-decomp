#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/video/SColor.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/gui/IGUISkin.h"

namespace glitch { namespace gui {
// size 0x128
struct CGUISkin : glitch::gui::IGUISkin {
    virtual void serializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions * = 0) const; // slot +0x00 0x30fb76
    virtual void deserializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions * = 0); // slot +0x04 0x30fd32
    virtual ~CGUISkin(); // slot +0x08 0x310502
    virtual glitch::video::SColor getColor(glitch::gui::EGUI_DEFAULT_COLOR) const; // slot +0x10 0x30fb1e
    virtual void setColor(glitch::gui::EGUI_DEFAULT_COLOR, glitch::video::SColor); // slot +0x14 0x30e5fa
    virtual int getSize(glitch::gui::EGUI_DEFAULT_SIZE) const; // slot +0x18 0x30e612
    virtual const wchar_t *getDefaultText(glitch::gui::EGUI_DEFAULT_TEXT) const; // slot +0x1C 0x30fcd8
    virtual void setDefaultText(glitch::gui::EGUI_DEFAULT_TEXT, const wchar_t *); // slot +0x20 0x30fe5e
    virtual void setSize(glitch::gui::EGUI_DEFAULT_SIZE, int); // slot +0x24 0x30e628
    virtual glitch::gui::IGUIFont *getFont(glitch::gui::EGUI_DEFAULT_FONT = EGDF_DEFAULT) const; // slot +0x28 0x30e640
    virtual void setFont(glitch::gui::IGUIFont *, glitch::gui::EGUI_DEFAULT_FONT = EGDF_DEFAULT); // slot +0x2C 0x30e662
    virtual glitch::gui::IGUISpriteBank *getSpriteBank() const; // slot +0x30 0x30e6ac
    virtual void setSpriteBank(glitch::gui::IGUISpriteBank *); // slot +0x34 0x30fcf8
    virtual unsigned int getIcon(glitch::gui::EGUI_DEFAULT_ICON) const; // slot +0x38 0x30e6ba
    virtual void setIcon(glitch::gui::EGUI_DEFAULT_ICON, unsigned int); // slot +0x3C 0x30e6d4
    virtual void draw3DButtonPaneStandard(glitch::gui::IGUIElement *, const glitch::core::recti &, const glitch::core::recti * = 0); // slot +0x40 0x30ea4c
    virtual void draw3DButtonPanePressed(glitch::gui::IGUIElement *, const glitch::core::recti &, const glitch::core::recti * = 0); // slot +0x44 0x30f9ae
    virtual void draw3DSunkenPane(glitch::gui::IGUIElement *, glitch::video::SColor, bool, bool, const glitch::core::recti &, const glitch::core::recti * = 0); // slot +0x48 0x30f75e
    virtual glitch::core::recti draw3DWindowBackground(glitch::gui::IGUIElement *, bool, glitch::video::SColor, const glitch::core::recti &, const glitch::core::recti * = 0); // slot +0x4C 0x30f32c
    virtual void draw3DMenuPane(glitch::gui::IGUIElement *, const glitch::core::recti &, const glitch::core::recti * = 0); // slot +0x50 0x30f09a
    virtual void draw3DToolBar(glitch::gui::IGUIElement *, const glitch::core::recti &, const glitch::core::recti * = 0); // slot +0x54 0x30ef0c
    virtual void draw3DTabButton(glitch::gui::IGUIElement *, bool, const glitch::core::recti &, const glitch::core::recti * = 0, glitch::gui::EGUI_ALIGNMENT = EGUIA_UPPER_LEFT); // slot +0x58 0x30ec60
    virtual void draw3DTabBody(glitch::gui::IGUIElement *, bool, bool, const glitch::core::recti &, const glitch::core::recti * = 0, int = -1, glitch::gui::EGUI_ALIGNMENT = EGUIA_UPPER_LEFT); // slot +0x5C 0x30e7a0
    virtual void drawIcon(glitch::gui::IGUIElement *, glitch::gui::EGUI_DEFAULT_ICON, glitch::core::position2d<int>, unsigned int = 0, unsigned int = 0, bool = false, const glitch::core::recti * = 0); // slot +0x60 0x30e726
    virtual void draw2DRectangle(glitch::gui::IGUIElement *, const glitch::video::SColor &, const glitch::core::recti &, const glitch::core::recti * = 0); // slot +0x64 0x30e6fc
    virtual glitch::gui::EGUI_SKIN_TYPE getType() const; // slot +0x68 0x30e6ee

    CGUISkin(glitch::gui::EGUI_SKIN_TYPE, glitch::video::IVideoDriver *); // 0x30fe84

    glitch::video::SColor m_unk_4[21]; // +0x4
    int m_unk_58[10]; // +0x58
    unsigned int m_unk_80[23]; // +0x80
    glitch::gui::IGUIFont *m_unk_DC[5]; // +0xDC
    glitch::gui::IGUISpriteBank *m_spriteBank; // +0xF0
    glitch::core::stringw m_unk_F4[8]; // +0xF4
    glitch::video::IVideoDriver *m_unk_114; // +0x114
    bool m_unk_118; // +0x118
    glitch::gui::EGUI_SKIN_TYPE m_type; // +0x11C
};
}}
SIZE_IS(glitch::gui::CGUISkin, 0x128);
AT(glitch::gui::CGUISkin, m_unk_4, 0x4);
AT(glitch::gui::CGUISkin, m_type, 0x11C);
