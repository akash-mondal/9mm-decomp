#include "glitch/collada/CSceneNodeAnimator.h"
#include "functions.h"
#include "globals.h"

int glitch::collada::CSceneNodeAnimator::getTargetCount()
{
    return (reinterpret_cast<int>(&*m_unk_44.end()) - reinterpret_cast<int>(&*m_unk_44.begin())) >> 4;
}
