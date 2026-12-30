#include "game/CCylinderNodeComponent.h"
#include "game/CMemoryStream.h"
#include "functions.h"
#include "globals.h"
#include "game/CCylinderSceneNode.h"
#include "game/CGameObject.h"

void CCylinderNodeComponent::Load(CMemoryStream *memoryStream)
{
    m_componentBuiltinCylinder.Load(memoryStream);
}

int CCylinderNodeComponent::GetType() const
{
    return 0x42;
}

void CCylinderNodeComponent::Update(int value)
{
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
