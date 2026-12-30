#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/gui/IGUIToolBar.h"

namespace glitch { namespace gui {
// size 0xCC
struct CGUIToolBar : glitch::gui::IGUIToolBar {
    HEADER_INLINE virtual ~CGUIToolBar(); // slot +0x00 0x319f26
    virtual bool onEvent(const glitch::SEvent &); // slot +0x08 0x319c6a
    virtual void updateAbsolutePosition(); // slot +0x0C 0x319994
    virtual void draw(); // slot +0x20 0x31992c
    virtual glitch::gui::IGUIButton *addButton(int = -1, const wchar_t * = 0, const wchar_t * = 0, const boost::intrusive_ptr<glitch::video::ITexture> & = 0, const boost::intrusive_ptr<glitch::video::ITexture> & = 0, bool = false, bool = false); // slot +0x7C 0x3199be

    CGUIToolBar(glitch::gui::IGUIEnvironment *, glitch::gui::IGUIElement *, int, glitch::core::recti); // 0x319afa

    int m_unk_BC; // +0xBC
};
}}
SIZE_IS(glitch::gui::CGUIToolBar, 0xCC);
