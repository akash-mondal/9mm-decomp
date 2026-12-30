#include "glitch/gui/CGUIImage.h"
#include "functions.h"
#include "globals.h"
#include "glitch/video/SColor.h"

bool glitch::gui::CGUIImage::isAlphaChannelUsed() const
{
    return m_useAlphaChannel;
}

void glitch::gui::CGUIImage::setScaleImage(bool value)
{
    m_scaleImage = value;
}

bool glitch::gui::CGUIImage::isImageScaled() const
{
    return m_scaleImage;
}

void glitch::gui::CGUIImage::setUseAlphaChannel(bool value)
{
    m_useAlphaChannel = value;
}

void glitch::gui::CGUIImage::setColor(glitch::video::SColor value)
{
    memcpy(&m_unk_BC.c, &value.c, 4);
}

glitch::gui::CGUIImage::~CGUIImage()
{
}
