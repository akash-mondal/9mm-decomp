#include "glitch/ps/PSConstants.h"
#include "game/CGameProgress.h"
#include "game/CLevel.h"

CWeaponManager::WeaponsState::WeaponsState(const WeaponsState &other)
    : m_unk_0(other.m_unk_0)
{
    for (int i = 0; i < 10; ++i)
        m_unk_C[i] = other.m_unk_C[i];
}

void CGameProgress::AddLevelWeapons()
{
    CWeaponManager::WeaponsState state = m_weaponStates[m_unk_0];
    CLevel::GetLevel()->m_weaponManager->AddWeaponsAndAmmoFromWeaponsState(state);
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

void CGameProgress::Reset()
{
    m_unk_0 = -1;
    m_unk_4 = -1;
    for (int i = 0; i < 12; ++i)
        m_unk_8[i] = false;
    m_unk_8[0] = true;

    m_trophyManager.Reset();
    m_upgradesManager.Reset();

    memset(&m_unk_EC, 0, 16);
    memset(pad_FC, 0, sizeof(pad_FC));

    for (int i = 0; i < 12; ++i)
        m_weaponStates[i].Reset();
}

void CGameProgress::SetUid(const char *uid)
{
    size_t length = strlen(uid);
    memcpy(pad_FC, uid, length);
}

char *CGameProgress::GetUid()
{
    return pad_FC;
}
