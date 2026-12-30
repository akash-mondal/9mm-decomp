#include "glitch/gui/CGUIWindow.h"
#include "glitch/gui/CGUIButton.h"
#include "functions.h"
#include "globals.h"

glitch::gui::CGUIButton *glitch::gui::CGUIWindow::getMaximizeButton() const
{
    return m_maximizeButton;
}
