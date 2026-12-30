#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/gui/IGUISpinBox.h"

namespace glitch { namespace gui {
// size 0xE8
struct CGUISpinBox : glitch::gui::IGUISpinBox {
    virtual ~CGUISpinBox(); // slot +0x00 0x3112a6
    virtual bool onEvent(const glitch::SEvent &); // slot +0x08 0x310f5a
    virtual void setText(const wchar_t *); // slot +0x44 0x310760
    virtual const wchar_t *getText() const; // slot +0x48 0x3107b2
    virtual void serializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions *) const; // slot +0x74 0x31083e
    virtual void deserializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions *); // slot +0x78 0x311082
    virtual glitch::gui::IGUIEditBox *getEditBox() const; // slot +0x7C 0x3106a2
    virtual void setValue(float); // slot +0x80 0x3107ca
    virtual float getValue() const; // slot +0x84 0x31112e
    virtual void setRange(float, float); // slot +0x88 0x3106b0
    virtual float getMin() const; // slot +0x8C 0x3106d6
    virtual float getMax() const; // slot +0x90 0x3106e4
    virtual void setStepSize(float = 1.f); // slot +0x94 0x310700
    virtual void setDecimalPlaces(int); // slot +0x98 0x310ea6
    virtual float getStepSize() const; // slot +0x9C 0x3106f2
    virtual void verifyValueRange(); // slot +0xA0 0x310712

    CGUISpinBox(const wchar_t *, glitch::gui::IGUIEnvironment *, glitch::gui::IGUIElement *, int, const glitch::core::recti &); // 0x310906

    glitch::gui::IGUIEditBox *m_unk_BC; // +0xBC
    glitch::gui::IGUIButton *m_unk_C0; // +0xC0
    glitch::gui::IGUIButton *m_unk_C4; // +0xC4
    float m_stepSize; // +0xC8
    float m_min; // +0xCC
    float m_max; // +0xD0
    glitch::core::stringw m_unk_D4; // +0xD4
    int m_decimalPlaces; // +0xD8
};
}}
SIZE_IS(glitch::gui::CGUISpinBox, 0xE8);
AT(glitch::gui::CGUISpinBox, m_unk_C0, 0xC0);
AT(glitch::gui::CGUISpinBox, m_min, 0xCC);
AT(glitch::gui::CGUISpinBox, m_decimalPlaces, 0xD8);
