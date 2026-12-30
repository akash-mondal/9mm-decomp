#include "glitch/scene/CSceneNodeAnimatorRotation.h"
#include "functions.h"
#include "globals.h"
#include "glitch/scene/ISceneNodeAnimator.h"

glitch::scene::E_SCENE_NODE_ANIMATOR_TYPE glitch::scene::CSceneNodeAnimatorRotation::getType() const
{
    return static_cast<glitch::scene::E_SCENE_NODE_ANIMATOR_TYPE>(3);
}

glitch::scene::ISceneNodeAnimator *glitch::scene::CSceneNodeAnimatorRotation::createClone()
{
    glitch::scene::CSceneNodeAnimatorRotation *sceneNodeAnimatorRotation = new glitch::scene::CSceneNodeAnimatorRotation(m_unk_1C, m_rotation);
    return sceneNodeAnimatorRotation;
}
