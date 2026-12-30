#include "game/CBoxNodeComponent.h"
#include "game/CBoxSceneNode.h"
#include "game/CGameObject.h"
#include "glitch/core/CMatrix4.h"
#include "glitch/core/quaternion.h"
#include "glitch/scene/ISceneNode.h"

static const float kDegToRad = 0.017453292519943295f;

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
    const glitch::core::vector3df rad(
        m_gameObject->m_unk_64.X * kDegToRad,
        m_gameObject->m_unk_64.Y * kDegToRad,
        m_gameObject->m_unk_64.Z * kDegToRad);
    mat.setRotationRadians(rad);

    m_gameObject->GetSceneNode()->setRotation(glitch::core::quaternion(mat));
}
