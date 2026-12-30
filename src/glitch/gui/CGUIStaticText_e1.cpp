#include "glitch/gui/CGUIStaticText.h"
#include "glitch/gui/IGUIFont.h"
#include "functions.h"
#include "globals.h"
#include "glitch/video/SColor.h"

void glitch::gui::CGUIStaticText::enableOverrideColor(bool enabled)
{
    m_isOverrideColorEnabled = enabled;
}

void glitch::gui::CGUIStaticText::setTextAlignment(glitch::gui::EGUI_ALIGNMENT eGUI_ALIGNMENT, glitch::gui::EGUI_ALIGNMENT eGUI_ALIGNMENT2)
{
    m_hTextAlign = eGUI_ALIGNMENT;
    m_vTextAlign = eGUI_ALIGNMENT2;
}

void glitch::gui::CGUIStaticText::setDrawBorder(bool value)
{
    m_drawBorder = value;
}

glitch::gui::IGUIFont *glitch::gui::CGUIStaticText::getOverrideFont() const
{
    return m_overrideFont;
}

void glitch::gui::CGUIStaticText::setDrawBackground(bool value)
{
    m_drawBackground = value;
}

bool glitch::gui::CGUIStaticText::isWordWrapEnabled() const
{
    return m_isWordWrapEnabled;
}

const glitch::video::SColor &glitch::gui::CGUIStaticText::getOverrideColor() const
{
    return m_overrideColor;
}

bool glitch::gui::CGUIStaticText::isOverrideColorEnabled() const
{
    return m_isOverrideColorEnabled;
}

void glitch::gui::CGUIStaticText::setBackgroundColor(glitch::video::SColor value)
{
    memcpy(&m_unk_DB.c, &value.c, 4);
    m_drawBackground = 1;
}

void glitch::gui::CGUIStaticText::setOverrideColor(glitch::video::SColor value)
{
    memcpy(&m_overrideColor.c, &value.c, 4);
    m_isOverrideColorEnabled = 1;
}
