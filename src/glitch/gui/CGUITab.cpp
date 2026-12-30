#include "glitch/gui/CGUITab.h"
#include "functions.h"
#include "globals.h"

bool glitch::gui::CGUITab::isDrawingBackground() const
{
    return m_drawBackground;
}

void glitch::gui::CGUITab::setDrawBackground(bool value)
{
    m_drawBackground = value;
}

void glitch::gui::CGUITab::setNumber(int value)
{
    m_unk_BC = value;
}

int glitch::gui::CGUITab::getNumber() const
{
    return m_unk_BC;
}
