#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/IEventReceiver.h"
#include "glitch/core/rect.h"
#include "glitch/io/IAttributeExchangingObject.h"

namespace glitch { namespace gui {
// size about 0xC8 (never allocated alone)
struct IGUIElement : glitch::IEventReceiver, virtual glitch::io::IAttributeExchangingObject {
    HEADER_INLINE virtual ~IGUIElement(); // slot +0x00 0x30324e
    HEADER_INLINE virtual bool onEvent(const glitch::SEvent &); // slot +0x08 0x301eca
    HEADER_INLINE virtual void updateAbsolutePosition(); // slot +0x0C 0x302534
    HEADER_INLINE virtual bool isPointInside(const glitch::core::position2d<int> &) const; // slot +0x10 0x3020a6
    HEADER_INLINE virtual void addChild(glitch::gui::IGUIElement *); // slot +0x14 0x3023e2
    HEADER_INLINE virtual void removeChild(glitch::gui::IGUIElement *); // slot +0x18 0x3024e4
    HEADER_INLINE virtual void remove(); // slot +0x1C 0x301dda
    HEADER_INLINE virtual void draw(); // slot +0x20 0x3024b0
    HEADER_INLINE virtual void OnPostRender(unsigned int); // slot +0x24 0x301df8
    HEADER_INLINE virtual void move(glitch::core::position2d<int>); // slot +0x28 0x30286a
    HEADER_INLINE virtual bool isVisible() const; // slot +0x2C 0x301e36
    HEADER_INLINE virtual void setVisible(bool); // slot +0x30 0x301e46
    HEADER_INLINE virtual bool isSubElement() const; // slot +0x34 0x301e58
    HEADER_INLINE virtual void setSubElement(bool); // slot +0x38 0x301e68
    HEADER_INLINE virtual bool isEnabled() const; // slot +0x3C 0x301e7a
    HEADER_INLINE virtual void setEnabled(bool); // slot +0x40 0x301e8a
    HEADER_INLINE virtual void setText(const wchar_t *); // slot +0x44 0x3030b0
    HEADER_INLINE virtual const wchar_t *getText() const; // slot +0x48 0x3020d2
    HEADER_INLINE virtual void setToolTipText(const wchar_t *); // slot +0x4C 0x3030c4
    HEADER_INLINE virtual const glitch::core::stringw &getToolTipText() const; // slot +0x50 0x301e9c
    HEADER_INLINE virtual int getID() const; // slot +0x54 0x301eaa
    HEADER_INLINE virtual void setID(int); // slot +0x58 0x301eb8
    HEADER_INLINE virtual char *getName() const; // slot +0x5C 0x30209a
    HEADER_INLINE virtual void setName(const char *); // slot +0x60 0x3030d8
    HEADER_INLINE virtual bool bringToFront(glitch::gui::IGUIElement *); // slot +0x64 0x302da4
    HEADER_INLINE virtual const std::list<glitch::gui::IGUIElement *, glitch::core::SAllocator<glitch::gui::IGUIElement *> > &getChildren() const; // slot +0x68 0x301ef0
    HEADER_INLINE virtual glitch::gui::IGUIElement *getElementFromId(int, bool = false) const; // slot +0x6C 0x30244e
    HEADER_INLINE virtual const char *getTypeName() const; // slot +0x70 0x302084
    HEADER_INLINE virtual void serializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions * = 0) const; // slot +0x74 0x302ac2
    HEADER_INLINE virtual void deserializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions * = 0); // slot +0x78 0x3037d2

    HEADER_INLINE IGUIElement(glitch::gui::EGUI_ELEMENT_TYPE, glitch::gui::IGUIEnvironment *, glitch::gui::IGUIElement *, int, glitch::core::recti); // 0x3019c8
    HEADER_INLINE void setTabOrder(int); // 0x2fe496
    HEADER_INLINE void removeAllChildren(); // 0x301be6
    HEADER_INLINE void setRelativePosition(const glitch::core::recti &); // 0x301c20
    HEADER_INLINE void setAlignment(glitch::gui::EGUI_ALIGNMENT, glitch::gui::EGUI_ALIGNMENT, glitch::gui::EGUI_ALIGNMENT, glitch::gui::EGUI_ALIGNMENT); // 0x301cc4
    HEADER_INLINE glitch::gui::IGUIElement *getElementFromPoint(const glitch::core::position2d<int> &); // 0x301d68
    HEADER_INLINE bool getNextElement(int, bool, bool, glitch::gui::IGUIElement *&, glitch::gui::IGUIElement *&, bool = false) const; // 0x301efc

    // inlined everywhere in the original (from Irrlicht 1.5)
    FORCE_INLINE glitch::gui::IGUIElement *getParent() const { return m_iguiElement; }
    FORCE_INLINE glitch::core::recti getRelativePosition() const { return m_unk_14; }
    FORCE_INLINE void setRelativePositionProportional(glitch::core::rect<float> &r)
    {
        if (!m_iguiElement)
            return;

        const core::dimension2di& d = m_iguiElement->getAbsolutePosition().getSize();

        m_rect = core::recti(
                core::floor32((float)d.Width * r.UpperLeftCorner.X),
                core::floor32((float)d.Height * r.UpperLeftCorner.Y),
                core::floor32((float)d.Width * r.LowerRightCorner.X),
                core::floor32((float)d.Height * r.LowerRightCorner.Y));

        m_unk_64 = r;

        updateAbsolutePosition();
        }
    FORCE_INLINE glitch::core::recti getAbsolutePosition() const { return m_unk_24; }
    FORCE_INLINE glitch::core::recti getAbsoluteClippingRect() const { return m_unk_34; }
    FORCE_INLINE void setNotClipped(bool noClip) { m_noClip = noClip; }
    FORCE_INLINE bool isNotClipped() const { return m_noClip; }
    FORCE_INLINE void setMaxSize(glitch::core::dimension2d<int> size) { m_maxSize = size; updateAbsolutePosition(); }
    FORCE_INLINE void setMinSize(glitch::core::dimension2d<int> size)
    {
        m_unk_7C = size;
        if (m_unk_7C.Width < 1)
            m_unk_7C.Width = 1;
        if (m_unk_7C.Height < 1)
            m_unk_7C.Height = 1;
        updateAbsolutePosition();
        }
    FORCE_INLINE void setTabStop(bool enable) { m_tabStop = enable; }
    FORCE_INLINE bool isTabStop() const { return m_tabStop; }
    FORCE_INLINE int getTabOrder() const { return m_tabOrder; }
    FORCE_INLINE void setTabGroup(bool isGroup) { m_tabGroup = isGroup; }
    FORCE_INLINE bool isTabGroup() const { return m_tabGroup; }
    FORCE_INLINE glitch::gui::IGUIElement *getTabGroup()
    {
        IGUIElement *ret=this;

        while (ret && !ret->isTabGroup())
            ret = ret->getParent();

        return ret;
        }
    FORCE_INLINE bool isMyChild(glitch::gui::IGUIElement *child) const
    {
        if (!child)
            return false;
        do
        {
            if (child->m_iguiElement)
            child = child->m_iguiElement;

        } while (child->m_iguiElement && child != this);

            return child == this;
        }
    FORCE_INLINE glitch::gui::EGUI_ELEMENT_TYPE getType() const { return m_unk_B8; }

    std::list<glitch::gui::IGUIElement *, glitch::core::SAllocator<glitch::gui::IGUIElement *> > m_children; // +0x4
    glitch::core::stringc m_name; // +0xC
    glitch::gui::IGUIElement *m_iguiElement; // +0x10
    glitch::core::recti m_unk_14; // +0x14
    glitch::core::recti m_unk_24; // +0x24
    glitch::core::recti m_unk_34; // +0x34
    glitch::core::recti m_rect; // +0x44
    glitch::core::recti m_unk_54; // +0x54
    glitch::core::rect<float> m_unk_64; // +0x64
    glitch::core::dimension2d<int> m_maxSize; // +0x74
    glitch::core::dimension2d<int> m_unk_7C; // +0x7C
    bool m_visible; // +0x84
    bool m_enabled; // +0x85
    bool m_isSubElement; // +0x86
    bool m_noClip; // +0x87
    bool m_ignoreAllClipping; // +0x88
    glitch::core::stringw m_text; // +0x8C
    glitch::core::stringw m_toolTipText; // +0x90
    int m_id; // +0x94
    bool m_tabStop; // +0x98
    int m_tabOrder; // +0x9C
    bool m_tabGroup; // +0xA0
    glitch::gui::EGUI_ALIGNMENT m_leftAlign; // +0xA4
    glitch::gui::EGUI_ALIGNMENT m_rightAlign; // +0xA8
    glitch::gui::EGUI_ALIGNMENT m_topAlign; // +0xAC
    glitch::gui::EGUI_ALIGNMENT m_bottomAlign; // +0xB0
    glitch::gui::IGUIEnvironment *m_cguiEnvironment; // +0xB4
    glitch::gui::EGUI_ELEMENT_TYPE m_unk_B8; // +0xB8
};
}}
#ifndef OWNS_IGUIELEMENT // IGUIElement_e2.cpp
#include "glitch/SEvent.h"
HEADER_INLINE bool glitch::gui::IGUIElement::onEvent(const glitch::SEvent &event) { return m_iguiElement ? m_iguiElement->onEvent(event) : false; }
HEADER_INLINE void glitch::gui::IGUIElement::setText(const wchar_t *text) { m_text = text; }
#endif
SIZE_IS(glitch::gui::IGUIElement, 0xC8); // estimated
AT(glitch::gui::IGUIElement, m_children, 0x4);
AT(glitch::gui::IGUIElement, m_visible, 0x84);
AT(glitch::gui::IGUIElement, m_unk_B8, 0xB8);
