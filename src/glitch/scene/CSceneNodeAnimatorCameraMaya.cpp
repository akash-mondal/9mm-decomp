#include "glitch/scene/CSceneNodeAnimatorCameraMaya.h"
#include "functions.h"
#include "globals.h"

float glitch::scene::CSceneNodeAnimatorCameraMaya::getMoveSpeed() const
{
    return m_moveSpeed;
}

float glitch::scene::CSceneNodeAnimatorCameraMaya::getRotateSpeed() const
{
    return m_rotateSpeed;
}

void glitch::scene::CSceneNodeAnimatorCameraMaya::setMoveSpeed(float value)
{
    m_moveSpeed = value;
}

glitch::scene::E_SCENE_NODE_ANIMATOR_TYPE glitch::scene::CSceneNodeAnimatorCameraMaya::getType() const
{
    return static_cast<glitch::scene::E_SCENE_NODE_ANIMATOR_TYPE>(8);
}
