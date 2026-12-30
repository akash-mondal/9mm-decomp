#include "glitch/gui/IGUIElement.h"
#include "functions.h"
#include "globals.h"

void glitch::gui::IGUIElement::setID(int value)
{
    m_id = value;
}

void glitch::gui::IGUIElement::setEnabled(bool value)
{
    m_enabled = value;
}

bool glitch::gui::IGUIElement::isEnabled() const
{
    return m_enabled;
}

void glitch::gui::IGUIElement::setVisible(bool value)
{
    m_visible = value;
}

bool glitch::gui::IGUIElement::isVisible() const
{
    return m_visible;
}

void glitch::gui::IGUIElement::setAlignment(glitch::gui::EGUI_ALIGNMENT eGUI_ALIGNMENT, glitch::gui::EGUI_ALIGNMENT eGUI_ALIGNMENT2, glitch::gui::EGUI_ALIGNMENT eGUI_ALIGNMENT3, glitch::gui::EGUI_ALIGNMENT eGUI_ALIGNMENT4)
{
    m_leftAlign = eGUI_ALIGNMENT;
    m_rightAlign = eGUI_ALIGNMENT2;
    m_topAlign = eGUI_ALIGNMENT3;
    m_bottomAlign = eGUI_ALIGNMENT4;
    glitch::gui::IGUIElement *guiElement = m_iguiElement;
    if (guiElement) {
        float amount = static_cast<float>(guiElement->m_unk_24.m_unk_C - guiElement->m_unk_24.m_unk_4);
        float amount2 = static_cast<float>(guiElement->m_unk_24.m_unk_8 - guiElement->m_unk_24.m_unk_0);
        if (m_leftAlign == 3) {
            m_unk_64.m_unk_0 = static_cast<float>(m_rect.m_unk_0) / amount2;
        }
        if (m_rightAlign == 3) {
            m_unk_64.m_unk_8 = static_cast<float>(m_rect.m_unk_8) / amount2;
        }
        if (m_topAlign == 3) {
            m_unk_64.m_unk_4 = static_cast<float>(m_rect.m_unk_4) / amount;
        }
        if (m_bottomAlign == 3) {
            m_unk_64.m_unk_C = static_cast<float>(m_rect.m_unk_C) / amount;
        }
    }
}
