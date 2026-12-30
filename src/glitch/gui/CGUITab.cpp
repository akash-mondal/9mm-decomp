#include "glitch/gui/CGUITab.h"
#include "functions.h"
#include "globals.h"
#include "glitch/video/SColor.h"
#include "glitch/gui/IGUIElement.h"
#include "glitch/gui/IGUISkin.h"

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

void glitch::gui::CGUITab::setTextColor(glitch::video::SColor value)
{
    memcpy(&m_textColor.c, &value.c, 4);
}

void glitch::gui::CGUITab::setBackgroundColor(glitch::video::SColor value)
{
    memcpy(&m_backgroundColor.c, &value.c, 4);
}

glitch::gui::CGUITab::~CGUITab()
{
}

void glitch::gui::CGUITab::draw()
{
    if (m_visible) {
        glitch::gui::IGUISkin *guiSkin = m_cguiEnvironment->getSkin();
        if (guiSkin != 0 && m_drawBackground) {
            guiSkin->draw2DRectangle(this, m_backgroundColor, m_unk_24, &m_unk_34);
        }
        glitch::gui::IGUIElement::draw();
    }
}
