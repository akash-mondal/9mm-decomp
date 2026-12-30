#include "game/CWeaponManager.h"
#include "game/CWeaponComponent.h"
#include "game/CComponentWeapon.h"
#include "game/CGameObject.h"


template <>
void std::vector<int>::push_back(const int &) __attribute__((noinline));
template <>
std::vector<int>::~vector() __attribute__((noinline));

void CWeaponManager::SetPlayerObject(CGameObject *player)
{
    m_unk_3C = player;
}

int CWeaponManager::GetNotLoadedAmmo(int type) const
{
    return m_unk_4[type - 1];
}

void CWeaponManager::SetNotLoadedAmmo(int type, int amount)
{
    m_unk_4[type - 1] = amount;
}

CGameObject *CWeaponManager::GetWeaponObjectFromType(int type)
{
    for (std::vector<CGameObject *>::iterator it = m_unk_28.begin(); it != m_unk_28.end(); ++it) {
        IComponent *component = (*it)->GetComponent(0x1e);
        if (component && static_cast<CWeaponComponent *>(component)->m_componentWeapon->m_unk_4 == type)
            return *it;
    }
    return 0;
}

IComponent *CWeaponManager::GetWeaponComponentFromType(int type)
{
    for (std::vector<CGameObject *>::iterator it = m_unk_28.begin(); it != m_unk_28.end(); ++it) {
        IComponent *component = (*it)->GetComponent(0x1e);
        if (component && static_cast<CWeaponComponent *>(component)->m_componentWeapon->m_unk_4 == type)
            return component;
    }
    return 0;
}

CWeaponComponent *CWeaponManager::GetWeaponComponent(int index) const
{
    return static_cast<CWeaponComponent *>(m_unk_28[index]->GetComponent(0x1e));
}

IComponent *CWeaponManager::GetCurrentWeaponComponent() const
{
    if (m_unk_34)
        return m_unk_34->GetComponent(0x1e);
    return 0;
}

void CWeaponManager::StopAllWeaponSounds()
{
    for (std::vector<CGameObject *>::iterator it = m_unk_28.begin(); it != m_unk_28.end(); ++it) {
        CWeaponComponent *component = static_cast<CWeaponComponent *>((*it)->GetComponent(0x1e));
        if (component && component->ShootSoundLoops())
            component->StopPlayingShootSound(true);
    }
}

CGameObject *CWeaponManager::GetWeaponObjectFromID(int id)
{
    for (int type = 0; type < 7; ++type) {
        CGameObject *weapon = GetWeaponObjectFromType(type);
        if (!weapon)
            continue;
        CWeaponComponent *component = static_cast<CWeaponComponent *>(weapon->GetComponent(0x1e));
        if (component && component->GetWeaponID() == id)
            return weapon;
    }
    return 0;
}

int CWeaponManager::GetWeaponCount() const
{
    return m_unk_28.size();
}

int CWeaponManager::GetCurrentWeaponIndex() const
{
    volatile int count = static_cast<int>(m_unk_28.size());
    for (int i = 0; i != count; ++i) {
        if (m_unk_34 == m_unk_28[i])
            return i;
    }
    return -1;
}

bool CWeaponManager::NextWeaponIsSniper() const
{
    if (m_unk_38) {
        CWeaponComponent *component = static_cast<CWeaponComponent *>(m_unk_38->GetComponent(0x1e));
        if (component)
            return component->m_componentWeapon->m_unk_4 == 5;
    }
    return false;
}

std::vector<int> CWeaponManager::GetWeaponIDs()
{
    std::vector<int> ids;
    for (int type = 1; type < 7; ++type) {
        IComponent *component = GetWeaponComponentFromType(type);
        if (component)
            ids.push_back(static_cast<CWeaponComponent *>(component)->GetWeaponID());
    }
    return ids;
}

