#include "game/CBoxNodeComponent.h"
#include "game/CBoxSceneNode.h"
#include "game/CGameObject.h"

extern char g_00521228[];

CBoxNodeComponent::CBoxNodeComponent(CGameObject *gameObject)
{
    m_gameObject = gameObject;
    m_unk_8 = NULL;
    m_unk_C = false;
    m_unk_D = true;
    void *vtable = g_00521228;
    __builtin_memcpy(this, &vtable, sizeof(vtable));
    m_componentBuiltinBox.m_unk_4.X = 0.0f;
    m_componentBuiltinBox.m_unk_4.Y = 0.0f;
    m_componentBuiltinBox.m_unk_4.Z = 0.0f;

    if (!gameObject)
        return;

    if (gameObject->GetSceneNode()) {
        printf("assert %s failed(%d) %s\n", "!m_pObject->GetSceneNode()", 0x10,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Components/Debug/BoxNodeComponent.cpp");
    }

    gameObject->SetSceneNode(new CBoxSceneNode(-1));
}

CBoxNodeComponent::~CBoxNodeComponent()
{
    void *vtable = g_00521228;
    __builtin_memcpy(this, &vtable, sizeof(vtable));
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
