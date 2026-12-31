#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/gui/IGUICheckBox.h"

namespace glitch { namespace gui {
// size 0xD0
struct CGUICheckBox : glitch::gui::IGUICheckBox {
    HEADER_INLINE virtual ~CGUICheckBox() HEADER_EMPTY_BODY // slot +0x00 0x2f5b9a
    virtual bool onEvent(const glitch::SEvent &); // slot +0x08 0x2f570e
    virtual void draw(); // slot +0x20 0x2f54a4
    virtual void serializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions *) const; // slot +0x74 0x2f56ba
    virtual void deserializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions *); // slot +0x78 0x2f58f6
    virtual void setChecked(bool); // slot +0x7C 0x2f53ae
    virtual bool isChecked() const; // slot +0x80 0x2f53c0

    CGUICheckBox(bool, glitch::gui::IGUIEnvironment *, glitch::gui::IGUIElement *, int, glitch::core::recti); // 0x2f53d0

    bool m_unk_BC; // +0xBC
    bool m_unk_BD; // +0xBD
    unsigned int m_unk_C0; // +0xC0
};
}}
SIZE_IS(glitch::gui::CGUICheckBox, 0xD0);
AT(glitch::gui::CGUICheckBox, m_unk_C0, 0xC0);
