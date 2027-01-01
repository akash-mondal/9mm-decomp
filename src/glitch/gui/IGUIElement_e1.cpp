#include "glitch/gui/IGUIElement.h"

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
        float amount = static_cast<float>(guiElement->m_unk_24.LowerRightCorner.Y - guiElement->m_unk_24.UpperLeftCorner.Y);
        float amount2 = static_cast<float>(guiElement->m_unk_24.LowerRightCorner.X - guiElement->m_unk_24.UpperLeftCorner.X);
        if (m_leftAlign == 3) {
            m_unk_64.UpperLeftCorner.X = static_cast<float>(m_rect.UpperLeftCorner.X) / amount2;
        }
        if (m_rightAlign == 3) {
            m_unk_64.LowerRightCorner.X = static_cast<float>(m_rect.LowerRightCorner.X) / amount2;
        }
        if (m_topAlign == 3) {
            m_unk_64.UpperLeftCorner.Y = static_cast<float>(m_rect.UpperLeftCorner.Y) / amount;
        }
        if (m_bottomAlign == 3) {
            m_unk_64.LowerRightCorner.Y = static_cast<float>(m_rect.LowerRightCorner.Y) / amount;
        }
    }
}
