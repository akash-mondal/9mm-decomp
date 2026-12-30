#include "glitch/ps/PSConstants.h"
#include "game/CTrophyManager.h"

namespace Menus {

void OnCoinsEarned(int);

}

bool CTrophyManager::SyncValues(bool a1, bool a2, int &a3, int &a4)
{
    if (a1)
    {
        int i = 0;
        while (i != 30)
        {
            bool value = true;
            if (((a4 >> i) & 1) == 0)
                value = m_unk_0[i];
            m_unk_0[i] = value;
            ++i;
        }

        int i3 = 16;
        while (i3 != 24)
        {
            bool value = true;
            if (((a3 >> i3) & 1) == 0)
                value = m_unk_0[i3 + 14];
            m_unk_0[i3 + 14] = value;
            ++i3;
        }

        for (i = 0; i < 30; ++i)
        {
            a4 |= (unsigned int)m_unk_0[i] << i;
        }

        for (i3 = 16; i3 < 24; ++i3)
        {
            a3 |= (unsigned int)m_unk_0[i3 + 14] << i3;
        }
    }
    else if (m_unk_94 || a2)
    {
        for (int i = 0; i < 30; ++i)
        {
            m_unk_0[i] = (a4 >> i) & 1;
        }

        for (int i = 16; i < 24; ++i)
        {
            m_unk_0[i + 14] = (a3 >> i) & 1;
        }

        m_unk_94 = false;
        return false;
    }
    else
    {
        for (int i = 0; i < 30; ++i)
        {
            a4 |= (unsigned int)m_unk_0[i] << i;
        }

        for (int i = 16; i < 24; ++i)
        {
            a3 |= (unsigned int)m_unk_0[i + 14] << i;
        }
    }

    m_unk_94 = false;
    return true;
}

void CTrophyManager::SaveMp(int &a1, int &a2)
{
    a1 = m_unk_50;
    a2 = m_unk_58;
}

void CTrophyManager::LoadMp(int a1, int a2, int a3, int a4, int a5)
{
    m_unk_5C = a1;
    m_unk_50 = a2;
    m_unk_58 = a3;
    m_unk_54 = a4;
    m_unk_60 = a5;
}

void CTrophyManager::OnSpLevelFail()
{
    m_unk_39 = true;
    m_unk_49 = false;
}

void CTrophyManager::OnBulletDamage()
{
    m_unk_40 = 0;
}

void CTrophyManager::OnInterrogationStart()
{
    m_unk_48 = true;
}

void CTrophyManager::OnMpDeath()
{
}

void CTrophyManager::OnFire()
{
    ++m_unk_6C;
}

void CTrophyManager::OnFirePerPellet()
{
    ++m_unk_70;
}

void CTrophyManager::OnHit()
{
    ++m_unk_68;
}

int *CTrophyManager::GetLevelStatistics()
{
    return &m_levelStatistics;
}

std::vector<int> &CTrophyManager::GetAchievementsThisLevel()
{
    return m_achievementsThisLevel;
}

int CTrophyManager::GetTrophyCount()
{
    return 0x26;
}

void CTrophyManager::OnMoneyReceived(int amount)
{
    m_unk_80 += amount;
    Menus::OnCoinsEarned(amount);
}
