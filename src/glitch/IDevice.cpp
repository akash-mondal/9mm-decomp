#include "glitch/IDevice.h"
#include "glitch/video/CVideoModeList.h"
#include "functions.h"
#include "globals.h"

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
