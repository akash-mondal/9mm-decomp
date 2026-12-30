#include "glitch/collada/CAnimationSet.h"
#include "glitch/collada/SChannel.h"
#include "functions.h"
#include "globals.h"
#include "glitch/collada/CAnimationTrackEx.h"
#include "glitch/collada/CColladaDatabase.h"
#include "glitch/collada/SAnimation.h"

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

void glitch::collada::CAnimationSet::remAnimationLibrary(glitch::collada::CColladaDatabase &colladaDatabase)
{
}

int glitch::collada::CAnimationSet::getAnimationCount() const
{
    return (reinterpret_cast<int>(&*m_unk_24.end()) - reinterpret_cast<int>(&*m_unk_24.begin())) >> 3;
}

const glitch::collada::SChannel *glitch::collada::CAnimationSet::getAnimationTrack(int value) const
{
    return getChannel(value);
}

bool glitch::collada::CAnimationSet::remAnimation(const glitch::collada::SAnimation *animation)
{
    return 0;
}

glitch::collada::CColladaDatabase *glitch::collada::CAnimationSet::getDatabase(int value)
{
    return &m_unk_24[value];
}

int glitch::collada::CAnimationSet::addAnimationLibrary(const glitch::collada::CColladaDatabase &colladaDatabase)
{
    m_unk_24.push_back(colladaDatabase);
    return ((reinterpret_cast<int>(&*m_unk_24.end()) - reinterpret_cast<int>(&*m_unk_24.begin())) >> 3) - 1;
}
