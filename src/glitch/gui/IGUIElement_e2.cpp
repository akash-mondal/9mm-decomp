#define OWNS_IGUIELEMENT
#include "glitch/gui/IGUIElement.h"
#include "functions.h"
#include "globals.h"
#include "glitch/core/SAllocator.h"
#include "glitch/SEvent.h"

char *glitch::gui::IGUIElement::getName() const
{
    return const_cast<char *>(m_name.c_str());
}

const std::list<glitch::gui::IGUIElement *, glitch::core::SAllocator<glitch::gui::IGUIElement *> > &glitch::gui::IGUIElement::getChildren() const
{
    return *&m_children;
}

bool glitch::gui::IGUIElement::onEvent(const glitch::SEvent &event)
{
    glitch::gui::IGUIElement *guiElement = m_iguiElement;
    if (!guiElement) {
        return 0;
    }
    return guiElement->onEvent(event);
}

void glitch::gui::IGUIElement::setName(const char *value)
{
    m_name = value;
}

void glitch::gui::IGUIElement::setToolTipText(const wchar_t *value)
{
    m_toolTipText = value;
}

void glitch::gui::IGUIElement::setText(const wchar_t *value)
{
    m_text = value;
}

const wchar_t *glitch::gui::IGUIElement::getText() const
{
    return m_text.c_str();
}
