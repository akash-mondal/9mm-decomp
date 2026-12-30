#include "glitch/scene/CSceneNodeAnimatorCameraFPS.h"
#include "functions.h"
#include "globals.h"

void glitch::scene::CSceneNodeAnimatorCameraFPS::setMoveSpeed(float value)
{
    m_moveSpeed = value;
}

void glitch::scene::CSceneNodeAnimatorCameraFPS::setRotateSpeed(float value)
{
    m_rotateSpeed = value;
}

bool glitch::scene::CSceneNodeAnimatorCameraFPS::isEventReceiverEnabled() const
{
    return 1;
}

float glitch::scene::CSceneNodeAnimatorCameraFPS::getMoveSpeed() const
{
    return m_moveSpeed;
}

float glitch::scene::CSceneNodeAnimatorCameraFPS::getRotateSpeed() const
{
    return m_rotateSpeed;
}
