#include "game/CComponentPickableItem.h"
#include "game/CMemoryStream.h"
#include "game/CPickableComponent.h"
#include "game/CGameObject.h"
#include "game/CLevel.h"
#include "game/MpManager.h"
#include "game/FlashManager.h"
#include "game/CGameProgress.h"
#include "game/CLuaScriptManager.h"
#include "Menus/HudState.h"
#include "game/EnemySoundsManager.h"
#include "game/PlayerComponent.h"
#include "game/VoxSoundManager.h"
#include "game/CWeaponManager.h"
#include "glitch/core/vector3d.h"
#include "glitch/scene/ISceneNode.h"
#include <cstdio>

glitch::scene::ISceneNode *ConstructColladaScene(const char *);

enum { PICKABLE_WEAPON = 0, PICKABLE_AMMO = 1 };
enum { PLAYER_STATE_DEAD = 9 };

DEFINED_IN_HEADER(CComponentPickableItem::~CComponentPickableItem() {})

void CComponentPickableItem::Load(CMemoryStream *memoryStream)
{
    m_unk_4 = memoryStream->ReadInt();
    m_unk_8 = memoryStream->ReadInt();
    m_unk_C = memoryStream->ReadInt();
    m_unk_10 = memoryStream->ReadInt();
    m_unk_14 = memoryStream->ReadInt();
    memoryStream->ReadString(m_unk_18);
    memoryStream->ReadString(m_unk_1C);
    m_unk_20 = memoryStream->ReadInt();
    m_unk_24 = memoryStream->ReadInt();
    m_unk_28 = memoryStream->ReadFloat();
    memoryStream->ReadString(m_unk_2C);
    memoryStream->ReadString(m_unk_30);
    memoryStream->ReadString(m_unk_34);
}

static inline int GetVoice(const PlayerComponent *player)
{
    const int index = player->m_unk_480;
    return CLevel::GetLevel()->m_unk_E0[index];
}

void CPickableComponent::Enable(bool enabled)
{
    m_unk_D = enabled;
}

int CPickableComponent::GetType() const
{
    return 0x36;
}

void CPickableComponent::ForcePickupAsWeapon()
{
    if (m_componentPickableItem->m_unk_4 != 0 &&
        !MpManager::GetInstance()->IsMultiplayerGame())
        return;

    if (!MpManager::GetInstance()->IsMultiplayerGame()) {
        CLevel::GetLevel()->m_weaponManager->PickUpWeapon(m_componentPickableItem->m_unk_10, true);
        PlayPickUpWeaponSound();
    } else if (CLevel::GetLevel()->m_weaponManager->GetWeaponObjectFromID(
                   m_componentPickableItem->m_unk_10) == 0) {
        CLevel::GetLevel()->m_weaponManager->PickUpWeaponMP(m_componentPickableItem->m_unk_10);
        PlayPickUpWeaponSound();
    }

    if (m_componentPickableItem->m_unk_20 > 0 && m_unk_24 > 0) {
        CLevel::GetLevel()->m_weaponManager->PickupAmmo(m_componentPickableItem->m_unk_C,
                                                       m_componentPickableItem->m_unk_20);
        static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())
            ->PickNotify(m_componentPickableItem->m_unk_14, m_unk_24);
    }

    int scriptId = m_unk_18;
    if (scriptId != -1) {
        CLuaScriptManager::GetInstance()->StartFunction(scriptId, 0, 0);
    }

    Remove();

    CGameProgress::GetInstance()->m_trophyManager.OnWeaponPickup(m_gameObject->m_unk_7C);
}

void CPickableComponent::Remove()
{
    ShowBillboardIcon(false);

    if (MpManager::Singleton == 0) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6e,
               "../../src/MultiplayerManager/MpManager.h");
    }
    if (MpManager::Singleton->IsMultiplayerGame()) {
        if (MpManager::Singleton == 0) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6e,
                   "../../src/MultiplayerManager/MpManager.h");
        }
        if (MpManager::Singleton->IsServer()) {
            CLevel::GetLevel()->RemoveReplicatedObjectFromQueue(m_gameObject->m_unk_54);
        }
    }

    m_gameObject->SetVisible(false);
    m_gameObject->Enable(false);
    m_gameObject->ReqInvalidate();
}

void CPickableComponent::Init()
{
    CLuaScriptManager::GetInstance()->LoadFromBuffer(
        m_componentPickableItem->m_unk_30.c_str(), m_componentPickableItem->m_unk_30.length(), "pickable", true);

    char name[128];
    sprintf(name, "Obj%d_OnEnter", m_gameObject->m_unk_54);
    m_unk_18 = CLuaScriptManager::GetInstance()->GetFuncRef(name);

    ShowBillboardIcon(false);
    m_unk_20 = 2000;
    m_gameObject->SetVisible(true);
    m_gameObject->Enable(true);
    m_unk_24 = m_componentPickableItem->m_unk_20;
}

CPickableComponent::CPickableComponent(CGameObject *gameObject)
    : IComponent(gameObject)
    , m_unk_14(false)
    , m_sceneNode(0)
    , m_unk_20(0)
    , m_unk_24(0)
{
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

    if (m_componentPickableItem->m_unk_34.length() != 0) {
        m_sceneNode = ConstructColladaScene(m_componentPickableItem->m_unk_34.c_str());
        m_gameObject->GetSceneNode()->addChild(m_sceneNode);
    }
}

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

void CPickableComponent::SaveLoad(CMemoryStream *stream)
{
    m_unk_24 = stream->ReadInt();
    m_unk_14 = stream->ReadBool();
    bool visible = stream->ReadBool();
    m_unk_20 = stream->ReadInt();
    if (m_sceneNode)
        m_sceneNode->setVisible(visible);
}

void CPickableComponent::PlayPickUpWeaponSound() const
{
    VoxSoundManager::GetInstance()->Play("sfx_pickup_weapon", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);

    EnemySoundsManager::GetInstance()->PlayWeaponSound(
        GetVoice(CLevel::GetLevel()->GetPlayerComponent()), CLevel::GetLevel()->GetPlayer()->m_unk_58);
}

bool CPickableComponent::IsInPlayerRadius() const
{
    const glitch::core::vector3df playerPosition = CLevel::GetLevel()->GetPlayer()->m_unk_58;
    return (playerPosition - m_gameObject->m_unk_58).getLength() <= m_componentPickableItem->m_unk_28;
}

void CPickableComponent::ShowBillboardIcon(bool show)
{
    if (!m_sceneNode)
        return;

    if (show) {
        const glitch::core::vector3df position = m_gameObject->m_pool
            ? glitch::core::vector3df(0.0f, 110.0f, 0.0f)
            : glitch::core::vector3df(0.0f, 0.0f, 110.0f);
        m_sceneNode->setPosition(position);
        m_sceneNode->setVisible(true);
    } else {
        m_sceneNode->setVisible(false);
    }
}

void CPickableComponent::ResetComponent()
{
    Init();
}

void CPickableComponent::ReInit()
{
    Init();
}

void CPickableComponent::Update(int deltaTime)
{
    UpdateBillboardVisibility();

    if (m_gameObject->m_pool)
        m_gameObject->SetRotation(glitch::core::vector3df(90.0f, 0.0f, 0.0f));

    if (m_unk_20 > 0) {
        m_unk_20 -= deltaTime;
        if (m_unk_20 <= 0) {
            ShowBillboardIcon(MpManager::GetInstance()->IsMultiplayerGame()
                || !CLevel::GetLevel()->m_weaponManager->GetWeaponObjectFromID(m_componentPickableItem->m_unk_10));
        }
    }

    if (m_unk_14) {
        if (!IsInPlayerRadius()) {
            CLevel::GetLevel()->m_pickupManager.RemovePickable(m_gameObject);
            m_unk_14 = false;
        }
        return;
    }

    if (!IsInPlayerRadius())
        return;
    if (CLevel::GetLevel()->GetPlayerComponent()->m_unk_180 == PLAYER_STATE_DEAD)
        return;

    m_unk_14 = true;
    switch (m_componentPickableItem->m_unk_4) {
    case PICKABLE_WEAPON:
        if (!MpManager::GetInstance()->IsMultiplayerGame() && m_unk_24 > 0) {
            CLevel::GetLevel()->m_weaponManager->PickupAmmo(m_componentPickableItem->m_unk_C, m_componentPickableItem->m_unk_20);
            static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->PickNotify(m_componentPickableItem->m_unk_14, m_unk_24);
            PlayPickUpAmmoSound();
            m_unk_24 = 0;
        }
        if (CLevel::GetLevel()->m_weaponManager->GetWeaponObjectFromID(m_componentPickableItem->m_unk_10)) {
            if (MpManager::GetInstance()->IsMultiplayerGame()) {
                if (CLevel::GetLevel()->GetPlayer()->IsDead())
                    return;
                const int objectId = m_gameObject->m_unk_54;
                MpManager::GetInstance()->MP_AddPickUpItemMessage(MpManager::GetInstance()->m_unk_4, objectId);
            } else {
                if (m_unk_18 != -1)
                    CLuaScriptManager::GetInstance()->StartFunction(m_unk_18, 0, 0);
                Remove();
            }
        } else {
            if (!CLevel::GetLevel()->m_weaponManager->GetWeaponObjectFromType(m_componentPickableItem->m_unk_8)) {
                if (!MpManager::GetInstance()->IsMultiplayerGame()) {
                    ForcePickupAsWeapon();
                    return;
                }
            }
            CLevel::GetLevel()->m_pickupManager.AddPickable(m_gameObject);
        }
        break;
    case PICKABLE_AMMO:
        if (!MpManager::GetInstance()->IsMultiplayerGame()) {
            CLevel::GetLevel()->m_weaponManager->PickupAmmo(m_componentPickableItem->m_unk_C, m_componentPickableItem->m_unk_20);
            static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->PickNotify(m_componentPickableItem->m_unk_14, m_unk_24);
            PlayPickUpAmmoSound();
            if (m_unk_18 != -1)
                CLuaScriptManager::GetInstance()->StartFunction(m_unk_18, 0, 0);
            Remove();
        }
        break;
    }
}
