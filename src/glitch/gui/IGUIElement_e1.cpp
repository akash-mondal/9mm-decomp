#include "glitch/gui/IGUIElement.h"
#include "functions.h"
#include "globals.h"

bool glitch::gui::IGUIElement::isEnabled() const
{
    return m_enabled;
}

void glitch::gui::IGUIElement::setSubElement(bool value)
{
    m_isSubElement = value;
}

bool glitch::gui::IGUIElement::isVisible() const
{
    return m_visible;
}
