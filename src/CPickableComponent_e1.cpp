#include "game/CPickableComponent.h"
#include "game/CComponentPickableItem.h"
#include "game/CGameObject.h"
#include "game/CLevel.h"
#include "game/CLuaScriptManager.h"
#include "game/CMemoryStream.h"
#include "game/EnemySoundsManager.h"
#include "game/PlayerComponent.h"
#include "game/VoxSoundManager.h"
#include "game/CWeaponManager.h"
#include "glitch/core/vector3d.h"
#include "glitch/scene/ISceneNode.h"

glitch::scene::ISceneNode *ConstructColladaScene(const char *);

void CPickableComponent::ReInit()
{
    Init();
}

void CPickableComponent::ResetComponent()
{
    Init();
}

void CPickableComponent::ShowBillboardIcon(bool show)
{
    if (!m_sceneNode)
        return;

    if (show) {
        glitch::core::vector3df position(0.0f, 0.0f, 0.0f);
        if (m_gameObject->m_pool) {
            position.Y = 110.0f;
        } else {
            position.Z = 110.0f;
        }
        m_sceneNode->setPosition(position);
        m_sceneNode->setVisible(true);
    } else {
        m_sceneNode->setVisible(false);
    }
}

bool CPickableComponent::IsInPlayerRadius() const
{
    CGameObject *player = CLevel::GetLevel()->GetPlayer();
    const glitch::core::vector3df &playerPosition = player->m_unk_58;
    const glitch::core::vector3df &objectPosition = m_gameObject->m_unk_58;

    float distanceX = playerPosition.X - objectPosition.X;
    float distanceY = playerPosition.Y - objectPosition.Y;
    float distanceZ = playerPosition.Z - objectPosition.Z;
    float distance = __builtin_sqrtf(
        distanceX * distanceX + distanceY * distanceY + distanceZ * distanceZ);
    return distance <= m_componentPickableItem->m_unk_28;
}

void CPickableComponent::PlayPickUpWeaponSound() const
{
    glitch::core::vector3df soundPosition(0.0f, 0.0f, 0.0f);
    if (VoxSoundManager::Singleton == 0) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 61,
               "../../src/IO/Audio/VoxSoundManager.h");
    }
    VoxSoundManager::Singleton->Play("sfx_pickup_weapon", soundPosition, 0, false);

    glitch::core::vector3df playerPosition = CLevel::GetLevel()->GetPlayer()->m_unk_58;
    int playerIndex = CLevel::GetLevel()->GetPlayerComponent()->m_unk_480;
    int weapon = CLevel::GetLevel()->m_unk_E0[playerIndex];
    EnemySoundsManager::GetInstance()->PlayWeaponSound(weapon, playerPosition);
}

void CPickableComponent::SaveLoad(CMemoryStream *stream)
{
    m_unk_24 = stream->ReadInt();
    m_unk_14 = stream->ReadBool();
    bool visible = stream->ReadBool();
    m_unk_20 = stream->ReadInt();
    if (m_sceneNode)
        m_sceneNode->setVisible(visible);
}

void CPickableComponent::SaveSave(CMemoryStream *stream)
{
    stream->WriteInt(m_unk_24);
    stream->WriteBool(m_unk_14);
    bool visible = false;
    if (m_sceneNode)
        visible = (m_sceneNode->m_unk_108 & 1) != 0;
    stream->WriteBool(visible);
    stream->WriteInt(m_unk_20);
}

__attribute__((optnone))
CPickableComponent::~CPickableComponent()
{
    if (m_componentPickableItem && m_componentPickableItem != m_unk_8) {
        delete m_componentPickableItem;
        m_componentPickableItem = 0;
    }
    if (m_sceneNode) {
        m_sceneNode->remove();
        m_sceneNode->drop();
    }
}

void CPickableComponent::Load(CMemoryStream *stream)
{
    if (stream) {
        m_componentPickableItem = new CComponentPickableItem();
        m_componentPickableItem->Load(stream);
    } else {
        m_componentPickableItem = static_cast<CComponentPickableItem *>(m_unk_8);
    }

    if (!m_componentPickableItem) {
        printf("assert %s failed(%d) %s\n", "m_pLocalTemplate", 70,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Components/PickableComponent.cpp");
    }

    if (!m_componentPickableItem->m_unk_34.empty()) {
        m_sceneNode = ConstructColladaScene(m_componentPickableItem->m_unk_34.c_str());
        m_gameObject->GetSceneNode()->addChild(m_sceneNode);
    }
}

void CPickableComponent::UpdateBillboardVisibility()
{
    if (!m_sceneNode)
        return;

    bool visible = true;
    if (m_unk_20 > 0 || m_componentPickableItem->m_unk_4 != 0 ||
        CLevel::s_bHideInterface ||
        CLevel::GetLevel()->GetPlayerComponent()->IsWatchingCinematic() ||
        CLevel::GetLevel()->m_weaponManager->GetWeaponObjectFromID(
            m_componentPickableItem->m_unk_10) != 0) {
        visible = false;
    }

    if ((m_sceneNode->m_unk_108 & 1) != 0) {
        if (!visible)
            m_sceneNode->setVisible(false);
    } else {
        if (visible)
            m_sceneNode->setVisible(true);
    }
}

void CPickableComponent::PlayPickUpAmmoSound() const
{
    glitch::core::vector3df soundPosition(0.0f, 0.0f, 0.0f);
    if (VoxSoundManager::Singleton == 0) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 61,
               "../../src/IO/Audio/VoxSoundManager.h");
    }
    VoxSoundManager::Singleton->Play("sfx_pickup_ammunition", soundPosition, 0, false);
}

CPickableComponent::CPickableComponent(CGameObject *gameObject)
{
    m_gameObject = gameObject;
    m_unk_8 = 0;
    m_unk_C = 0;
    m_unk_D = 1;
    m_unk_14 = false;
    m_sceneNode = 0;
    m_unk_20 = 0;
    m_unk_24 = 0;
}

void CPickableComponent::Init()
{
    char name[128];
    const glitch::core::stringc &script = m_componentPickableItem->m_unk_30;

    if (CLuaScriptManager::Singleton == 0) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 163,
               "../../src/Gameplay/Core/Scripts/LuaScript.h");
    }
    CLuaScriptManager::Singleton->LoadFromBuffer(
        script.c_str(), static_cast<int>(script.length()), "pickable", true);

    sprintf(name, "Obj%d_OnEnter", m_gameObject->m_unk_54);
    if (CLuaScriptManager::Singleton == 0) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 163,
               "../../src/Gameplay/Core/Scripts/LuaScript.h");
    }
    m_unk_18 = CLuaScriptManager::Singleton->GetFuncRef(name);

    ShowBillboardIcon(false);
    m_unk_20 = 2000;
    m_gameObject->SetVisible(true);
    m_gameObject->Enable(true);
    m_unk_24 = m_componentPickableItem->m_unk_20;
}
