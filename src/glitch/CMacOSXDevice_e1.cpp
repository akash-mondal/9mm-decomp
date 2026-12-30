#include "glitch/CMacOSXDevice.h"
#include "functions.h"
#include "globals.h"
#include "glitch/os/Timer.h"

bool glitch::CMacOSXDevice::isWindowFocused() const
{
    return 1;
}

bool glitch::CMacOSXDevice::isWindowActive() const
{
    return m_isWindowActive;
}

void glitch::CMacOSXDevice::setWindowCaption(const wchar_t *value)
{
}

void glitch::CMacOSXDevice::setResizeAble(bool value)
{
}

bool glitch::CMacOSXDevice::runImpl()
{
    glitch::os::Timer::tick();
    return 1;
}

bool glitch::CMacOSXDevice::isWindowMinimized() const
{
    return 0;
}

void glitch::CMacOSXDevice::closeDevice()
{
    m_isWindowActive = 0;
    m_unk_E0 = 0;
}
