#include "game/CActorsCollisionComponent.h"
#include "game/CComponentActorsCollision.h"
#include "game/CGameObject.h"
#include "game/CHealthComponent.h"
#include "game/CMemoryStream.h"
#include "game/VoxSoundManager.h"
#include <stdio.h>

extern void *g_00520f48;
extern void *g_00520f90;

int CActorsCollisionComponent::GetType() const
{
    return 0x10;
}

void CActorsCollisionComponent::Update(int)
{
}

void CActorsCollisionComponent::OnEvent(int, const void *)
{
}

__attribute__((optnone))
void CActorsCollisionComponent::onEvent(const IEvent *, const EventManager *)
{
}

float CActorsCollisionComponent::GetRadius() const
{
    return m_componentActorsCollision->m_unk_4;
}

float CActorsCollisionComponent::GetHeight() const
{
    if (m_unk_18)
        return m_componentActorsCollision->m_unk_C;
    return m_componentActorsCollision->m_unk_8;
}

void CActorsCollisionComponent::SetCrouching(bool crouching)
{
    m_unk_18 = crouching;

    const char *sound = crouching ? "sfx_mc_crouch_down" : "sfx_mc_crouch_up";
    if (VoxSoundManager::Singleton == 0) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 61,
               "../../src/IO/Audio/VoxSoundManager.h");
    }
    VoxSoundManager::Singleton->Play(sound, m_gameObject->m_unk_58, 0, false);
}

void CActorsCollisionComponent::Init()
{
    if (m_gameObject->m_healthComponent)
        m_gameObject->m_healthComponent->m_unk_A0.AddComponent(this);
}

CActorsCollisionComponent::~CActorsCollisionComponent()
{
    *reinterpret_cast<void **>(this) = &g_00520f48;
    *reinterpret_cast<void **>(static_cast<IEventRecv *>(this)) = &g_00520f90;

    if (m_componentActorsCollision && m_componentActorsCollision != m_unk_8)
        delete m_componentActorsCollision;
}

void CActorsCollisionComponent::Load(CMemoryStream *stream)
{
    if (stream) {
        m_componentActorsCollision = new CComponentActorsCollision();
        m_componentActorsCollision->Load(stream);
    } else {
        m_componentActorsCollision =
            static_cast<CComponentActorsCollision *>(m_unk_8);
    }
}

CActorsCollisionComponent::CActorsCollisionComponent(CGameObject *gameObject)
{
    IComponent::m_gameObject = gameObject;
    IComponent::m_unk_8 = 0;
    IComponent::m_unk_C = false;
    IComponent::m_unk_D = true;
    *reinterpret_cast<void **>(this) = &g_00520f48;
    *reinterpret_cast<void **>(static_cast<IEventRecv *>(this)) = &g_00520f90;
    m_unk_18 = false;
}
