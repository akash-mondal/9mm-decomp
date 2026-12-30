#include "glitch/IDevice.h"
#include "glitch/video/CVideoModeList.h"
#include "functions.h"
#include "globals.h"
#include "glitch/IEventReceiver.h"
#include "glitch/gui/CGUIEnvironment.h"
#include "glitch/CIrrFactory.h"
#include "glitch/IOSOperator.h"
#include "glitch/gui/ICursorControl.h"
#include "glitch/io/IFileSystem.h"
#include "glitch/video/C2DDriver.h"
#include "glitch/video/CNullDriver.h"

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

void glitch::IDevice::createGUIAndScene()
{
    if (m_nullDriver) {
        glitch::video::C2DDriver *c2DDriver = new glitch::video::C2DDriver(m_nullDriver);
        m_c2DDriver = c2DDriver;
    }
    glitch::CIrrFactory *irrFactory = glitch::CIrrFactory::getInstance();
    glitch::IOSOperator *osOperator = m_osOperator;
    glitch::video::CNullDriver *nullDriver = m_nullDriver;
    m_cguiEnvironment = irrFactory->createGUIEnvironment(*reinterpret_cast<boost::intrusive_ptr<glitch::io::IFileSystem> *>(&m_fileSystem), nullDriver, osOperator);
    glitch::CIrrFactory *irrFactory2 = glitch::CIrrFactory::getInstance();
    glitch::gui::CGUIEnvironment *guiEnvironment = m_cguiEnvironment;
    glitch::gui::ICursorControl *cursorControl = m_cursorControl;
    nullDriver = m_nullDriver;
    m_unk_1C = irrFactory2->createSceneManager(nullDriver, *reinterpret_cast<boost::intrusive_ptr<glitch::io::IFileSystem> *>(&m_fileSystem), cursorControl, guiEnvironment);
    setEventReceiver(m_userReceiver);
}
