#include "glitch/collada/CSceneNodeAnimator.h"
#include "functions.h"
#include "globals.h"
#include "glitch/collada/ISceneNodeAnimator.h"

int glitch::collada::CSceneNodeAnimator::getTargetCount()
{
    return (reinterpret_cast<int>(&*m_unk_44.end()) - reinterpret_cast<int>(&*m_unk_44.begin())) >> 4;
}

void glitch::collada::CSceneNodeAnimator::updateTime(unsigned int value)
{
    if ((reinterpret_cast<int>(&*m_unk_44.end()) - reinterpret_cast<int>(&*m_unk_44.begin())) >> 4 || m_unk_50) {
        glitch::collada::ISceneNodeAnimator::updateTime(value);
    }
}
