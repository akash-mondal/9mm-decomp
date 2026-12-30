#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/rect.h"
#include "glitch/gui/IGUIScrollBar.h"

namespace glitch { namespace gui {
// size 0x104
struct CGUIScrollBar : glitch::gui::IGUIScrollBar {
    virtual ~CGUIScrollBar(); // slot +0x00 0x30e38a
    virtual bool onEvent(const glitch::SEvent &); // slot +0x08 0x30ddba
    virtual void updateAbsolutePosition(); // slot +0x0C 0x30d86e
    virtual void draw(); // slot +0x20 0x30d956
    virtual void serializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions *) const; // slot +0x74 0x30dce4
    virtual void deserializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions *); // slot +0x78 0x30e1e4
    virtual int getMax() const; // slot +0x7C 0x30d0be
    virtual void setMax(int); // slot +0x80 0x30d0cc
    virtual int getSmallStep() const; // slot +0x84 0x30d06a
    virtual void setSmallStep(int); // slot +0x88 0x30d078
    virtual int getLargeStep() const; // slot +0x8C 0x30d094
    virtual void setLargeStep(int); // slot +0x90 0x30d0a2
    virtual int getPos() const; // slot +0x94 0x30d12e
    virtual void setPos(int); // slot +0x98 0x30cf74

    CGUIScrollBar(bool, glitch::gui::IGUIEnvironment *, glitch::gui::IGUIElement *, int, glitch::core::recti, bool = false); // 0x30db4a
    int getPosFromMousePos(int, int) const; // 0x30cee8
    void refreshControls(); // 0x30d13c

    glitch::gui::IGUIButton *m_unk_BC; // +0xBC
    glitch::gui::IGUIButton *m_cguiButton; // +0xC0
    glitch::core::recti m_unk_C4; // +0xC4
    bool m_unk_D4; // +0xD4
    bool m_horizontal; // +0xD5
    bool m_unk_D6; // +0xD6
    bool m_unk_D7; // +0xD7
    int m_pos; // +0xD8
    int m_unk_DC; // +0xDC
    unsigned int m_unk_E0; // +0xE0
    int m_max; // +0xE4
    int m_smallStep; // +0xE8
    int m_largeStep; // +0xEC
    int m_unk_F0; // +0xF0
    unsigned int m_unk_F4; // +0xF4
};
}}
SIZE_IS(glitch::gui::CGUIScrollBar, 0x104);
AT(glitch::gui::CGUIScrollBar, m_cguiButton, 0xC0);
AT(glitch::gui::CGUIScrollBar, m_unk_DC, 0xDC);
AT(glitch::gui::CGUIScrollBar, m_unk_F4, 0xF4);
