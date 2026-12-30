#include "glitch/gui/CGUIEnvironment.h"
#include "glitch/gui/IGUIElement.h"
#include "glitch/IEventReceiver.h"
#include "functions.h"
#include "globals.h"
#include "glitch/io/IReadFile.h"
#include "glitch/video/IVideoDriver.h"
#include "glitch/IOSOperator.h"
#include "glitch/gui/IGUISkin.h"

void glitch::gui::CGUIEnvironment::setUserEventReceiver(glitch::IEventReceiver *value)
{
    m_userEventReceiver = value;
}

glitch::gui::IGUIElement *glitch::gui::CGUIEnvironment::getFocus() const
{
    return m_focus;
}

bool glitch::gui::CGUIEnvironment::getTTFont(glitch::io::IReadFile *readFile, unsigned int value)
{
    return 0;
}

bool glitch::gui::CGUIEnvironment::hasFocus(glitch::gui::IGUIElement *guiElement) const
{
    return m_focus == guiElement;
}

bool glitch::gui::CGUIEnvironment::removeTTFontFace(const char *text)
{
    return 1;
}

bool glitch::gui::CGUIEnvironment::getTTFont(const char *text, unsigned int value)
{
    return 0;
}

glitch::video::IVideoDriver *glitch::gui::CGUIEnvironment::getVideoDriver() const
{
    return m_videoDriver;
}

glitch::gui::IGUISkin *glitch::gui::CGUIEnvironment::getSkin() const
{
    return m_skin;
}

glitch::IOSOperator *glitch::gui::CGUIEnvironment::getOSOperator() const
{
    return m_osOperator;
}
