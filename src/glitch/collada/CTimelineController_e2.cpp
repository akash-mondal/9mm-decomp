#include "glitch/collada/CTimelineController.h"
#include "functions.h"
#include "globals.h"

int glitch::collada::CTimelineController::getCurrentClipIndex() const
{
    return m_currentClipIndex;
}

int glitch::collada::CTimelineController::getCurrentClipStart() const
{
    int number = m_currentClipIndex;
    return getClipStart(number);
}

int glitch::collada::CTimelineController::getCurrentClipEnd() const
{
    int number = m_currentClipIndex;
    return getClipEnd(number);
}
