#include "glitch/scene/CSceneNodeAnimatorCameraFPS.h"
#include "functions.h"
#include "globals.h"
#include "glitch/scene/ISceneNodeAnimator.h"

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

glitch::scene::E_SCENE_NODE_ANIMATOR_TYPE glitch::scene::CSceneNodeAnimatorCameraFPS::getType() const
{
    return static_cast<glitch::scene::E_SCENE_NODE_ANIMATOR_TYPE>(7);
}

void glitch::scene::CSceneNodeAnimatorCameraFPS::setVerticalMovement(bool value)
{
    m_unk_4C[7] = !value;
}

glitch::scene::CSceneNodeAnimatorCameraFPS::~CSceneNodeAnimatorCameraFPS()
{
    if (m_cursorControl) {
        m_cursorControl->drop();
    }
}

glitch::scene::ISceneNodeAnimator *glitch::scene::CSceneNodeAnimatorCameraFPS::createClone()
{
    glitch::scene::CSceneNodeAnimatorCameraFPS *sceneNodeAnimatorCameraFPS = new glitch::scene::CSceneNodeAnimatorCameraFPS(m_cursorControl, m_rotateSpeed, 1e+03f * m_moveSpeed, m_unk_1C, m_keyMap, m_unk_58, m_unk_4C[7]);
    return sceneNodeAnimatorCameraFPS;
}
