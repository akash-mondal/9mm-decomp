#include "game/CRollingBarrelComponent.h"
#include "game/CMemoryStream.h"
#include "functions.h"
#include "globals.h"
#include "game/CLevel.h"
#include "glitch/scene/ISceneNode.h"

void CRollingBarrelComponent::SaveLoad(CMemoryStream *memoryStream)
{
    SetState(memoryStream->ReadInt());
}

int CRollingBarrelComponent::GetType() const
{
    return 0x3d;
}

void CRollingBarrelComponent::SaveSave(CMemoryStream *memoryStream)
{
    memoryStream->WriteInt(m_unk_14);
}

void CRollingBarrelComponent::Init()
{
    char *text = reinterpret_cast<char **>(m_componentRollingBarrel)[1];
    glitch::scene::ISceneNode *sceneNode = m_gameObject->GetSceneNode();
    m_sceneNode = sceneNode->getSceneNodeFromName(text);
    text = reinterpret_cast<char **>(m_componentRollingBarrel)[3];
    CLevel *level = CLevel::GetLevel();
    m_unk_24 = level->GetPoolIndexForEffect(text);
    SetState(0);
    m_unk_28 = -1;
    m_unk_2C = -1;
}
