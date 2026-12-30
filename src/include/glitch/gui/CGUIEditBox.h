#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/video/SColor.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/rect.h"
#include "glitch/gui/IGUIEditBox.h"

namespace glitch { namespace gui {
// size 0x140
struct CGUIEditBox : glitch::gui::IGUIEditBox {
    virtual ~CGUIEditBox(); // slot +0x00 0x2fb94c
    virtual bool onEvent(const glitch::SEvent &); // slot +0x08 0x2fe098
    virtual void updateAbsolutePosition(); // slot +0x0C 0x2fe134
    virtual void draw(); // slot +0x20 0x2fc598
    virtual void setText(const wchar_t *); // slot +0x44 0x2fc544
    virtual void serializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions *) const; // slot +0x74 0x2fbcb2
    virtual void deserializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions *); // slot +0x78 0x2fb9f8
    virtual void setOverrideFont(glitch::gui::IGUIFont * = 0); // slot +0x7C 0x2fe16c
    virtual void setOverrideColor(glitch::video::SColor); // slot +0x80 0x2fafaa
    virtual void enableOverrideColor(bool); // slot +0x84 0x2fafd4
    virtual void setDrawBorder(bool); // slot +0x88 0x2fafc2
    virtual void setTextAlignment(glitch::gui::EGUI_ALIGNMENT, glitch::gui::EGUI_ALIGNMENT); // slot +0x8C 0x2fb028
    virtual void setWordWrap(bool); // slot +0x90 0x2fe154
    virtual bool isWordWrapEnabled() const; // slot +0x94 0x2fafe6
    virtual void setMultiLine(bool); // slot +0x98 0x2faff6
    virtual bool isMultiLineEnabled() const; // slot +0x9C 0x2fb008
    virtual void setAutoScroll(bool); // slot +0xA0 0x2fb042
    virtual bool isAutoScrollEnabled() const; // slot +0xA4 0x2fb054
    virtual void setPasswordBox(bool, wchar_t = L'*'); // slot +0xA8 0x2fb4cc
    virtual bool isPasswordBox() const; // slot +0xAC 0x2fb018
    virtual glitch::core::dimension2d<int> getTextDimension(); // slot +0xB0 0x2fb3e6
    virtual void setMax(unsigned int); // slot +0xB4 0x2fbc2c
    virtual unsigned int getMax() const; // slot +0xB8 0x2fb064

    CGUIEditBox(const wchar_t *, bool, glitch::gui::IGUIEnvironment *, glitch::gui::IGUIElement *, int, const glitch::core::recti &); // 0x2fe1ac
    void setTextRect(int); // 0x2fb072
    int getCursorPos(int, int); // 0x2fb268
    int getLineFromPos(int); // 0x2fb3a0
    void calculateScrollPos(); // 0x2fb554
    bool processMouse(const glitch::SEvent &); // 0x2fb704
    void breakText(); // 0x2fbea0
    void inputChar(wchar_t); // 0x2fc2da
    bool processKey(const glitch::SEvent &); // 0x2fd0b4

    bool m_unk_BC; // +0xBC
    bool m_unk_BD; // +0xBD
    bool m_unk_BE; // +0xBE
    int m_unk_C0; // +0xC0
    int m_unk_C4; // +0xC4
    glitch::video::SColor m_overrideColor; // +0xC8
    glitch::gui::IGUIFont *m_unk_CC; // +0xCC
    glitch::gui::IGUIFont *m_unk_D0; // +0xD0
    glitch::IOSOperator *m_iosOperator; // +0xD4
    unsigned int m_unk_D8; // +0xD8
    int m_unk_DC; // +0xDC
    int m_unk_E0; // +0xE0
    int m_unk_E4; // +0xE4
    unsigned int m_max; // +0xE8
    bool m_isWordWrapEnabled; // +0xEC
    bool m_multiLine; // +0xED
    bool m_autoScroll; // +0xEE
    bool m_isPasswordBox; // +0xEF
    wchar_t m_unk_F0; // +0xF0
    glitch::gui::EGUI_ALIGNMENT m_hTextAlign; // +0xF4
    glitch::gui::EGUI_ALIGNMENT m_vTextAlign; // +0xF8
    std::vector<glitch::core::stringw, glitch::core::SAllocator<glitch::core::stringw> > m_unk_FC; // +0xFC
    std::vector<int, glitch::core::SAllocator<int> > m_unk_108; // +0x108
    glitch::core::recti m_unk_114; // +0x114
    glitch::core::recti m_unk_124; // +0x124
};
}}
SIZE_IS(glitch::gui::CGUIEditBox, 0x140);
AT(glitch::gui::CGUIEditBox, m_unk_C0, 0xC0);
AT(glitch::gui::CGUIEditBox, m_isWordWrapEnabled, 0xEC);
AT(glitch::gui::CGUIEditBox, m_unk_124, 0x124);
