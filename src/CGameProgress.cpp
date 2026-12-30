#include "game/CGameProgress.h"
#include "game/CLevel.h"

char *CGameProgress::GetUid()
{
    return pad_FC;
}

void CGameProgress::SetUid(const char *uid)
{
    size_t length = strlen(uid);
    memcpy(pad_FC, uid, length);
}

void CGameProgress::Reset()
{
    m_unk_0 = -1;
    m_unk_4 = -1;
    m_unk_8 = false;
    memset(pad_9, 0, sizeof(pad_9));
    m_unk_8 = true;

    m_trophyManager.Reset();
    m_upgradesManager.Reset();

    m_unk_EC = 0;
    m_unk_F0 = 0;
    m_unk_F4 = 0;
    m_unk_F8 = 0;
    memset(pad_FC, 0, sizeof(pad_FC));

    for (int i = 0; i < 12; ++i)
        m_weaponStates[i].Reset();
}

CGameProgress::CGameProgress()
{
    if (Singleton[0] != 0) {
        printf("assert %s failed(%d) %s\n", "0 == Singleton", 36,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/GameProgress.cpp");
    }

    Singleton[0] = this;
    Reset();
}

void CGameProgress::AddLevelWeapons()
{
    CWeaponManager::WeaponsState state = m_weaponStates[m_unk_0];
    CLevel::GetLevel()->m_weaponManager->AddWeaponsAndAmmoFromWeaponsState(
        static_cast<CWeaponManager::WeaponsState &&>(state));
}

__attribute__((noinline,optnone)) CWeaponManager::WeaponsState::WeaponsState(const WeaponsState &other)
    : m_unk_0(other.m_unk_0)
{
    for (int i = 0; i < 10; ++i)
        m_unk_C[i] = other.m_unk_C[i];
}
