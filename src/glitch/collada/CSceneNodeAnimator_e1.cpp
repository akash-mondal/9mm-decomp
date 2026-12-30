#include "glitch/collada/CSceneNodeAnimator.h"
#include "glitch/scene/ISceneNodeAnimator.h"
#include "functions.h"
#include "globals.h"
#include "glitch/collada/CAnimationTrackEx.h"

glitch::scene::ISceneNodeAnimator *glitch::collada::CSceneNodeAnimator::createClone()
{
    return 0;
}

const glitch::collada::CAnimationTrackEx *glitch::collada::CSceneNodeAnimator::getAnimationTrackEx(int value)
{
    return *reinterpret_cast<glitch::collada::CAnimationTrackEx **>(*reinterpret_cast<int *>(value * 0x10 + reinterpret_cast<int>(&*m_unk_44.begin())) + 0x14);
}
