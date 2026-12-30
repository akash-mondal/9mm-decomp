#include <stdio.h>

#include "game/CPlaneNodeComponent.h"
#include "game/CPlaneSceneNode.h"

struct CGameObject {
    glitch::scene::ISceneNode *GetSceneNode();
    void SetSceneNode(glitch::scene::ISceneNode *);
};

inline CPlaneNodeComponent::~CPlaneNodeComponent()
{
}

int CPlaneNodeComponent::GetType() const
{
    return 0x41;
}

CPlaneNodeComponent::CPlaneNodeComponent(CGameObject *gameObject)
    : IComponent(gameObject)
{
    if (!gameObject)
        return;

    if (gameObject->GetSceneNode())
        printf("assert %s failed(%d) %s\n", "!m_pObject->GetSceneNode()", 0x10,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Components/Debug/PlaneNodeComponent.cpp");

    CPlaneSceneNode *sceneNode = new CPlaneSceneNode(-1);
    m_gameObject->SetSceneNode(sceneNode);
}

void CPlaneNodeComponent::Load(CMemoryStream *stream)
{
    m_componentBuiltinPlane.Load(stream);
}

void CPlaneNodeComponent::Update(int)
{
}
