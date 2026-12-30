#include "game/CCustomCameraSceneNode.h"
#include "glitch/core/CMatrix4.h"
#include "glitch/core/quaternion.h"

bool CCustomCameraSceneNode::onRegisterSceneNode()
{
    if (m_targetNode != 0) {
        m_target = m_targetNode->getAbsolutePosition();
        updateAbsolutePosition(false);
        glitch::core::vector3df absPos = getAbsolutePosition();
        m_rotation.set(m_target.X - absPos.X, m_target.Y - absPos.Y, m_target.Z - absPos.Z);
    } else {
        const glitch::core::matrix4 &m = getAbsoluteTransformation();
        m_target.X = m.M[0] * 0.0f + m.M[4] * 0.0f + m.M[8] * -100.0f + m.M[12];
        m_target.Y = m.M[1] * 0.0f + m.M[5] * 0.0f + m.M[9] * -100.0f + m.M[13];
        m_target.Z = m.M[2] * 0.0f + m.M[6] * 0.0f + m.M[10] * -100.0f + m.M[14];
    }

    if (!m_unk_380) {
        const glitch::core::matrix4 &m = getAbsoluteTransformation();
        m_upVector.X = m.M[0] * 0.0f + m.M[4] * 1.0f + m.M[8] * 0.0f;
        m_upVector.Y = m.M[1] * 0.0f + m.M[5] * 1.0f + m.M[9] * 0.0f;
        m_upVector.Z = m.M[2] * 0.0f + m.M[6] * 1.0f + m.M[10] * 0.0f;
    }

    return glitch::scene::CCameraSceneNode::onRegisterSceneNode();
}
