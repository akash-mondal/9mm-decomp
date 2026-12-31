#include "glitch/ps/PSConstants.h"
#include "game/PickupManager.h"
#include "game/CLevel.h"
#include "game/CPickableComponent.h"
#include "game/CZone.h"
#include "game/PlayerComponent.h"

void PickupManager::Init()
{
    m_gameObject = NULL;
}

void PickupManager::Reset()
{
    m_gameObject = NULL;
}

void PickupManager::OnScreenPress(int, int)
{
}

void PickupManager::OnScreenRelease(int, int)
{
}

void PickupManager::RemovePickable(CGameObject *gameObject)
{
    m_unk_0.remove(gameObject);
}

void PickupManager::AddPickable(CGameObject *gameObject)
{
    m_unk_0.push_back(gameObject);
}

void PickupManager::SetBillboardsVisible(bool visible)
{
    std::vector<CGameObject *>::iterator it =
        CLevel::GetLevel()->GetPlayer()->m_unk_CC->m_unk_54.begin();
    while (it != CLevel::GetLevel()->GetPlayer()->m_unk_CC->m_unk_54.end()) {
        CPickableComponent *pickable =
            static_cast<CPickableComponent *>((*it)->GetComponent(0x36));
        if (pickable)
            pickable->ShowBillboardIcon(visible);
        ++it;
    }
}

void PickupManager::Update(int)
{
    m_gameObject = NULL;
    if (m_unk_0.empty())
        return;
    if (CLevel::GetLevel()->GetPlayerComponent()->IsWatchingCinematic())
        return;

    float closestDistance = 10000.0f;
    for (std::list<CGameObject *>::iterator it = m_unk_0.begin(); it != m_unk_0.end(); ++it) {
        CGameObject *player = CLevel::GetLevel()->GetPlayer();
        CGameObject *pickable = *it;
        float distance = (pickable->m_unk_58 - player->m_unk_58).getLength();
        if (distance < closestDistance) {
            player = CLevel::GetLevel()->GetPlayer();
            closestDistance = (pickable->m_unk_58 - player->m_unk_58).getLength();
            m_gameObject = pickable;
        }
    }
}

PickupManager::PickupManager()
    : m_unk_C(0)
    , m_unk_10(0)
{
    m_gameObject = NULL;
}

void PickupManager::PickUpLastClosestWeapon()
{
    if (!m_gameObject)
        return;

    CPickableComponent *pickable =
        static_cast<CPickableComponent *>(m_gameObject->GetComponent(0x36));
    if (pickable) {
        pickable->ForcePickupAsWeapon();
        CGameObject *obj = m_gameObject;
        m_unk_0.remove(obj);
    }
}
