#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/position2d.h"
#include "glitch/video/SColor.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/gui/IGUIColorSelectDialog.h"

namespace glitch { namespace gui {
// size 0xF4
struct CGUIColorSelectDialog : glitch::gui::IGUIColorSelectDialog {
    struct SBatteryItem;
    // size about 0x8 (never allocated alone)
    struct SBatteryItem {

        float m_unk_0; // +0x0
        float m_unk_4; // +0x4
        glitch::gui::IGUIEditBox *m_edit; // +0x8
        glitch::gui::IGUIScrollBar *m_scrollbar; // +0xC
    };
    virtual ~CGUIColorSelectDialog(); // slot +0x00 0x2f6bd2
    virtual bool onEvent(const glitch::SEvent &); // slot +0x08 0x2f6cf4
    virtual void draw(); // slot +0x20 0x2f5c2c

    CGUIColorSelectDialog(const wchar_t *, glitch::gui::IGUIEnvironment *, glitch::gui::IGUIElement *, int); // 0x2f6154
    void buildColorRing(const glitch::core::dimension2di &, int, glitch::video::SColor); // 0x2f5d70
    void sendSelectedEvent(); // only inlined in the original
    void sendCancelEvent(); // only inlined in the original

    glitch::core::position2d<int> DragStart; // +0xBC
    bool m_unk_C4; // +0xC4
    glitch::gui::CGUIButton *m_unk_C8; // +0xC8
    glitch::gui::CGUIButton *m_unk_CC; // +0xCC
    glitch::gui::CGUIButton *m_unk_D0; // +0xD0
    std::vector<glitch::gui::CGUIColorSelectDialog::SBatteryItem, glitch::core::SAllocator<glitch::gui::CGUIColorSelectDialog::SBatteryItem> > m_unk_D4; // +0xD4
    glitch::gui::CGUIImage *m_cguiImage; // +0xE0
    boost::intrusive_ptr<glitch::video::ITexture> m_unk_E4; // +0xE4
};
}}
SIZE_IS(glitch::gui::CGUIColorSelectDialog, 0xF4);
AT(glitch::gui::CGUIColorSelectDialog, m_unk_D0, 0xD0);
AT(glitch::gui::CGUIColorSelectDialog, m_unk_E4, 0xE4);
SIZE_IS(glitch::gui::CGUIColorSelectDialog::SBatteryItem, 0x10); // estimated
AT(glitch::gui::CGUIColorSelectDialog::SBatteryItem, m_unk_0, 0x0);
AT(glitch::gui::CGUIColorSelectDialog::SBatteryItem, m_unk_4, 0x4);
