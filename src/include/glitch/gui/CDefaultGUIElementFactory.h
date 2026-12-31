#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/gui/IGUIElementFactory.h"

namespace glitch { namespace gui {
// size 0xC
struct CDefaultGUIElementFactory : glitch::gui::IGUIElementFactory {
    HEADER_INLINE virtual ~CDefaultGUIElementFactory() HEADER_EMPTY_BODY // slot +0x00 0x2f3fa2
    virtual glitch::gui::IGUIElement *addGUIElement(glitch::gui::EGUI_ELEMENT_TYPE, glitch::gui::IGUIElement * = 0); // slot +0x0C 0x2f38a2
    virtual glitch::gui::IGUIElement *addGUIElement(const char *, glitch::gui::IGUIElement * = 0); // slot +0x10 0x2f3f22
    virtual int getCreatableGUIElementTypeCount() const; // slot +0x14 0x2f3858
    virtual glitch::gui::EGUI_ELEMENT_TYPE getCreateableGUIElementType(int) const; // slot +0x18 0x2f3862
    virtual const char *getCreateableGUIElementTypeName(int) const; // slot +0x1C 0x2f3876
    virtual const char *getCreateableGUIElementTypeName(glitch::gui::EGUI_ELEMENT_TYPE) const; // slot +0x20 0x2f388c

    CDefaultGUIElementFactory(glitch::gui::IGUIEnvironment *); // 0x2f3f06
    EGUI_ELEMENT_TYPE getTypeFromName(const char * name) const; // only inlined in the original

    glitch::gui::IGUIEnvironment *Environment; // +0x8
};
}}
SIZE_IS(glitch::gui::CDefaultGUIElementFactory, 0xC);
