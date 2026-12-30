#include "glitch/gui/CGUIModalScreen.h"
#include "glitch/io/IAttributes.h"
#include "glitch/io/SAttributeReadWriteOptions.h"
#include "functions.h"
#include "globals.h"
#include "glitch/gui/IGUIElement.h"

void glitch::gui::CGUIModalScreen::serializeAttributes(glitch::io::IAttributes *attributes, glitch::io::SAttributeReadWriteOptions *attributeReadWriteOptions) const
{
}

void glitch::gui::CGUIModalScreen::deserializeAttributes(glitch::io::IAttributes *attributes, glitch::io::SAttributeReadWriteOptions *attributeReadWriteOptions)
{
}

void glitch::gui::CGUIModalScreen::updateAbsolutePosition()
{
    glitch::gui::IGUIElement *guiElement = m_iguiElement;
    if (guiElement) {
        int number = guiElement->m_unk_24.m_unk_0;
        int number2 = guiElement->m_unk_24.m_unk_4;
        int number3 = guiElement->m_unk_24.m_unk_8;
        int number4 = guiElement->m_unk_24.m_unk_C;
        m_unk_14.m_unk_0 = 0;
        m_unk_14.m_unk_4 = 0;
        m_unk_14.m_unk_8 = number3 - number;
        m_unk_14.m_unk_C = number4 - number2;
    }
    glitch::gui::IGUIElement::updateAbsolutePosition();
}

void glitch::gui::CGUIModalScreen::addChild(glitch::gui::IGUIElement *guiElement)
{
    glitch::gui::IGUIElement::addChild(guiElement);
    m_cguiEnvironment->setFocus(guiElement);
}
