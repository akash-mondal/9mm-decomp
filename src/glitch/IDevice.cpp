#include "glitch/IDevice.h"
#include "glitch/video/CVideoModeList.h"
#include "functions.h"
#include "globals.h"
#include "glitch/IEventReceiver.h"
#include "glitch/gui/CGUIEnvironment.h"

bool glitch::IDevice::isExitRequested()
{
    return 0;
}

int glitch::IDevice::getColorFormat() const
{
    return 5;
}

glitch::video::CVideoModeList &glitch::IDevice::getVideoModeList()
{
    return m_videoModeList;
}

bool glitch::IDevice::isFullscreen() const
{
    return m_creationParameters.m_unk_E;
}

void glitch::IDevice::setScreenCapture(bool value)
{
}

void glitch::IDevice::setEventReceiver(glitch::IEventReceiver *value)
{
    m_userReceiver = value;
    if (m_logger) {
        m_logger->setReceiver(value);
    }
    glitch::gui::CGUIEnvironment *guiEnvironment = m_cguiEnvironment;
    if (guiEnvironment) {
        guiEnvironment->setUserEventReceiver(value);
    }
}
