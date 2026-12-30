#include "glitch/gui/CGUIFont.h"
#include "functions.h"
#include "globals.h"
#include "glitch/video/SColor.h"

void glitch::gui::CGUIFont::setTracking(int value)
{
}

bool glitch::gui::CGUIFont::getTracking() const
{
    return 0;
}

glitch::gui::EGUI_FONT_TYPE glitch::gui::CGUIFont::getType() const
{
    return EGFT_BITMAP;
}

void glitch::gui::CGUIFont::setBorder(unsigned int value, glitch::video::SColor color)
{
}
