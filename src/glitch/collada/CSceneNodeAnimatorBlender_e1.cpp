#include "glitch/collada/CSceneNodeAnimatorBlender.h"
#include "glitch/scene/ISceneNode.h"
#include "functions.h"
#include "globals.h"
#include "glitch/collada/ISceneNodeAnimator.h"

void glitch::collada::CSceneNodeAnimatorBlender::animateNode(glitch::scene::ISceneNode *sceneNode, unsigned int value)
{
    applyAnimationValues(value);
}

void glitch::collada::CSceneNodeAnimatorBlender::getAnimationValue(int value, int value2, void *data)
{
}

int glitch::collada::CSceneNodeAnimatorBlender::getLength() const
{
    glitch::collada::ISceneNodeAnimator *sceneNodeAnimator = *m_unk_28.begin();
    return sceneNodeAnimator->getLength();
}
