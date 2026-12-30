#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/gui/IGUIInOutFader.h"
#include "glitch/video/SColor.h"

namespace glitch { namespace gui {
// size 0xE4
struct CGUIInOutFader : glitch::gui::IGUIInOutFader {
    enum EFadeAction { EFA_NOTHING = 0, EFA_FADE_IN = 1, EFA_FADE_OUT = 2 };
    HEADER_INLINE virtual ~CGUIInOutFader(); // slot +0x00 0x307b6c
    virtual void draw(); // slot +0x20 0x307622
    virtual void serializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions *) const; // slot +0x74 0x307746
    virtual void deserializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions *); // slot +0x78 0x3077ca
    virtual glitch::video::SColor getColor() const; // slot +0x7C 0x3074e2
    virtual void setColor(glitch::video::SColor); // slot +0x80 0x3074f0
    virtual void setColor(glitch::video::SColor, glitch::video::SColor); // slot +0x84 0x307526
    virtual void fadeIn(unsigned int); // slot +0x88 0x3075b8
    virtual void fadeOut(unsigned int); // slot +0x8C 0x30756a
    virtual bool isReady() const; // slot +0x90 0x307606

    CGUIInOutFader(glitch::gui::IGUIEnvironment *, glitch::gui::IGUIElement *, int, glitch::core::recti); // 0x30782a

    unsigned int m_unk_BC; // +0xBC
    unsigned int m_unk_C0; // +0xC0
    glitch::gui::CGUIInOutFader::EFadeAction m_unk_C4; // +0xC4
    glitch::video::SColor m_unk_C8[2]; // +0xC8
    glitch::video::SColor m_fullColor; // +0xD0
    glitch::video::SColor m_transColor; // +0xD4
};
}}
SIZE_IS(glitch::gui::CGUIInOutFader, 0xE4);
AT(glitch::gui::CGUIInOutFader, m_unk_C0, 0xC0);
AT(glitch::gui::CGUIInOutFader, m_transColor, 0xD4);
