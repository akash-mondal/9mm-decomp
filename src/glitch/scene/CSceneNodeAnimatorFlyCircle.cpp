#include "glitch/scene/CSceneNodeAnimatorFlyCircle.h"
#include "functions.h"
#include "globals.h"
#include "glitch/scene/ISceneNodeAnimator.h"

glitch::scene::E_SCENE_NODE_ANIMATOR_TYPE glitch::scene::CSceneNodeAnimatorFlyCircle::getType() const
{
    return static_cast<glitch::scene::E_SCENE_NODE_ANIMATOR_TYPE>(0);
}

glitch::scene::ISceneNodeAnimator *glitch::scene::CSceneNodeAnimatorFlyCircle::createClone()
{
    glitch::scene::CSceneNodeAnimatorFlyCircle *sceneNodeAnimatorFlyCircle = new glitch::scene::CSceneNodeAnimatorFlyCircle(m_unk_44, m_unk_C, m_radius, m_speed, m_unk_18);
    return sceneNodeAnimatorFlyCircle;
}
