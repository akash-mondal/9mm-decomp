#include "glitch/video/CVideoModeList.h"
#include "functions.h"
#include "globals.h"

int glitch::video::CVideoModeList::getDesktopDepth() const
{
    return m_desktopDepth;
}

int *glitch::video::CVideoModeList::getDesktopResolution() const
{
    return &m_desktopResolution;
}

int glitch::video::CVideoModeList::getVideoModeCount() const
{
    return ((reinterpret_cast<int>(&*m_unk_8.end()) - reinterpret_cast<int>(&*m_unk_8.begin())) >> 2) * -0x55555555;
}
