#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/gui/CGUITab.h"
#include "glitch/gui/IGUITabControl.h"

namespace glitch { namespace gui {
// size 0xF8
struct CGUITabControl : glitch::gui::IGUITabControl {
    virtual ~CGUITabControl(); // slot +0x00 0x314b8e
    virtual bool onEvent(const glitch::SEvent &); // slot +0x08 0x3149ae
    virtual void updateAbsolutePosition(); // slot +0x0C 0x313680
    virtual void removeChild(glitch::gui::IGUIElement *); // slot +0x18 0x313838
    virtual void draw(); // slot +0x20 0x313a16
    virtual void serializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions *) const; // slot +0x74 0x3145fe
    virtual void deserializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions *); // slot +0x78 0x3147c2
    virtual glitch::gui::IGUITab *addTab(const wchar_t *, int = -1); // slot +0x7C 0x314472
    virtual int getTabCount() const; // slot +0x80 0x3136ca
    virtual glitch::gui::IGUITab *getTab(int) const; // slot +0x84 0x3136a0
    virtual bool setActiveTab(int); // slot +0x88 0x31395a
    virtual bool setActiveTab(glitch::gui::IGUIElement *); // slot +0x8C 0x313910
    virtual int getActiveTab() const; // slot +0x90 0x313672
    virtual void setTabHeight(int); // slot +0x94 0x313428
    virtual int getTabHeight() const; // slot +0x98 0x313330
    virtual void setTabVerticalAlignment(glitch::gui::EGUI_ALIGNMENT); // slot +0x9C 0x3134a0
    virtual glitch::gui::EGUI_ALIGNMENT getTabVerticalAlignment() const; // slot +0xA0 0x313664
    virtual void setTabExtraWidth(int); // slot +0xA4 0x313408
    virtual int getTabExtraWidth() const; // slot +0xA8 0x31333e
    virtual void addTab(glitch::gui::CGUITab *); // slot +0xAC 0x3136e2

    CGUITabControl(glitch::gui::IGUIEnvironment *, glitch::gui::IGUIElement *, const glitch::core::recti &, bool = true, bool = true, int = -1); // 0x313fc2
    bool needScrollControl(int = 0, bool = false); // 0x3130f8
    bool selectTab(glitch::core::position2d<int>); // 0x3131f4
    void recalculateScrollBar(); // 0x31334c
    void scrollRight(); // 0x313450
    void scrollLeft(); // only inlined in the original

    std::vector<glitch::gui::CGUITab *, glitch::core::SAllocator<glitch::gui::CGUITab *> > m_unk_BC; // +0xBC
    int m_activeTab; // +0xC8
    bool m_border; // +0xCC
    bool m_fillBackground; // +0xCD
    bool m_unk_CE; // +0xCE
    int m_tabHeight; // +0xD0
    glitch::gui::EGUI_ALIGNMENT m_tabVerticalAlignment; // +0xD4
    glitch::gui::IGUIButton *m_unk_D8; // +0xD8
    glitch::gui::IGUIButton *m_unk_DC; // +0xDC
    int m_unk_E0; // +0xE0
    int m_unk_E4; // +0xE4
    int m_tabExtraWidth; // +0xE8
};
}}
SIZE_IS(glitch::gui::CGUITabControl, 0xF8);
AT(glitch::gui::CGUITabControl, m_tabHeight, 0xD0);
AT(glitch::gui::CGUITabControl, m_tabExtraWidth, 0xE8);
