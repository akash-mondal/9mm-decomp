// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "glitch/IDevice.h"
#include "glitch/CIrrFactory.h"
#include "glitch/CLogger.h"
#include "glitch/CTimer.h"
#include "glitch/IEventReceiver.h"
#include "glitch/IOSOperator.h"
#include "glitch/collada/CAnimationStreamingManager.h"
#include "glitch/collada/CResFileManager.h"
#include "glitch/gui/CGUIEnvironment.h"
#include "glitch/gui/ICursorControl.h"
#include "glitch/io/IFileSystem.h"
#include "glitch/os/Printer.h"
#include "glitch/os/Timer.h"
#include "glitch/scene/CSceneManager.h"
#include "glitch/video/C2DDriver.h"
#include "glitch/video/CNullDriver.h"
#include "glitch/video/CVideoModeList.h"
#include "glitch/ps/PSHalf.h"
#include "functions.h"
#include "globals.h"
#include <cstring>

namespace glitch {

IDevice::IDevice(const SCreationParameters &parameters)
    : m_nullDriver(0), m_c2DDriver(0), m_cguiEnvironment(0), m_unk_1C(0), m_timer(0), m_cursorControl(0), m_userReceiver(parameters.m_unk_28), m_logger(0), m_osOperator(0), m_unk_38(0),
      m_creationParameters(parameters)
{
    glitch::init();
    m_resFileManager = new collada::CResFileManager(this);
    m_animationStreamingManager = new collada::CAnimationStreamingManager();
    CTimer *timer = new CTimer();
    os::Timer::initTimer();
    m_timer = timer;

    if (os::Printer::Logger) {
        os::Printer::Logger->grab();
        m_logger = os::Printer::Logger;
        m_logger->setReceiver(m_userReceiver);
    }
    os::Printer::Logger = m_logger;

    m_fileSystem = CIrrFactory::getInstance()->createFileSystem();

    core::stringc message("Glitch Engine version ");
    message += "0.1.0.2";
    os::Printer::log(message.c_str(), ELOGL_1);
    checkVersion(parameters.m_unk_3C);
}

// inline functions of the headers
unsigned int CTimer::getRealTime() const
{
    return os::Timer::getRealTime();
}

unsigned int CTimer::getTime() const
{
    return os::Timer::getTime();
}

void CTimer::setTime(unsigned int value)
{
    os::Timer::setTime(value);
}

void CTimer::stop()
{
    os::Timer::stopTimer();
}

void CTimer::start()
{
    os::Timer::startTimer();
}

void CTimer::setSpeed(float value)
{
    os::Timer::setSpeed(value);
}

float CTimer::getSpeed() const
{
    return os::Timer::getSpeed();
}

bool CTimer::isStopped() const
{
    return os::Timer::isStopped();
}

void CTimer::tick()
{
    os::Timer::tick();
}

collada::CAnimationStreamingManager::~CAnimationStreamingManager()
{
}

CTimer::~CTimer()
{
}

bool IDevice::isExitRequested()
{
    return false;
}

bool IDevice::checkVersion(const char *version)
{
    if (strcmp("0.1.0.2", version) == 0)
        return true;

    core::stringc message;
    message = "Warning: The library version of the Glitch Engine (";
    message += "0.1.0.2";
    message += ") does not match the version the application was compiled with (";
    message += version;
    message += "). This may cause problems.";
    os::Printer::log(message.c_str(), ELOGL_2);
    return false;
}

bool IDevice::run()
{
    while (!m_events.empty()) {
        const SEvent event = m_events.front();
        m_events.pop();
        postEventFromUser(event, false);
    }
    return runImpl();
}

IDevice::~IDevice()
{
    if (m_unk_1C)
        m_unk_1C->drop();
    if (m_resFileManager)
        m_resFileManager->drop();
    delete m_animationStreamingManager;
    if (m_cguiEnvironment)
        static_cast<gui::IGUIEnvironment *>(m_cguiEnvironment)->drop();
    if (m_c2DDriver)
        m_c2DDriver->drop();
    if (m_nullDriver)
        m_nullDriver->drop();
    if (m_unk_38)
        m_unk_38->drop();
    if (m_cursorControl)
        m_cursorControl->drop();
    if (m_osOperator)
        m_osOperator->drop();
    m_cursorControl = 0;
    m_timer->drop();
    glitch::exit();
    if (m_logger && m_logger->drop())
        os::Printer::Logger = 0;
}

bool IDevice::postEventFromUser(const SEvent &event, bool queued)
{
    if (queued) {
        m_events.push(event);
        return true;
    }

    bool absorbed = false;
    if (m_userReceiver)
        absorbed = m_userReceiver->onEvent(event);
    if (!absorbed && m_cguiEnvironment)
        absorbed = m_cguiEnvironment->postEventFromUser(event);

    scene::CSceneManager *inputReceiver = m_unk_38;
    if (!inputReceiver)
        inputReceiver = m_unk_1C;
    if (!absorbed && inputReceiver)
        absorbed = inputReceiver->postEventFromUser(event);
    return absorbed;
}

void IDevice::createGUIAndScene()
{
    if (m_nullDriver)
        m_c2DDriver = new video::C2DDriver(m_nullDriver);
    m_cguiEnvironment = CIrrFactory::getInstance()->createGUIEnvironment(m_fileSystem, m_nullDriver, m_osOperator);
    m_unk_1C = CIrrFactory::getInstance()->createSceneManager(m_nullDriver, m_fileSystem, m_cursorControl, m_cguiEnvironment);
    setEventReceiver(m_userReceiver);
}

void IDevice::setEventReceiver(IEventReceiver *receiver)
{
    m_userReceiver = receiver;
    if (m_logger)
        m_logger->setReceiver(receiver);
    if (m_cguiEnvironment)
        m_cguiEnvironment->setUserEventReceiver(receiver);
}

int IDevice::getColorFormat() const
{
    return 5;
}

bool IDevice::isFullscreen() const
{
    return m_creationParameters.m_unk_E;
}

video::CVideoModeList &IDevice::getVideoModeList()
{
    return m_videoModeList;
}

void IDevice::setScreenCapture(bool)
{
}

}
