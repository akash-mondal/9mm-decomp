#include "glitch/collada/CAnimationSet.h"
#include "glitch/collada/SChannel.h"
#include "functions.h"
#include "globals.h"
#include "glitch/collada/CAnimationTrackEx.h"

const glitch::collada::SChannel *glitch::collada::CAnimationSet::getChannel(unsigned int value)
{
    return m_unk_C[value];
}

const glitch::collada::SChannel *glitch::collada::CAnimationSet::getChannel(unsigned int value) const
{
    return m_unk_C[value];
}

void glitch::collada::CAnimationSet::remAnimationLibrary(int value)
{
}

unsigned long glitch::collada::CAnimationSet::getAnimatedTrackCount() const
{
    return static_cast<unsigned long>(m_animatedTrackCount);
}

const glitch::collada::CAnimationTrackEx *glitch::collada::CAnimationSet::getAnimationTrackEx(int value)
{
    return m_unk_18[value];
}

glitch::collada::CAnimationSet::SBinding *glitch::collada::CAnimationSet::getBinding(int value) const
{
    return &m_unk_30[value];
}
