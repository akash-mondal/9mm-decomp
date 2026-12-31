#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/gui/CGUIContextMenu.h"

namespace glitch { namespace gui {
// size 0xF0
struct CGUIMenu : glitch::gui::CGUIContextMenu {
    HEADER_INLINE virtual ~CGUIMenu() HEADER_EMPTY_BODY // slot +0x00 0x30b14e
    virtual bool onEvent(const glitch::SEvent &); // slot +0x08 0x30ae4e
    virtual void updateAbsolutePosition(); // slot +0x0C 0x30ae2e
    virtual void draw(); // slot +0x20 0x30abde
    virtual void recalculateSize(); // slot +0xBC 0x30a88e
    virtual glitch::core::recti getHRect(const glitch::gui::CGUIContextMenu::SItem &, const glitch::core::recti &) const; // slot +0xC8 0x30aad4
    virtual glitch::core::recti getRect(const glitch::gui::CGUIContextMenu::SItem &, const glitch::core::recti &) const; // slot +0xCC 0x30aa9e

    CGUIMenu(glitch::gui::IGUIEnvironment *, glitch::gui::IGUIElement *, int, glitch::core::recti); // 0x30ab16
};
}}
SIZE_IS(glitch::gui::CGUIMenu, 0xF0);
