#include "glitch/gui/CGUIImage.h"
#include "functions.h"
#include "globals.h"

bool glitch::gui::CGUIImage::isAlphaChannelUsed() const
{
    return m_useAlphaChannel;
}

void glitch::gui::CGUIImage::setScaleImage(bool value)
{
    m_scaleImage = value;
}
