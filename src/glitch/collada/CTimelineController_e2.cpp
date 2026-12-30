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

void glitch::collada::CTimelineController::setRange(int value, int value2, bool enabled)
{
    if (!m_libraryAnimationClips) {
        m_unk_10 = value;
        m_unk_14 = value2;
        m_unk_20 = static_cast<float>(value) / 1e+03f;
        m_unk_24 = static_cast<float>(value2 - value) / 1e+03f;
    }
    if (enabled) {
        jumpTo(m_unk_10);
    }
}

int glitch::collada::CTimelineController::getCurrentClipLength() const
{
    int number = m_currentClipIndex;
    return getClipLength(number);
}
