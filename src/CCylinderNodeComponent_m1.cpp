#include "game/CCylinderNodeComponent.h"
#include "game/CGameObject.h"
#include "game/CCylinderSceneNode.h"
#include "glitch/core/CMatrix4.h"
#include "glitch/core/quaternion.h"
#include "glitch/core/vector3d.h"

void CCylinderNodeComponent::ReInit()
{
    if (!m_gameObject)
        return;

    static_cast<CCylinderSceneNode *>(m_gameObject->GetSceneNode())
        ->ChangeTopColor(m_componentBuiltinCylinder.m_unk_14);
    static_cast<CCylinderSceneNode *>(m_gameObject->GetSceneNode())
        ->ChangeBottomColor(m_componentBuiltinCylinder.m_unk_1C);
    static_cast<CCylinderSceneNode *>(m_gameObject->GetSceneNode())
        ->ChangeEvenFacesColor(m_componentBuiltinCylinder.m_unk_2C);
    static_cast<CCylinderSceneNode *>(m_gameObject->GetSceneNode())
        ->ChangeOddFacesColor(m_componentBuiltinCylinder.m_unk_30);
    static_cast<CCylinderSceneNode *>(m_gameObject->GetSceneNode())
        ->SetTopFaceType(m_componentBuiltinCylinder.m_unk_10);
    static_cast<CCylinderSceneNode *>(m_gameObject->GetSceneNode())
        ->SetBottomFaceType(m_componentBuiltinCylinder.m_unk_18);
    static_cast<CCylinderSceneNode *>(m_gameObject->GetSceneNode())
        ->SetSectorsFaceType(m_componentBuiltinCylinder.m_unk_28);
    static_cast<CCylinderSceneNode *>(m_gameObject->GetSceneNode())
        ->EnableClosed(m_componentBuiltinCylinder.m_unk_C);
    static_cast<CCylinderSceneNode *>(m_gameObject->GetSceneNode())
        ->ChangeNoSectors(m_componentBuiltinCylinder.m_unk_20);
    static_cast<CCylinderSceneNode *>(m_gameObject->GetSceneNode())
        ->SetNoSectorsEnabled(m_componentBuiltinCylinder.m_unk_24);
    static_cast<CCylinderSceneNode *>(m_gameObject->GetSceneNode())
        ->ChangeRadius(m_componentBuiltinCylinder.m_unk_4);
    static_cast<CCylinderSceneNode *>(m_gameObject->GetSceneNode())
        ->ChangeHeight(m_componentBuiltinCylinder.m_unk_8);

    m_gameObject->GetSceneNode()->setID(m_gameObject->m_unk_54);
    m_gameObject->GetSceneNode()->setPosition(m_gameObject->m_unk_58);
    m_gameObject->GetSceneNode()->setScale(m_gameObject->m_scale);

    glitch::core::matrix4 matrix(glitch::core::matrix4::E_CONSTRUCTOR_0);
    for (int i = 0; i < 16; ++i)
        matrix.M[i] = 0.0f;
    matrix.M[0] = 1.0f;
    matrix.M[5] = 1.0f;
    matrix.M[10] = 1.0f;
    matrix.M[15] = 1.0f;
    matrix.definitelyIdentityMatrix = true;

    const float degreesToRadians = 0.017453292f;
    glitch::core::vector3df radians(degreesToRadians * m_gameObject->m_unk_64.X,
                                    m_gameObject->m_unk_64.Y * degreesToRadians,
                                    m_gameObject->m_unk_64.Z * degreesToRadians);
    matrix.setRotationRadians(radians);

    glitch::core::quaternion rotation;
    rotation = matrix;
    m_gameObject->GetSceneNode()->setRotation(rotation);
}
