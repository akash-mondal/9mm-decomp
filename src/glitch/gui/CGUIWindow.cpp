#include "glitch/gui/CGUIWindow.h"
#include "glitch/gui/CGUIButton.h"
#include "functions.h"
#include "globals.h"
#include "glitch/gui/IGUIElement.h"

glitch::gui::CGUIButton *glitch::gui::CGUIWindow::getMaximizeButton() const
{
    return m_maximizeButton;
}

glitch::gui::CGUIButton *glitch::gui::CGUIWindow::getMinimizeButton() const
{
    return m_minimizeButton;
}

glitch::gui::CGUIButton *glitch::gui::CGUIWindow::getCloseButton() const
{
    return m_closeButton;
}

void glitch::gui::CGUIWindow::updateAbsolutePosition()
{
    glitch::gui::IGUIElement::updateAbsolutePosition();
}
