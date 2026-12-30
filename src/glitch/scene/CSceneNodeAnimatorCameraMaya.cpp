#include "glitch/scene/CSceneNodeAnimatorCameraMaya.h"
#include "functions.h"
#include "globals.h"
#include "glitch/scene/ISceneNodeAnimator.h"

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

bool glitch::scene::CSceneNodeAnimatorCameraMaya::isEventReceiverEnabled() const
{
    return 1;
}

float glitch::scene::CSceneNodeAnimatorCameraMaya::getZoomSpeed() const
{
    return m_zoomSpeed;
}

void glitch::scene::CSceneNodeAnimatorCameraMaya::setZoomSpeed(float value)
{
    m_zoomSpeed = value;
}

void glitch::scene::CSceneNodeAnimatorCameraMaya::setRotateSpeed(float value)
{
    m_rotateSpeed = value;
}

glitch::scene::CSceneNodeAnimatorCameraMaya::~CSceneNodeAnimatorCameraMaya()
{
    if (m_cursorControl) {
        m_cursorControl->drop();
    }
}

glitch::scene::ISceneNodeAnimator *glitch::scene::CSceneNodeAnimatorCameraMaya::createClone()
{
    glitch::scene::CSceneNodeAnimatorCameraMaya *sceneNodeAnimatorCameraMaya = new glitch::scene::CSceneNodeAnimatorCameraMaya(m_cursorControl, m_rotateSpeed, m_zoomSpeed, m_moveSpeed);
    return sceneNodeAnimatorCameraMaya;
}
