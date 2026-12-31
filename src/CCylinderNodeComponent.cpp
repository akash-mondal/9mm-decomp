#include "game/CComponentBuiltinCylinder.h"
#include "game/CMemoryStream.h"
#include "game/CCylinderNodeComponent.h"
#include <cstdio>
#include "game/CCylinderSceneNode.h"
#include "game/CGameObject.h"
#include "glitch/core/CMatrix4.h"
#include "glitch/core/quaternion.h"
#include "glitch/core/vector3d.h"



DEFINED_IN_HEADER(CComponentBuiltinCylinder::~CComponentBuiltinCylinder() {})

void CComponentBuiltinCylinder::Load(CMemoryStream *stream)
{
    m_unk_4 = stream->ReadFloat();
    m_unk_8 = stream->ReadFloat();
    m_unk_C = stream->ReadChar() != '\0';
    m_unk_10 = stream->ReadInt();
    m_unk_14.Red = static_cast<unsigned char>(stream->ReadChar());
    m_unk_14.Green = static_cast<unsigned char>(stream->ReadChar());
    m_unk_14.Blue = static_cast<unsigned char>(stream->ReadChar());
    m_unk_14.Alpha = static_cast<unsigned char>(stream->ReadChar());
    m_unk_18 = stream->ReadInt();
    m_unk_1C.Red = static_cast<unsigned char>(stream->ReadChar());
    m_unk_1C.Green = static_cast<unsigned char>(stream->ReadChar());
    m_unk_1C.Blue = static_cast<unsigned char>(stream->ReadChar());
    m_unk_1C.Alpha = static_cast<unsigned char>(stream->ReadChar());
    m_unk_20 = stream->ReadInt();
    m_unk_24 = stream->ReadInt();
    m_unk_28 = stream->ReadInt();
    m_unk_2C.Red = static_cast<unsigned char>(stream->ReadChar());
    m_unk_2C.Green = static_cast<unsigned char>(stream->ReadChar());
    m_unk_2C.Blue = static_cast<unsigned char>(stream->ReadChar());
    m_unk_2C.Alpha = static_cast<unsigned char>(stream->ReadChar());
    m_unk_30.Red = static_cast<unsigned char>(stream->ReadChar());
    m_unk_30.Green = static_cast<unsigned char>(stream->ReadChar());
    m_unk_30.Blue = static_cast<unsigned char>(stream->ReadChar());
    m_unk_30.Alpha = static_cast<unsigned char>(stream->ReadChar());
}

int CCylinderNodeComponent::GetType() const
{
    return 0x42;
}

void CCylinderNodeComponent::Load(CMemoryStream *memoryStream)
{
    m_componentBuiltinCylinder.Load(memoryStream);
}

void CCylinderNodeComponent::Init()
{
    CGameObject *gameObject = m_gameObject;
    if (gameObject) {
        if (!m_unk_C) {
            static_cast<CCylinderSceneNode *>(gameObject->GetSceneNode())->Init();
        }
        ReInit();
    }
    m_unk_C = 1;
}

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

    glitch::core::matrix4 matrix;

    const float degreesToRadians = 0.017453292f;
    glitch::core::vector3df radians(degreesToRadians * m_gameObject->m_unk_64.X,
                                    m_gameObject->m_unk_64.Y * degreesToRadians,
                                    m_gameObject->m_unk_64.Z * degreesToRadians);
    matrix.setRotationRadians(radians);

    glitch::scene::ISceneNode *node = m_gameObject->GetSceneNode();
    node->setRotation(matrix);
}

void CCylinderNodeComponent::Update(int value)
{
}

CCylinderNodeComponent::~CCylinderNodeComponent()
{
}

CCylinderNodeComponent::CCylinderNodeComponent(CGameObject *gameObject)
    : IComponent(gameObject)
{
    if (!gameObject)
        return;

    if (gameObject->GetSceneNode()) {
        printf("assert %s failed(%d) %s\n", "!m_pObject->GetSceneNode()", 0x10,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Components/Debug/CylinderNodeComponent.cpp");
    }

    m_gameObject->SetSceneNode(new CCylinderSceneNode(-1));
}
