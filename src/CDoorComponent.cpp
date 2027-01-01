#include "game/CComponentDoor.h"
#include "functions.h"
#include "globals.h"
#include "game/CMemoryStream.h"
#include "game/CDoorComponent.h"
#include "game/GlobalEventManager.h"
#include "game/CGameObject.h"
#include "game/CAnimationComponent.h"
#include "game/CInteractiveComponent.h"
#include "game/CCollisionComponent.h"
#include "game/CLevel.h"
#include "game/PlayerComponent.h"
#include "game/CZonesManager.h"
#include "game/CZonePortal.h"
#include "game/CLuaScriptManager.h"
#include "game/VoxSoundManager.h"
#include "glitch/scene/ISceneNode.h"

enum { EVENT_OBJECT_REMOVED = 0x25 };

struct EvObjectRemoved : IEvent {
    CGameObject *m_gameObject; // +0x8
};

static inline CCollisionComponent *InitDoorLinkedObject(CDoorComponent *door, CGameObject *object)
{
    if (object) {
        CCollisionComponent *collision = static_cast<CCollisionComponent *>(object->GetComponent(0xe));
        object->SetPosition(door->m_gameObject->m_unk_58);
        object->SetScale(door->m_gameObject->m_scale);
        object->SetRotation(door->m_gameObject->m_unk_64);
        if (collision)
            collision->m_unk_50 = false;
        return collision;
    }
    return 0;
}

DEFINED_IN_HEADER(CComponentDoor::~CComponentDoor() {})

void CComponentDoor::Load(CMemoryStream *memoryStream)
{
    m_unk_4 = memoryStream->ReadInt();
    memoryStream->ReadString(m_unk_8);
    memoryStream->ReadString(m_unk_C);
    memoryStream->ReadString(m_unk_10);
    memoryStream->ReadString(m_unk_14);
    m_unk_18 = memoryStream->ReadChar() != '\0';
    m_unk_19 = memoryStream->ReadChar() != '\0';
    m_unk_1A = memoryStream->ReadChar() != '\0';
    m_unk_1B = memoryStream->ReadChar() != '\0';
    memoryStream->ReadString(m_unk_1C);
    memoryStream->ReadString(m_unk_20);
    m_unk_24 = memoryStream->ReadInt();
    m_unk_28 = memoryStream->ReadInt();
}

CDoorComponent::~CDoorComponent()
{
    if (m_componentDoor != NULL && m_componentDoor != m_unk_8)
        delete m_componentDoor;

    GlobalEventManager::GetInstance()->detach(0x25, this);
}

CDoorComponent::CDoorComponent(CGameObject *gameObject)
    : IComponent(gameObject), m_componentDoor(NULL)
{
    m_unk_34 = NULL;
    m_unk_38 = NULL;
    m_isEnabled = true;
    m_isOpened = false;
    m_isLocked = false;

    GlobalEventManager::GetInstance()->attach(0x25, this);
}

void CDoorComponent::Init()
{
    m_unk_30 = false;
    SetOpened(m_componentDoor->m_unk_18, false, true, false);

    m_isLocked = m_componentDoor->m_unk_19;
    m_isEnabled = m_componentDoor->m_unk_1A;
    m_gameObject->m_interactiveComponent->Enable(m_isEnabled);
    m_isAutoClosed = m_componentDoor->m_unk_1B;
    m_gameObject->m_componentListenerArray.AddComponent(this);

    CGameObject *object = CLevel::GetLevel()->FindObject(m_componentDoor->m_unk_24);
    CCollisionComponent *col = 0;
    if (object) {
        col = static_cast<CCollisionComponent *>(object->GetComponent(14));
        object->SetPosition(m_gameObject->GetPosition());
        object->SetScale(m_gameObject->GetScale());
        object->SetRotation(m_gameObject->m_unk_64);
    }
    m_unk_34 = col;
    if (col)
        col->m_unk_50 = 0;

    object = CLevel::GetLevel()->FindObject(m_componentDoor->m_unk_28);
    col = 0;
    if (object) {
        col = static_cast<CCollisionComponent *>(object->GetComponent(14));
        object->SetPosition(m_gameObject->GetPosition());
        object->SetScale(m_gameObject->GetScale());
        object->SetRotation(m_gameObject->m_unk_64);
    }
    m_unk_38 = col;
    if (col)
        col->m_unk_50 = 0;
}

void CDoorComponent::Update(int)
{
    if (m_isAutoClosed && m_isOpened) {
        CGameObject *player = CLevel::GetLevel()->GetPlayer();
        float doorZ = m_gameObject->m_unk_58.Z;
        float offsetZ = doorZ - player->m_unk_58.Z;
        float doorY = m_gameObject->m_unk_58.Y;
        float offsetY = doorY - player->m_unk_58.Y;
        float doorX = m_gameObject->m_unk_58.X;
        float offsetX = doorX - player->m_unk_58.X;
        if (offsetX * offsetX + offsetY * offsetY + offsetZ * offsetZ >= 90000.0f) {
            float dot = offsetX * player->m_unk_A8.X + offsetY * player->m_unk_A8.Y + offsetZ * player->m_unk_A8.Z;
            if (dot < 0.0f)
                SetOpened(false, false, false, true);
        }
    }

    m_gameObject->m_interactiveComponent->Enable(m_isEnabled && !m_isOpened);

    const bool portalOpen = m_isOpened || !m_gameObject->m_animationComponent->IsAnimationFinished();

    int portalId = m_unk_18;
    if (portalId > 0) {
        if (CZonesManager::Singleton == 0)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 86, "../../src/Gameplay/Core/Zones/ZonesManager.h");
        CZonePortal *portal = CZonesManager::Singleton->FindPortal(portalId);
        portal->m_unk_C = portalOpen;
    }
}

void CDoorComponent::Interact(CGameObject *interactor)
{
    if (m_isLocked) {
        m_gameObject->m_interactiveComponent->Unavailable();
        m_gameObject->m_interactiveComponent->SetState(CInteractiveComponent::EINTERACTIVE_ICON_STATE_2);
    } else if (!m_isOpened) {
        bool playerInFront = false;
        if (interactor)
            playerInFront = (interactor->m_unk_58 - m_gameObject->m_unk_58).dotProduct(m_gameObject->m_unk_A8) < 0.0f;

        PlayerComponent *playerComponent = CLevel::GetLevel()->GetPlayerComponent();
        char script[512];
        if (playerComponent->m_unk_3B0) {
            sprintf(script,
                "function kickDoor ()\n"
                "PlayMCBlockingAnimation(\"%s\")\n"
                "Wait(%d)\n"
                "DoorOpen(%d, %s, %s)\n"
                "end\n"
                "StartInNewThread(kickDoor)\n",
                "mc_open_door", 700, m_gameObject->m_unk_54, "true",
                playerInFront ? "true" : "false");
        } else {
            sprintf(script,
                "function kickDoor ()\n"
                "PlayMCBlockingAnimation(\"%s\")\n"
                "Wait(%d)\n"
                "PlaySoundAtPosition(\"%s, %f, %f, %f\")\n"
                "DoorOpen(%d, %s, %s)\n"
                "end\n"
                "StartInNewThread(kickDoor)\n",
                "mc_open_door_kick", 700, "sfx_smash_wood_door",
                m_gameObject->m_unk_58.X, m_gameObject->m_unk_58.Y, m_gameObject->m_unk_58.Z,
                m_gameObject->m_unk_54, "true",
                playerInFront ? "true" : "false");
        }

        if (CLuaScriptManager::Singleton == 0)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 163, "../../src/Gameplay/Core/Scripts/LuaScript.h");
        CLuaScriptManager::Singleton->LoadFromString(script);
    } else {
        SetOpened(false, false, false, true);
    }
}

void CDoorComponent::SetOpened(bool opened, bool front, bool instant, bool playSound)
{
    m_isOpened = opened;
    if (opened) {
        m_unk_30 = front;
        if (m_unk_34)
            m_unk_34->m_unk_50 = front;
        if (m_unk_38)
            m_unk_38->m_unk_50 = !m_unk_30;

        const char *animName = front ? m_unk_1C.c_str() : m_unk_24.c_str();
        m_gameObject->m_animationComponent->PlayAnimation(animName, 0);
        if (m_gameObject->m_animationComponent->m_unk_14)
            m_gameObject->m_animationComponent->m_controllers[0].m_unk_34 = false;

        if (instant) {
            CAnimationComponent *animation = m_gameObject->m_animationComponent;
            animation->m_controllers[0].m_unk_3C = animation->m_controllers[0].m_unk_2C;
        } else {
            m_gameObject->m_interactiveComponent->Activate();
            glitch::scene::ISceneNode *sceneNode = m_gameObject->GetSceneNode();
            const glitch::core::aabbox3df &bounds = sceneNode->getTransformedBoundingBox();
            glitch::core::aabbox3df area = bounds;
            area.MinEdge.X -= 10.0f;
            area.MinEdge.Y -= 10.0f;
            area.MinEdge.Z -= 10.0f;
            area.MaxEdge.X += 10.0f;
            area.MaxEdge.Y += 10.0f;
            area.MaxEdge.Z += 10.0f;
            CLevel::GetLevel()->FreeEffectsInArea(area);
        }

        if (playSound) {
            const char *soundName = m_componentDoor->m_unk_1C.c_str();
            if (VoxSoundManager::Singleton == 0)
                printf("assert %s failed(%d) %s\n", "0 != Singleton", 61, "../../src/IO/Audio/VoxSoundManager.h");
            if (VoxSoundManager::Singleton->SoundIs3D(soundName)) {
                CGameObject *object = m_gameObject;
                const char *playName = m_componentDoor->m_unk_1C.c_str();
                if (VoxSoundManager::Singleton == 0)
                    printf("assert %s failed(%d) %s\n", "0 != Singleton", 61, "../../src/IO/Audio/VoxSoundManager.h");
                VoxSoundManager::Singleton->Play(playName, object->m_unk_58, 0, false);
            } else {
                const glitch::core::vector3df &soundPos = glitch::core::vector3df(0.0f, 0.0f, 0.0f);
                const char *playName = m_componentDoor->m_unk_1C.c_str();
                if (VoxSoundManager::Singleton == 0)
                    printf("assert %s failed(%d) %s\n", "0 != Singleton", 61, "../../src/IO/Audio/VoxSoundManager.h");
                VoxSoundManager::Singleton->Play(playName, soundPos, 0, false);
            }
        }
    } else {
        if (m_unk_34)
            m_unk_34->m_unk_50 = false;
        if (m_unk_38)
            m_unk_38->m_unk_50 = false;

        const char *animName = m_unk_30 ? m_unk_20.c_str() : m_unk_28.c_str();
        m_gameObject->m_animationComponent->PlayAnimation(animName, 0);
        if (m_gameObject->m_animationComponent->m_unk_14)
            m_gameObject->m_animationComponent->m_controllers[0].m_unk_34 = false;

        if (instant) {
            CAnimationComponent *animation = m_gameObject->m_animationComponent;
            animation->m_controllers[0].m_unk_3C = animation->m_controllers[0].m_unk_2C;
        } else {
            m_gameObject->m_interactiveComponent->Deactivate();
        }

        if (playSound) {
            const char *soundName = m_componentDoor->m_unk_20.c_str();
            if (VoxSoundManager::Singleton == 0)
                printf("assert %s failed(%d) %s\n", "0 != Singleton", 61, "../../src/IO/Audio/VoxSoundManager.h");
            if (VoxSoundManager::Singleton->SoundIs3D(soundName)) {
                CGameObject *object = m_gameObject;
                const char *playName = m_componentDoor->m_unk_20.c_str();
                if (VoxSoundManager::Singleton == 0)
                    printf("assert %s failed(%d) %s\n", "0 != Singleton", 61, "../../src/IO/Audio/VoxSoundManager.h");
                VoxSoundManager::Singleton->Play(playName, object->m_unk_58, 0, false);
            } else {
                const glitch::core::vector3df &soundPos = glitch::core::vector3df(0.0f, 0.0f, 0.0f);
                const char *playName = m_componentDoor->m_unk_20.c_str();
                if (VoxSoundManager::Singleton == 0)
                    printf("assert %s failed(%d) %s\n", "0 != Singleton", 61, "../../src/IO/Audio/VoxSoundManager.h");
                VoxSoundManager::Singleton->Play(playName, soundPos, 0, false);
            }
        }
    }
}

void CDoorComponent::Load(CMemoryStream *stream)
{
    if (stream != NULL)
    {
        m_componentDoor = new CComponentDoor();
        m_componentDoor->Load(stream);
    }
    else
    {
        m_componentDoor = static_cast<CComponentDoor *>(m_unk_8);
    }

    if (m_componentDoor == NULL)
        printf("assert %s failed(%d) %s\n",
               "m_pLocalTemplate", 87,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Components/DoorComponent.cpp");

    m_unk_18 = m_componentDoor->m_unk_4;
    m_unk_1C.assign(m_componentDoor->m_unk_8);
    m_unk_20.assign(m_componentDoor->m_unk_C);
    m_unk_24.assign(m_componentDoor->m_unk_10);
    m_unk_28.assign(m_componentDoor->m_unk_14);
}

void CDoorComponent::SaveSave(CMemoryStream *memoryStream)
{
    memoryStream->Write(m_isOpened);
    memoryStream->Write(m_isLocked);
    memoryStream->Write(m_isEnabled);
    memoryStream->Write(m_isAutoClosed);
    memoryStream->Write(m_unk_30);
}

void CDoorComponent::SaveLoad(CMemoryStream *memoryStream)
{
    memoryStream->Read(m_isOpened);
    memoryStream->Read(m_isLocked);
    memoryStream->Read(m_isEnabled);
    memoryStream->Read(m_isAutoClosed);
    memoryStream->Read(m_unk_30);
}

bool CDoorComponent::IsAutoClosed()
{
    return m_isAutoClosed;
}

bool CDoorComponent::IsEnabled()
{
    return m_isEnabled;
}

bool CDoorComponent::IsLocked()
{
    return m_isLocked;
}

bool CDoorComponent::IsOpened()
{
    return m_isOpened;
}

void CDoorComponent::SetAutoClosed(bool value)
{
    m_isAutoClosed = value;
}

void CDoorComponent::SetLocked(bool value)
{
    m_isLocked = value;
}

void CDoorComponent::OnEvent(int value, const void *data)
{
}

void CDoorComponent::ReInit()
{
}

int CDoorComponent::GetType() const
{
    return 0x2b;
}

void CDoorComponent::ResetComponent()
{
    m_isEnabled = 1;
    m_isOpened = 0;
    m_isLocked = 0;
}

void CDoorComponent::SetEnabled(bool enabled)
{
    m_isEnabled = enabled;
    m_gameObject->m_interactiveComponent->Enable(enabled);
}

// forgets a collision component whose object goes away
static inline bool BelongsTo(const CCollisionComponent *component, const CGameObject *object)
{
    return component && object == component->m_gameObject;
}

void CDoorComponent::onEvent(const IEvent *event, const EventManager *)
{
    if (event->m_unk_4 == EVENT_OBJECT_REMOVED) {
        const CGameObject *object = static_cast<const EvObjectRemoved *>(event)->m_gameObject;
        if (BelongsTo(m_unk_38, object))
            m_unk_38 = 0;
        else if (BelongsTo(m_unk_34, object))
            m_unk_34 = 0;
    }
}
