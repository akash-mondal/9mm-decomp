#include "game/CBoxNodeComponent.h"
#include "game/CBoxSceneNode.h"
#include "game/CGameObject.h"

extern char g_00521228[];

CBoxNodeComponent::CBoxNodeComponent(CGameObject *gameObject)
    : IComponent(gameObject)
{
    *reinterpret_cast<void **>(this) = g_00521228;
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

int CBoxNodeComponent::GetType() const
{
    return 0x40;
}

void CBoxNodeComponent::Load(CMemoryStream *stream)
{
    m_componentBuiltinBox.Load(stream);
}

void CBoxNodeComponent::Update(int)
{
}
