#include "glitch/scene/CSceneNodeAnimatorFollowSpline.h"
#include "functions.h"
#include "globals.h"
#include "glitch/scene/ISceneNodeAnimator.h"

glitch::scene::E_SCENE_NODE_ANIMATOR_TYPE glitch::scene::CSceneNodeAnimatorFollowSpline::getType() const
{
    return static_cast<glitch::scene::E_SCENE_NODE_ANIMATOR_TYPE>(2);
}

glitch::scene::ISceneNodeAnimator *glitch::scene::CSceneNodeAnimatorFollowSpline::createClone()
{
    glitch::scene::CSceneNodeAnimatorFollowSpline *sceneNodeAnimatorFollowSpline = new glitch::scene::CSceneNodeAnimatorFollowSpline(m_unk_20, m_unk_C, m_speed, m_tightness);
    return sceneNodeAnimatorFollowSpline;
}
