#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/gui/IGUIElement.h"

namespace glitch { namespace gui {
// size about 0xC8 (never allocated alone)
struct IGUITabControl : glitch::gui::IGUIElement {
    HEADER_INLINE virtual ~IGUITabControl(); // slot +0x00 0x315046
    virtual glitch::gui::IGUITab *addTab(const wchar_t *, int = -1) = 0; // slot +0x7C
    virtual int getTabCount() const = 0; // slot +0x80
    virtual glitch::gui::IGUITab *getTab(int) const = 0; // slot +0x84
    virtual bool setActiveTab(int) = 0; // slot +0x88
    virtual bool setActiveTab(glitch::gui::IGUIElement *) = 0; // slot +0x8C
    virtual int getActiveTab() const = 0; // slot +0x90
    virtual void setTabHeight(int) = 0; // slot +0x94
    virtual int getTabHeight() const = 0; // slot +0x98
    virtual void setTabVerticalAlignment(glitch::gui::EGUI_ALIGNMENT) = 0; // slot +0x9C
    virtual glitch::gui::EGUI_ALIGNMENT getTabVerticalAlignment() const = 0; // slot +0xA0
    virtual void setTabExtraWidth(int) = 0; // slot +0xA4
    virtual int getTabExtraWidth() const = 0; // slot +0xA8

    HEADER_INLINE IGUITabControl(glitch::gui::IGUIEnvironment *, glitch::gui::IGUIElement *, int, glitch::core::recti); // 0x314cde
};
}}
SIZE_IS(glitch::gui::IGUITabControl, 0xC8); // estimated
