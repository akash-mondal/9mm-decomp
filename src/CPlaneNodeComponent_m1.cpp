#include "game/CComponentBuiltinPlane.h"
#include "game/CGameObject.h"
#include "game/CPlaneNodeComponent.h"
#include "game/CPlaneSceneNode.h"
#include "glitch/core/CMatrix4.h"
#include "glitch/core/quaternion.h"
#include "glitch/core/vector3d.h"

void CPlaneNodeComponent::Init()
{
    if (!m_gameObject)
        return;

    CPlaneSceneNode *node = static_cast<CPlaneSceneNode *>(m_gameObject->GetSceneNode());
    node->Init();
    static_cast<CPlaneSceneNode *>(m_gameObject->GetSceneNode())->ChangeSize(m_componentBuiltinPlane.m_unk_4);
    static_cast<CPlaneSceneNode *>(m_gameObject->GetSceneNode())->ChangeColor(m_componentBuiltinPlane.m_color);
    static_cast<CPlaneSceneNode *>(m_gameObject->GetSceneNode())->SetFaceType(2);

    m_gameObject->GetSceneNode()->setID(m_gameObject->m_unk_54);
    m_gameObject->GetSceneNode()->setPosition(m_gameObject->m_unk_58);
    m_gameObject->GetSceneNode()->setScale(m_gameObject->m_scale);

    glitch::core::matrix4 mat(glitch::core::matrix4::E_CONSTRUCTOR_0);
    for (int i = 0; i < 16; ++i)
        mat.M[i] = 0.0f;
    mat.M[0] = 1.0f;
    mat.M[5] = 1.0f;
    mat.M[10] = 1.0f;
    mat.M[15] = 1.0f;
    mat.definitelyIdentityMatrix = true;

    const float degToRad = 0.017453292f;
    glitch::core::vector3df rad;
    rad.X = degToRad * m_gameObject->m_unk_64.X;
    rad.Y = m_gameObject->m_unk_64.Y * degToRad;
    rad.Z = m_gameObject->m_unk_64.Z * degToRad;
    mat.setRotationRadians(rad);

    glitch::scene::ISceneNode *rotNode = m_gameObject->GetSceneNode();
    glitch::core::quaternion q;
    q = mat;
    rotNode->setRotation(q);
}
