#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/gui/CGUIWindow.h"

namespace glitch { namespace gui {
// size 0x100
struct CGUIMessageBox : glitch::gui::CGUIWindow {
    virtual ~CGUIMessageBox(); // slot +0x00 0x30c8a4
    virtual bool onEvent(const glitch::SEvent &); // slot +0x08 0x30ba76
    virtual void serializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions *) const; // slot +0x74 0x30c3d0
    virtual void deserializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions *); // slot +0x78 0x30c64c

    CGUIMessageBox(glitch::gui::IGUIEnvironment *, const wchar_t *, const wchar_t *, int, glitch::gui::IGUIElement *, int, glitch::core::recti); // 0x30c4c8
    void refreshControls(); // 0x30bcc6

    glitch::gui::CGUIButton *m_okButton; // +0xD4
    glitch::gui::CGUIButton *m_cancelButton; // +0xD8
    glitch::gui::CGUIButton *m_yesButton; // +0xDC
    glitch::gui::CGUIButton *m_cguiButton; // +0xE0
    glitch::gui::CGUIStaticText *m_cguiStaticText; // +0xE4
    int m_unk_E8; // +0xE8
    glitch::core::stringw m_messageText; // +0xEC
    bool m_unk_F0; // +0xF0
};
}}
SIZE_IS(glitch::gui::CGUIMessageBox, 0x100);
AT(glitch::gui::CGUIMessageBox, m_cguiButton, 0xE0);
AT(glitch::gui::CGUIMessageBox, m_unk_E8, 0xE8);
AT(glitch::gui::CGUIMessageBox, m_unk_F0, 0xF0);
