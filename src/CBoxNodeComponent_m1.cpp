#include "game/CBoxNodeComponent.h"
#include "game/CBoxSceneNode.h"
#include "game/CGameObject.h"
#include "glitch/core/CMatrix4.h"
#include "glitch/core/quaternion.h"
#include "glitch/scene/ISceneNode.h"

static const float kDegToRad = 0.017453292519943295f;

static __attribute__((always_inline)) inline void InitIdentity(glitch::core::matrix4 &mat)
{
    mat.M[0] = 1.0f;  mat.M[1] = 0.0f;  mat.M[2] = 0.0f;  mat.M[3] = 0.0f;
    mat.M[4] = 0.0f;  mat.M[5] = 1.0f;  mat.M[6] = 0.0f;  mat.M[7] = 0.0f;
    mat.M[8] = 0.0f;  mat.M[9] = 0.0f;  mat.M[10] = 1.0f; mat.M[11] = 0.0f;
    mat.M[12] = 0.0f; mat.M[13] = 0.0f; mat.M[14] = 0.0f; mat.M[15] = 1.0f;
    mat.definitelyIdentityMatrix = true;
}

void CBoxNodeComponent::Init()
{
    if (!m_gameObject) {
        return;
    }

    IComponent *component = m_gameObject->GetComponent(5);
    static_cast<CBoxSceneNode *>(m_gameObject->GetSceneNode())->Init(component != NULL);
    static_cast<CBoxSceneNode *>(m_gameObject->GetSceneNode())->ChangeSize(m_componentBuiltinBox.m_unk_4);

    static_cast<CBoxSceneNode *>(m_gameObject->GetSceneNode())->SetFaceType(0, m_componentBuiltinBox.m_unk_10);
    static_cast<CBoxSceneNode *>(m_gameObject->GetSceneNode())->ChangeFaceColor(0, m_componentBuiltinBox.m_unk_14);

    static_cast<CBoxSceneNode *>(m_gameObject->GetSceneNode())->SetFaceType(1, m_componentBuiltinBox.m_unk_18);
    static_cast<CBoxSceneNode *>(m_gameObject->GetSceneNode())->ChangeFaceColor(1, m_componentBuiltinBox.m_unk_1C);

    static_cast<CBoxSceneNode *>(m_gameObject->GetSceneNode())->SetFaceType(2, m_componentBuiltinBox.m_unk_20);
    static_cast<CBoxSceneNode *>(m_gameObject->GetSceneNode())->ChangeFaceColor(2, m_componentBuiltinBox.m_unk_24);

    static_cast<CBoxSceneNode *>(m_gameObject->GetSceneNode())->SetFaceType(3, m_componentBuiltinBox.m_unk_28);
    static_cast<CBoxSceneNode *>(m_gameObject->GetSceneNode())->ChangeFaceColor(3, m_componentBuiltinBox.m_unk_2C);

    static_cast<CBoxSceneNode *>(m_gameObject->GetSceneNode())->SetFaceType(4, m_componentBuiltinBox.m_unk_30);
    static_cast<CBoxSceneNode *>(m_gameObject->GetSceneNode())->ChangeFaceColor(4, m_componentBuiltinBox.m_unk_34);

    static_cast<CBoxSceneNode *>(m_gameObject->GetSceneNode())->SetFaceType(5, m_componentBuiltinBox.m_unk_38);
    static_cast<CBoxSceneNode *>(m_gameObject->GetSceneNode())->ChangeFaceColor(5, m_componentBuiltinBox.m_unk_3C);

    m_gameObject->GetSceneNode()->setID(m_gameObject->m_unk_54);
    m_gameObject->GetSceneNode()->setPosition(m_gameObject->m_unk_58);
    m_gameObject->GetSceneNode()->setScale(m_gameObject->m_scale);

    glitch::core::matrix4 mat(glitch::core::matrix4::E_CONSTRUCTOR_2);
    InitIdentity(mat);
    glitch::core::vector3df rad;
    rad.X = m_gameObject->m_unk_64.X * kDegToRad;
    rad.Y = m_gameObject->m_unk_64.Y * kDegToRad;
    rad.Z = m_gameObject->m_unk_64.Z * kDegToRad;
    mat.setRotationRadians(rad);

    glitch::core::quaternion quat;
    quat = mat;
    m_gameObject->GetSceneNode()->setRotation(quat);
}
