#include "glitch/gui/CGUIButton.h"
#include "functions.h"
#include "globals.h"

bool glitch::gui::CGUIButton::isAlphaChannelUsed() const
{
    return m_unk_BE;
}

void glitch::gui::CGUIButton::setUseAlphaChannel(bool value)
{
    m_unk_BE = value;
}

void glitch::gui::CGUIButton::setDrawBorder(bool value)
{
    m_unk_BF = value;
}

bool glitch::gui::CGUIButton::isDrawingBorder() const
{
    return m_unk_BF;
}
