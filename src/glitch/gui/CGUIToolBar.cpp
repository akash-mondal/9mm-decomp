#include "glitch/gui/CGUIToolBar.h"
#include "glitch/gui/IGUIElement.h"
#include "functions.h"
#include "globals.h"

void glitch::gui::CGUIToolBar::updateAbsolutePosition()
{
    if (m_iguiElement) {
        m_rect.m_unk_0 = 0;
        m_rect.m_unk_8 = m_iguiElement->m_unk_24.m_unk_8 - m_iguiElement->m_unk_24.m_unk_0;
    }
    glitch::gui::IGUIElement::updateAbsolutePosition();
}
