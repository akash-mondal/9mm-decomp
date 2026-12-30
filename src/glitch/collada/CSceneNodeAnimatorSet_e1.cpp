#include "glitch/collada/CSceneNodeAnimatorSet.h"
#include "glitch/collada/CAnimationSet.h"
#include "glitch/collada/CAnimationTrackEx.h"
#include "functions.h"
#include "globals.h"
#include "glitch/collada/SChannel.h"
#include "glitch/scene/ISceneNode.h"

const glitch::collada::CAnimationTrackEx *glitch::collada::CSceneNodeAnimatorSet::getAnimationTrackEx(int value)
{
    glitch::collada::CAnimationSet *animationSet = m_animationSet.get();
    return animationSet->getAnimationTrackEx(value);
}

void glitch::collada::CSceneNodeAnimatorSet::getIdentityValue(int value, void *data)
{
}

int glitch::collada::CSceneNodeAnimatorSet::getCurrentAnimation() const
{
    return m_currentAnimation;
}

const glitch::collada::SChannel *glitch::collada::CSceneNodeAnimatorSet::getAnimationTrack(int value)
{
    glitch::collada::CAnimationSet *animationSet = m_animationSet.get();
    return animationSet->getAnimationTrack(value);
}

int glitch::collada::CSceneNodeAnimatorSet::getTargetCount()
{
    return m_animationSet.get()->m_animatedTrackCount;
}

void glitch::collada::CSceneNodeAnimatorSet::animateNode(glitch::scene::ISceneNode *sceneNode, unsigned int value)
{
    applyAnimationValues(value);
}

const char *glitch::collada::CSceneNodeAnimatorSet::getBindURI(int value)
{
    glitch::collada::CAnimationSet *animationSet = m_animationSet.get();
    return animationSet->getChannel(value)->m_unk_4;
}
