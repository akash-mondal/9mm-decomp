#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/gui/IGUIElement.h"

namespace glitch { namespace gui {
// size 0xCC
struct CGUIModalScreen : glitch::gui::IGUIElement {
    HEADER_INLINE virtual ~CGUIModalScreen(); // slot +0x00 0x30ce56
    virtual bool onEvent(const glitch::SEvent &); // slot +0x08 0x30cc9e
    virtual void updateAbsolutePosition(); // slot +0x0C 0x30cc52
    virtual void addChild(glitch::gui::IGUIElement *); // slot +0x14 0x30ca28
    virtual void removeChild(glitch::gui::IGUIElement *); // slot +0x18 0x30c9f2
    virtual void draw(); // slot +0x20 0x30ca60
    virtual void serializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions *) const; // slot +0x74 0x30c9d4
    virtual void deserializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions *); // slot +0x78 0x30c9ec

    CGUIModalScreen(glitch::gui::IGUIEnvironment *, glitch::gui::IGUIElement *, int); // 0x30cb74

    unsigned int m_unk_BC; // +0xBC
};
}}
SIZE_IS(glitch::gui::CGUIModalScreen, 0xCC);
