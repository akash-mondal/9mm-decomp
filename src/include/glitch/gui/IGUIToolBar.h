#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/gui/IGUIElement.h"

namespace glitch { namespace gui {
// size about 0xCC (never allocated alone)
struct IGUIToolBar : glitch::gui::IGUIElement {
    virtual ~IGUIToolBar(); // slot +0x00 0x319e4a
    virtual glitch::gui::CGUIButton *addButton(int, const wchar_t *, const wchar_t *, const boost::intrusive_ptr<glitch::video::ITexture> &, const boost::intrusive_ptr<glitch::video::ITexture> &, bool, bool) = 0; // slot +0x7C

    IGUIToolBar(glitch::gui::IGUIEnvironment *, glitch::gui::IGUIElement *, int, glitch::core::recti); // 0x319ccc
};
}}
SIZE_IS(glitch::gui::IGUIToolBar, 0xCC); // estimated
