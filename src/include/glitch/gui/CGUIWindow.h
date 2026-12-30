#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/gui/IGUIWindow.h"

namespace glitch { namespace gui {
// size 0xE0
struct CGUIWindow : glitch::gui::IGUIWindow {
    virtual ~CGUIWindow(); // slot +0x00 0x31b11e
    virtual bool onEvent(const glitch::SEvent &); // slot +0x08 0x31ada0
    virtual void updateAbsolutePosition(); // slot +0x0C 0x319fb8
    virtual void draw(); // slot +0x20 0x31a624
    virtual glitch::gui::CGUIButton *getCloseButton() const; // slot +0x7C 0x319fc2
    virtual glitch::gui::CGUIButton *getMinimizeButton() const; // slot +0x80 0x319fd0
    virtual glitch::gui::CGUIButton *getMaximizeButton() const; // slot +0x84 0x319fde

    CGUIWindow(glitch::gui::IGUIEnvironment *, glitch::gui::IGUIElement *, int, glitch::core::recti); // 0x319fec

    int m_unk_BC; // +0xBC
    glitch::gui::CGUIModalScreen *m_cguiModalScreen; // +0xC0
    bool m_unk_C4; // +0xC4
    glitch::gui::CGUIButton *m_closeButton; // +0xC8
    glitch::gui::CGUIButton *m_minimizeButton; // +0xCC
    glitch::gui::CGUIButton *m_maximizeButton; // +0xD0
};
}}
SIZE_IS(glitch::gui::CGUIWindow, 0xE0);
AT(glitch::gui::CGUIWindow, m_cguiModalScreen, 0xC0);
AT(glitch::gui::CGUIWindow, m_closeButton, 0xC8);
AT(glitch::gui::CGUIWindow, m_maximizeButton, 0xD0);
