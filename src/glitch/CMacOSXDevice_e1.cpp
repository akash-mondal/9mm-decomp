#include "glitch/CMacOSXDevice.h"
#include "functions.h"
#include "globals.h"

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
