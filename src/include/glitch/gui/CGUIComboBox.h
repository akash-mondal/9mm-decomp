#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/gui/IGUIComboBox.h"

namespace glitch { namespace gui {
// size 0xF4
struct CGUIComboBox : glitch::gui::IGUIComboBox {
    HEADER_INLINE virtual ~CGUIComboBox(); // slot +0x00 0x2f8802
    virtual bool onEvent(const glitch::SEvent &); // slot +0x08 0x2f7e8c
    virtual void draw(); // slot +0x20 0x2f77ae
    virtual const wchar_t *getText() const; // slot +0x48 0x2f750c
    virtual void serializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions *) const; // slot +0x74 0x2f7d0c
    virtual void deserializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions *); // slot +0x78 0x2f842a
    virtual unsigned int getItemCount() const; // slot +0x7C 0x2f753a
    virtual const wchar_t *getItem(unsigned int) const; // slot +0x80 0x2f7784
    virtual unsigned int addItem(const wchar_t *); // slot +0x84 0x2f85ae
    virtual void removeItem(unsigned int); // slot +0x88 0x2f8344
    virtual void clear(); // slot +0x8C 0x2f83b0
    virtual int getSelected() const; // slot +0x90 0x2f752c
    virtual void setSelected(int); // slot +0x94 0x2f770a
    virtual void setTextAlignment(glitch::gui::EGUI_ALIGNMENT, glitch::gui::EGUI_ALIGNMENT); // slot +0x98 0x2f74d8

    CGUIComboBox(glitch::gui::IGUIEnvironment *, glitch::gui::IGUIElement *, int, glitch::core::recti); // 0x2f7914
    void openCloseMenu(); // 0x2f7552
    void sendSelectionChangedEvent(); // only inlined in the original

    glitch::gui::IGUIButton *m_unk_BC; // +0xBC
    glitch::gui::IGUIStaticText *m_cguiStaticText; // +0xC0
    glitch::gui::IGUIListBox *m_cguiListBox; // +0xC4
    std::vector<glitch::core::stringw, glitch::core::SAllocator<glitch::core::stringw> > m_unk_C8; // +0xC8
    int m_selected; // +0xD4
    bool m_unk_D8; // +0xD8
    glitch::gui::IGUIElement *m_iguiElement; // +0xDC
    glitch::gui::EGUI_ALIGNMENT m_hTextAlign; // +0xE0
    glitch::gui::EGUI_ALIGNMENT m_vTextAlign; // +0xE4
};
}}
SIZE_IS(glitch::gui::CGUIComboBox, 0xF4);
AT(glitch::gui::CGUIComboBox, m_cguiStaticText, 0xC0);
AT(glitch::gui::CGUIComboBox, m_unk_D8, 0xD8);
AT(glitch::gui::CGUIComboBox, m_vTextAlign, 0xE4);
