#include "glitch/ps/PSConstants.h"
#include "game/CTriggerShapeBox.h"
#include "game/CComponentBuiltinBox.h"
#include "game/CGameObject.h"
#include "game/Capsule.h"
#include "glitch/core/line3d.h"
#include "game/CMemoryStream.h"
#include "game/CBoxNodeComponent.h"
#include "game/CBoxSceneNode.h"
#include "glitch/core/CMatrix4.h"
#include "glitch/core/quaternion.h"
#include "glitch/scene/ISceneNode.h"

static inline glitch::core::matrix4::eConstructor InitializeTriggerBox(glitch::core::aabbox3df &box)
{
    box.MinEdge.X = -1.0f;
    box.MinEdge.Y = -1.0f;
    box.MinEdge.Z = -1.0f;
    box.MaxEdge.X = 1.0f;
    box.MaxEdge.Y = 1.0f;
    box.MaxEdge.Z = 1.0f;
    return glitch::core::matrix4::E_CONSTRUCTOR_2;
}
static const float kDegToRad = 0.017453292519943295f;

void CComponentBuiltinBox::Load(CMemoryStream *stream)
{
    m_unk_4.X = stream->ReadFloat();
    m_unk_4.Y = stream->ReadFloat();
    m_unk_4.Z = stream->ReadFloat();

    m_unk_10 = stream->ReadInt();
    m_unk_14.Red = stream->ReadChar();
    m_unk_14.Green = stream->ReadChar();
    m_unk_14.Blue = stream->ReadChar();
    m_unk_14.Alpha = stream->ReadChar();
    m_unk_18 = stream->ReadInt();
    m_unk_1C.Red = stream->ReadChar();
    m_unk_1C.Green = stream->ReadChar();
    m_unk_1C.Blue = stream->ReadChar();
    m_unk_1C.Alpha = stream->ReadChar();
    m_unk_20 = stream->ReadInt();
    m_unk_24.Red = stream->ReadChar();
    m_unk_24.Green = stream->ReadChar();
    m_unk_24.Blue = stream->ReadChar();
    m_unk_24.Alpha = stream->ReadChar();
    m_unk_28 = stream->ReadInt();
    m_unk_2C.Red = stream->ReadChar();
    m_unk_2C.Green = stream->ReadChar();
    m_unk_2C.Blue = stream->ReadChar();
    m_unk_2C.Alpha = stream->ReadChar();
    m_unk_30 = stream->ReadInt();
    m_unk_34.Red = stream->ReadChar();
    m_unk_34.Green = stream->ReadChar();
    m_unk_34.Blue = stream->ReadChar();
    m_unk_34.Alpha = stream->ReadChar();
    m_unk_38 = stream->ReadInt();
    m_unk_3C.Red = stream->ReadChar();
    m_unk_3C.Green = stream->ReadChar();
    m_unk_3C.Blue = stream->ReadChar();
    m_unk_3C.Alpha = stream->ReadChar();
}

int CBoxNodeComponent::GetType() const
{
    return 0x40;
}

CBoxNodeComponent::CBoxNodeComponent(CGameObject *gameObject)
    : IComponent(gameObject)
{
    m_componentBuiltinBox.m_unk_4 = glitch::core::vector3df(0.0f, 0.0f, 0.0f);

    if (!gameObject)
        return;

    if (gameObject->GetSceneNode()) {
        printf("assert %s failed(%d) %s\n", "!m_pObject->GetSceneNode()", 0x10,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Components/Debug/BoxNodeComponent.cpp");
    }

    m_gameObject->SetSceneNode(new CBoxSceneNode(-1));
}

CBoxNodeComponent::~CBoxNodeComponent()
{
}

void CBoxNodeComponent::Load(CMemoryStream *stream)
{
    m_componentBuiltinBox.Load(stream);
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
    const glitch::core::vector3df rad(
        m_gameObject->m_unk_64.X * kDegToRad,
        m_gameObject->m_unk_64.Y * kDegToRad,
        m_gameObject->m_unk_64.Z * kDegToRad);
    mat.setRotationRadians(rad);

    m_gameObject->GetSceneNode()->setRotation(glitch::core::quaternion(mat));
}

void CBoxNodeComponent::Update(int)
{
}
