#include "glitch/video/CVideoModeList.h"
#include "functions.h"
#include "globals.h"

int glitch::video::CVideoModeList::getDesktopDepth() const
{
    return m_desktopDepth;
}

const int *glitch::video::CVideoModeList::getDesktopResolution() const
{
    return &m_desktopResolution;
}

int glitch::video::CVideoModeList::getVideoModeCount() const
{
    return m_unk_8.size();
}
