#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/video/SColor.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/io/IAttributeExchangingObject.h"

namespace glitch { namespace gui {
// size about 0xC (never allocated alone)
struct IGUISkin : virtual glitch::io::IAttributeExchangingObject {
    HEADER_INLINE virtual ~IGUISkin(); // slot +0x08 0x310646
    virtual glitch::video::SColor getColor(glitch::gui::EGUI_DEFAULT_COLOR) const = 0; // slot +0x10
    virtual void setColor(glitch::gui::EGUI_DEFAULT_COLOR, glitch::video::SColor) = 0; // slot +0x14
    virtual int getSize(glitch::gui::EGUI_DEFAULT_SIZE) const = 0; // slot +0x18
    virtual const wchar_t *getDefaultText(glitch::gui::EGUI_DEFAULT_TEXT) const = 0; // slot +0x1C
    virtual void setDefaultText(glitch::gui::EGUI_DEFAULT_TEXT, const wchar_t *) = 0; // slot +0x20
    virtual void setSize(glitch::gui::EGUI_DEFAULT_SIZE, int) = 0; // slot +0x24
    virtual glitch::gui::IGUIFont *getFont(glitch::gui::EGUI_DEFAULT_FONT = EGDF_DEFAULT) const = 0; // slot +0x28
    virtual void setFont(glitch::gui::IGUIFont *, glitch::gui::EGUI_DEFAULT_FONT = EGDF_DEFAULT) = 0; // slot +0x2C
    virtual glitch::gui::IGUISpriteBank *getSpriteBank() const = 0; // slot +0x30
    virtual void setSpriteBank(glitch::gui::IGUISpriteBank *) = 0; // slot +0x34
    virtual unsigned int getIcon(glitch::gui::EGUI_DEFAULT_ICON) const = 0; // slot +0x38
    virtual void setIcon(glitch::gui::EGUI_DEFAULT_ICON, unsigned int) = 0; // slot +0x3C
    virtual void draw3DButtonPaneStandard(glitch::gui::IGUIElement *, const glitch::core::recti &, const glitch::core::recti * = 0) = 0; // slot +0x40
    virtual void draw3DButtonPanePressed(glitch::gui::IGUIElement *, const glitch::core::recti &, const glitch::core::recti * = 0) = 0; // slot +0x44
    virtual void draw3DSunkenPane(glitch::gui::IGUIElement *, glitch::video::SColor, bool, bool, const glitch::core::recti &, const glitch::core::recti * = 0) = 0; // slot +0x48
    virtual glitch::core::recti draw3DWindowBackground(glitch::gui::IGUIElement *, bool, glitch::video::SColor, const glitch::core::recti &, const glitch::core::recti * = 0) = 0; // slot +0x4C
    virtual void draw3DMenuPane(glitch::gui::IGUIElement *, const glitch::core::recti &, const glitch::core::recti * = 0) = 0; // slot +0x50
    virtual void draw3DToolBar(glitch::gui::IGUIElement *, const glitch::core::recti &, const glitch::core::recti * = 0) = 0; // slot +0x54
    virtual void draw3DTabButton(glitch::gui::IGUIElement *, bool, const glitch::core::recti &, const glitch::core::recti * = 0, glitch::gui::EGUI_ALIGNMENT = EGUIA_UPPER_LEFT) = 0; // slot +0x58
    virtual void draw3DTabBody(glitch::gui::IGUIElement *, bool, bool, const glitch::core::recti &, const glitch::core::recti * = 0, int = -1, glitch::gui::EGUI_ALIGNMENT = EGUIA_UPPER_LEFT) = 0; // slot +0x5C
    virtual void drawIcon(glitch::gui::IGUIElement *, glitch::gui::EGUI_DEFAULT_ICON, glitch::core::position2d<int>, unsigned int = 0, unsigned int = 0, bool = false, const glitch::core::recti * = 0) = 0; // slot +0x60
    virtual void draw2DRectangle(glitch::gui::IGUIElement *, const glitch::video::SColor &, const glitch::core::recti &, const glitch::core::recti * = 0) = 0; // slot +0x64
    HEADER_INLINE virtual glitch::gui::EGUI_SKIN_TYPE getType() const; // slot +0x68 0x3105a8
};
}}
SIZE_IS(glitch::gui::IGUISkin, 0xC); // estimated
