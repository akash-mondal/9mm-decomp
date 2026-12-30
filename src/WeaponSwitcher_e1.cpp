#include "game/WeaponSwitcher.h"
#include "game/CBulletTime.h"
#include "game/CGameSettings.h"
#include <stdio.h>

void WeaponSwitcher::ProcessTouch(int, int)
{
}

void WeaponSwitcher::ProcessMove(int, int)
{
}

void WeaponSwitcher::ProcessRelease(int, int)
{
}

void WeaponSwitcher::Init(CWeaponManager *weaponManager)
{
    m_weaponManager = weaponManager;
    m_unk_B8 = m_unk_10.m_unk_4 + (m_unk_10.m_unk_C - m_unk_10.m_unk_4) / 2;
}

bool WeaponSwitcher::IsPointIn(int x, int y) const
{
    return x >= m_unk_10.m_unk_0 && y >= m_unk_10.m_unk_4 &&
           x <= m_unk_10.m_unk_8 && y <= m_unk_10.m_unk_C;
}

void WeaponSwitcher::UpdatePositions()
{
    int unused;
    for (std::vector<SWeapon>::iterator weapon = m_unk_98.begin();
         weapon != m_unk_98.end(); ++weapon)
    {
        weapon->pad_0.GetPosition(weapon->m_unk_28, unused);
    }
}

void WeaponSwitcher::InterpolateTo(int weaponIndex)
{
    int positionX;
    int positionY;
    m_unk_98[weaponIndex].pad_0.GetPosition(positionX, positionY);
    m_unk_AC = m_unk_10.m_unk_0 - positionX +
               (m_unk_10.m_unk_8 - m_unk_10.m_unk_0) / 2;
    UpdatePositions();
}

void WeaponSwitcher::Hide()
{
    m_unk_20.SetVisible(false);
    m_unk_48.SetVisible(false);
    for (std::vector<SWeapon>::iterator weapon = m_unk_98.begin();
         weapon != m_unk_98.end(); ++weapon)
    {
        weapon->pad_0.SetVisible(false);
    }
}

void WeaponSwitcher::Show()
{
    m_unk_20.SetVisible(true);
    m_unk_48.SetVisible(m_unk_98.size() > 1);
    for (std::vector<SWeapon>::iterator weapon = m_unk_98.begin();
         weapon != m_unk_98.end(); ++weapon)
    {
        weapon->pad_0.SetVisible(true);
    }
}

void WeaponSwitcher::SwitchToNextWeapon()
{
    if (CBulletTime::Singleton == 0)
    {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 16,
               "../../src/Game/Gameplay/BulletTime.h");
    }
    if (CBulletTime::Singleton->IsActive())
        return;

    ++m_unk_A8;
    if (m_unk_A8 > m_unk_98.size() - 1)
        m_unk_A8 = 0;
    InterpolateTo(m_unk_A8);
}

void WeaponSwitcher::SwitchTo(int weaponId)
{
    for (std::vector<SWeapon>::iterator weapon = m_unk_98.begin();
         weapon != m_unk_98.end(); ++weapon)
    {
        if (weapon->m_unk_30 == weaponId)
        {
            m_unk_A8 = static_cast<int>(weapon - m_unk_98.begin());
            InterpolateTo(m_unk_A8);
            return;
        }
    }
}

void WeaponSwitcher::Move(int deltaX, int)
{
    for (std::vector<SWeapon>::iterator weapon = m_unk_98.begin();
         weapon != m_unk_98.end(); ++weapon)
    {
        weapon->pad_0.SetPosition(deltaX + weapon->m_unk_28, m_unk_B8);
    }
}

void WeaponSwitcher::OnStateChange(FlashEventableObject::eState)
{
    if (CGameSettings::Singleton == 0)
    {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 53,
               "../../src/GameSettings.h");
    }
    if (CGameSettings::Singleton->m_unk_12 &&
        m_unk_4 != E_STATE_1 && m_unk_4 != E_STATE_4)
    {
        return;
    }

    switch (m_unk_4)
    {
    case E_STATE_0:
        Show();
        m_unk_20.GotoFrame("activated", false);
        m_unk_48.GotoFrame("activated", false);
        for (std::vector<SWeapon>::iterator weapon = m_unk_98.begin();
             weapon != m_unk_98.end(); ++weapon)
        {
            weapon->pad_0.GotoFrame("activated", false);
        }
        break;
    case E_STATE_1:
    case E_STATE_4:
        Hide();
        break;
    case E_STATE_3:
        SetState(0);
        break;
    default:
        break;
    }
}

int WeaponSwitcher::FindIndexAfterRelease() const
{
    int firstX = 0;
    int firstY = 0;
    m_unk_98.front().pad_0.GetPosition(firstX, firstY);
    int index = 0;
    if (firstX <= m_unk_10.m_unk_0)
    {
        int lastX = 0;
        int lastY = 0;
        m_unk_98.back().pad_0.GetPosition(lastX, lastY);
        lastX = lastX + m_unk_10.m_unk_8 - m_unk_10.m_unk_0;
        lastY = lastY + m_unk_10.m_unk_C - m_unk_10.m_unk_4;
        if (lastX < m_unk_10.m_unk_8)
        {
            index = static_cast<int>(m_unk_98.size()) - 1;
        }
        else
        {
            int positionX = 0;
            int positionY = 0;
            for (std::vector<SWeapon>::const_iterator weapon = m_unk_98.begin();
                 weapon != m_unk_98.end(); ++weapon, ++index)
            {
                weapon->pad_0.GetPosition(positionX, positionY);
                if (positionX >= m_unk_10.m_unk_0 &&
                    positionY >= m_unk_10.m_unk_4 &&
                    positionX <= m_unk_10.m_unk_8 &&
                    positionY <= m_unk_10.m_unk_C)
                {
                    return index;
                }
            }
        }
    }
    return index;
}
