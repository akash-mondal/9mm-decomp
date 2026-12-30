#include "glitch/collada/CTimelineController.h"
#include "functions.h"
#include "globals.h"

int glitch::collada::CTimelineController::getClipStart(int value) const
{
    return m_libraryAnimationClips->m_unk_4[value].m_unk_4;
}

bool glitch::collada::CTimelineController::getLoop() const
{
    return m_loop;
}

float glitch::collada::CTimelineController::getScale() const
{
    return m_scale;
}

int glitch::collada::CTimelineController::getClipEnd(int value) const
{
    return m_libraryAnimationClips->m_unk_4[value].m_unk_8;
}

void glitch::collada::CTimelineController::setScale(float value)
{
    m_scale = value;
}

void glitch::collada::CTimelineController::jumpTo(int value)
{
    m_unk_4 = value;
    m_unk_2C = static_cast<float>(value) / 1e+03f;
    m_unk_3C = 0;
    m_unk_3D = 0;
}

int glitch::collada::CTimelineController::getClipCount() const
{
    if (m_libraryAnimationClips) {
        return m_libraryAnimationClips->m_unk_0;
    }
    return 0;
}

void glitch::collada::CTimelineController::setLoop(bool value)
{
    m_loop = value;
}

int glitch::collada::CTimelineController::setClip(const char *value)
{
    int number = getClipIndex(value);
    if (number >= 0) {
        setClip(number);
    }
    return number;
}

int glitch::collada::CTimelineController::getClipLength(int value) const
{
    int number = getClipEnd(value);
    return number - getClipStart(value);
}
