#include "glitch/ps/PSConstants.h"
#include "game/CComponentActorsCollision.h"
#include "functions.h"
#include "globals.h"
#include "game/CMemoryStream.h"
#include "game/CActorsCollisionComponent.h"
#include "game/CGameObject.h"
#include "game/CHealthComponent.h"
#include "game/VoxSoundManager.h"
#include <stdio.h>



void CComponentActorsCollision::Load(CMemoryStream *memoryStream)
{
    m_unk_4 = memoryStream->ReadFloat();
    m_unk_8 = memoryStream->ReadFloat();
    m_unk_C = memoryStream->ReadFloat();
}

DEFINED_IN_HEADER(CComponentActorsCollision::~CComponentActorsCollision() {})

CActorsCollisionComponent::CActorsCollisionComponent(CGameObject *gameObject)
    : IComponent(gameObject), m_unk_18(false)
{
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

CActorsCollisionComponent::~CActorsCollisionComponent()
{
    if (m_componentActorsCollision && m_componentActorsCollision != m_unk_8)
        delete m_componentActorsCollision;
}

void CActorsCollisionComponent::Init()
{
    if (m_gameObject->m_healthComponent)
        m_gameObject->m_healthComponent->m_unk_A0.AddComponent(this);
}

void CActorsCollisionComponent::SetCrouching(bool crouching)
{
    m_unk_18 = crouching;

    const glitch::core::vector3df &position = m_gameObject->m_unk_58;
    const char *sound = crouching ? "sfx_mc_crouch_down" : "sfx_mc_crouch_up";
    VoxSoundManager::GetInstance()->Play(sound, position, 0, false);
}

float CActorsCollisionComponent::GetHeight() const
{
    if (m_unk_18)
        return m_componentActorsCollision->m_unk_C;
    return m_componentActorsCollision->m_unk_8;
}

float CActorsCollisionComponent::GetRadius() const
{
    return m_componentActorsCollision->m_unk_4;
}

void CActorsCollisionComponent::OnEvent(int, const void *)
{
}

void CActorsCollisionComponent::Update(int)
{
}

int CActorsCollisionComponent::GetType() const
{
    return 0x10;
}

// place unknown
void CActorsCollisionComponent::onEvent(const IEvent *, const EventManager *)
{
}
