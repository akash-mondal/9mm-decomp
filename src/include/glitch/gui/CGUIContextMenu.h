#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/gui/IGUIContextMenu.h"
#include "glitch/core/dimension2d.h"

namespace glitch { namespace gui {
// size 0xF0
struct CGUIContextMenu : glitch::gui::IGUIContextMenu {
    struct SItem;
    // size about 0x1C (never allocated alone)
    struct SItem {

        glitch::core::stringw m_unk_0; // +0x0
        bool m_unk_4; // +0x4
        bool m_unk_5; // +0x5
        bool m_checked; // +0x6
        glitch::core::dimension2d<int> m_unk_8; // +0x8
        int m_unk_10; // +0x10
        glitch::gui::CGUIContextMenu *m_cguiContextMenu; // +0x14
        int m_unk_18; // +0x18
    };
    virtual ~CGUIContextMenu(); // slot +0x00 0x2fa1ec
    virtual bool onEvent(const glitch::SEvent &); // slot +0x08 0x2f9c7e
    virtual void draw(); // slot +0x20 0x2f961c
    virtual void setVisible(bool); // slot +0x30 0x2f958e
    virtual void serializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions *) const; // slot +0x74 0x2f9e2e
    virtual void deserializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions *); // slot +0x78 0x2fa55c
    virtual unsigned int getItemCount() const; // slot +0x7C 0x2f8ec4
    virtual unsigned int addItem(const wchar_t *, int, bool, bool, bool); // slot +0x80 0x2fa41c
    virtual void addSeparator(); // slot +0x84 0x2f898a
    virtual const wchar_t *getItemText(unsigned int) const; // slot +0x88 0x2f9298
    virtual void setItemText(unsigned int, const wchar_t *); // slot +0x8C 0x2f9c20
    virtual bool isItemEnabled(unsigned int) const; // slot +0x90 0x2f90bc
    virtual void setItemEnabled(unsigned int, bool); // slot +0x94 0x2f9056
    virtual void setItemChecked(unsigned int, bool); // slot +0x98 0x2f9024
    virtual bool isItemChecked(unsigned int) const; // slot +0x9C 0x2f9088
    virtual void removeItem(unsigned int); // slot +0xA0 0x2fa398
    virtual void removeAllItems(); // slot +0xA4 0x2fa850
    virtual int getSelectedItem() const; // slot +0xA8 0x2f8ce6
    virtual int getItemCommandId(unsigned int) const; // slot +0xAC 0x2f8e5a
    virtual void setItemCommandId(unsigned int, int); // slot +0xB0 0x2f8e2a
    virtual glitch::gui::IGUIContextMenu *getSubMenu(unsigned int) const; // slot +0xB4 0x2f8e90
    virtual void setSubMenu(unsigned int, glitch::gui::CGUIContextMenu *); // slot +0xB8 0x2f92ca
    virtual void recalculateSize(); // slot +0xBC 0x2f89c8
    virtual bool highlight(const glitch::core::position2d<int> &, bool); // slot +0xC0 0x2f939a
    virtual unsigned int sendClick(const glitch::core::position2d<int> &); // slot +0xC4 0x2f8ee2
    virtual glitch::core::recti getHRect(const glitch::gui::CGUIContextMenu::SItem &, const glitch::core::recti &) const; // slot +0xC8 0x2f9254
    virtual glitch::core::recti getRect(const glitch::gui::CGUIContextMenu::SItem &, const glitch::core::recti &) const; // slot +0xCC 0x2f920e

    CGUIContextMenu(glitch::gui::IGUIEnvironment *, glitch::gui::IGUIElement *, int, glitch::core::recti, bool = true, bool = true); // 0x2f8ba0
    void setEventParent(glitch::gui::IGUIElement *); // 0x2f8cf4
    void closeAllSubMenus(); // 0x2f8d5c
    bool hasOpenSubMenu() const; // 0x2f8dbe

    int m_unk_BC; // +0xBC
    std::vector<glitch::gui::CGUIContextMenu::SItem, glitch::core::SAllocator<glitch::gui::CGUIContextMenu::SItem> > m_unk_C0; // +0xC0
    glitch::core::position2d<int> m_position; // +0xCC
    unsigned int m_unk_D4; // +0xD4
    glitch::gui::IGUIElement *m_iguiElement; // +0xD8
    bool m_unk_DC; // +0xDC
    glitch::gui::IGUIFont *m_referenceCounted; // +0xE0
};
}}
SIZE_IS(glitch::gui::CGUIContextMenu, 0xF0);
AT(glitch::gui::CGUIContextMenu, m_unk_C0, 0xC0);
AT(glitch::gui::CGUIContextMenu, m_unk_D4, 0xD4);
AT(glitch::gui::CGUIContextMenu, m_referenceCounted, 0xE0);
SIZE_IS(glitch::gui::CGUIContextMenu::SItem, 0x1C); // estimated
AT(glitch::gui::CGUIContextMenu::SItem, m_unk_0, 0x0);
AT(glitch::gui::CGUIContextMenu::SItem, m_unk_18, 0x18);
