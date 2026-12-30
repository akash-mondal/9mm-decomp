#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/IReferenceCounted.h"

namespace glitch { namespace gui {
// size about 0xC (never allocated alone)
struct IGUIElementFactory : glitch::IReferenceCounted {
    virtual ~IGUIElementFactory(); // slot +0x00 0x2f3f94
    virtual glitch::gui::CGUIImage *addGUIElement(glitch::gui::EGUI_ELEMENT_TYPE, glitch::gui::IGUIElement *) = 0; // slot +0x0C
    virtual void addGUIElement(const char *, glitch::gui::IGUIElement *) = 0; // slot +0x10
    virtual int getCreatableGUIElementTypeCount() const = 0; // slot +0x14
    virtual int getCreateableGUIElementType(int) const = 0; // slot +0x18
    virtual bool getCreateableGUIElementTypeName(int) const = 0; // slot +0x1C
    virtual bool getCreateableGUIElementTypeName(glitch::gui::EGUI_ELEMENT_TYPE) const = 0; // slot +0x20

    glitch::gui::IGUIEnvironment *m_iguiEnvironment; // +0x8
};
}}
SIZE_IS(glitch::gui::IGUIElementFactory, 0xC); // estimated
AT(glitch::gui::IGUIElementFactory, m_iguiEnvironment, 0x8);
