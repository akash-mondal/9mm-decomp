#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/gui/IGUIElement.h"

namespace glitch { namespace gui {
// size about 0xC8 (never allocated alone)
struct IGUIToolBar : glitch::gui::IGUIElement {
    HEADER_INLINE virtual ~IGUIToolBar(); // slot +0x00 0x319e4a
    virtual glitch::gui::IGUIButton *addButton(int = -1, const wchar_t * = 0, const wchar_t * = 0, const boost::intrusive_ptr<glitch::video::ITexture> & = 0, const boost::intrusive_ptr<glitch::video::ITexture> & = 0, bool = false, bool = false) = 0; // slot +0x7C

    HEADER_INLINE IGUIToolBar(glitch::gui::IGUIEnvironment *, glitch::gui::IGUIElement *, int, glitch::core::recti); // 0x319ccc
};
}}
SIZE_IS(glitch::gui::IGUIToolBar, 0xC8); // estimated
