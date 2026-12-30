#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/IReferenceCounted.h"

namespace glitch { namespace gui {
// size about 0x8 (never allocated alone)
struct IGUIElementFactory : glitch::IReferenceCounted {
    HEADER_INLINE virtual ~IGUIElementFactory() HEADER_EMPTY_BODY // slot +0x00 0x2f3f94
    virtual glitch::gui::IGUIElement *addGUIElement(glitch::gui::EGUI_ELEMENT_TYPE, glitch::gui::IGUIElement * = 0) = 0; // slot +0x0C
    virtual glitch::gui::IGUIElement *addGUIElement(const char *, glitch::gui::IGUIElement * = 0) = 0; // slot +0x10
    virtual int getCreatableGUIElementTypeCount() const = 0; // slot +0x14
    virtual glitch::gui::EGUI_ELEMENT_TYPE getCreateableGUIElementType(int) const = 0; // slot +0x18
    virtual const char *getCreateableGUIElementTypeName(int) const = 0; // slot +0x1C
    virtual const char *getCreateableGUIElementTypeName(glitch::gui::EGUI_ELEMENT_TYPE) const = 0; // slot +0x20
};
}}
SIZE_IS(glitch::gui::IGUIElementFactory, 0x8); // estimated
