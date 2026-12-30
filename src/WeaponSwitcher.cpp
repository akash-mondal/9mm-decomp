#include "glitch/ps/PSConstants.h"
#include "game/WeaponSwitcher.h"
#include "game/CBulletTime.h"
#include "game/CWeaponManager.h"
#include "glitch/core/position2d.h"
#include "game/CGameSettings.h"
#include <stdio.h>

glitch::core::position2d<int> WeaponSwitcher::GetPos() const
{
    return glitch::core::position2d<int>();
}

void WeaponSwitcher::SetPos(int, int)
{
}

WeaponSwitcher::WeaponSwitcher(const char *boundsName, const char *normalIcon, const char *selectedIcon)
    : m_unk_10()
    , m_unk_20(normalIcon, false)
    , m_unk_48(selectedIcon, false)
    , m_unk_70("hint_reload", false)
    , m_weaponManager(NULL)
    , m_unk_A8(0)
    , m_unk_AC(0)
    , m_unk_B0(0)
    , m_unk_B4(false)
    , m_unk_B5(false)
    , m_unk_B6(false)
{
    m_unk_4 = E_STATE_N1;

    {
        FlashCharacter boundsSource(boundsName, false);
        boundsSource.GetBounds(m_unk_10);
    }

    m_unk_8 = 3;
    SetState(E_STATE_0);
    m_unk_C = 4;
}

void WeaponSwitcher::UpdateInstantly()
{
    for (std::vector<SWeapon>::iterator it = m_unk_98.begin(); it != m_unk_98.end(); ++it)
        it->pad_0.SetVisible(false);

    m_unk_98.clear();

    if (!m_weaponManager)
        return;

    m_unk_A8 = m_weaponManager->GetCurrentWeaponIndex();
    std::vector<int> weaponIDs = m_weaponManager->GetWeaponIDs();

    for (int i = 0; i != static_cast<int>(weaponIDs.size()); ++i) {
        SWeapon weapon;
        weapon.m_unk_28 = 0;
        weapon.m_unk_2C = 0;
        weapon.m_unk_30 = weaponIDs[i];

        const int width = m_unk_10.m_unk_8 - m_unk_10.m_unk_0;
        weapon.m_unk_28 = width / 2 + m_unk_10.m_unk_0 - width * m_unk_A8 + width * i;
        weapon.pad_0 = m_weaponManager->GetWeaponFlashIconFromID(weapon.m_unk_30).c_str();
        weapon.pad_0.SetPosition(weapon.m_unk_28, m_unk_B8);
        m_unk_98.push_back(weapon);
    }

    ResetState();
}

WeaponSwitcher::~WeaponSwitcher()
{
}

void WeaponSwitcher::SwitchToPreviousWeapon()
{
    if (!CBulletTime::Singleton)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x10, "../../src/Game/Gameplay/BulletTime.h");

    if (CBulletTime::Singleton->IsActive())
        return;

    --m_unk_A8;
    if (m_unk_A8 < 0)
        m_unk_A8 = static_cast<int>(m_unk_98.size()) - 1;

    InterpolateTo(m_unk_A8);
}

void WeaponSwitcher::Update()
{
    if (m_unk_AC)
        InterpolateAfterRelease();
}

void WeaponSwitcher::InterpolateAfterRelease()
{
    if (m_unk_A8 <= -1)
        return;

    const int previousElapsed = m_unk_B0;

    if (!CBulletTime::Singleton)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x10, "../../src/Game/Gameplay/BulletTime.h");

    m_unk_B0 = static_cast<int>(static_cast<unsigned int>(previousElapsed)
        + static_cast<unsigned int>(CBulletTime::Singleton->GetTimeDelta()));
    const float progress = static_cast<float>(m_unk_B0) / 150.0f;

    if (!(progress >= 1.0f)) {
        Move(static_cast<int>(static_cast<float>(m_unk_AC) * progress), 0);
        return;
    }

    Move(static_cast<int>(static_cast<float>(m_unk_AC)), 0);
    m_unk_AC = 0;
    m_unk_B0 = 0;
    UpdatePositions();
    m_unk_B4 = false;
    const int weaponIndex = m_unk_A8;
    if (static_cast<unsigned long>(weaponIndex) >= m_unk_98.size()) {
        void (*volatile throwOutOfRange)(const char *) = &std::__throw_out_of_range;
        throwOutOfRange("vector::_M_range_check");
    }
    const int weaponID = m_unk_98[weaponIndex].m_unk_30;
    m_weaponManager->RequestSwitchWeapon(weaponID);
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

void WeaponSwitcher::Move(int deltaX, int)
{
    for (std::vector<SWeapon>::iterator weapon = m_unk_98.begin();
         weapon != m_unk_98.end(); ++weapon)
    {
        weapon->pad_0.SetPosition(deltaX + weapon->m_unk_28, m_unk_B8);
    }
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

void WeaponSwitcher::InterpolateTo(int weaponIndex)
{
    int positionX;
    int positionY;
    m_unk_98[weaponIndex].pad_0.GetPosition(positionX, positionY);
    m_unk_AC = m_unk_10.m_unk_0 - positionX +
               (m_unk_10.m_unk_8 - m_unk_10.m_unk_0) / 2;
    UpdatePositions();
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

bool WeaponSwitcher::IsPointIn(int x, int y) const
{
    return x >= m_unk_10.m_unk_0 && y >= m_unk_10.m_unk_4 &&
           x <= m_unk_10.m_unk_8 && y <= m_unk_10.m_unk_C;
}

void WeaponSwitcher::Init(CWeaponManager *weaponManager)
{
    m_weaponManager = weaponManager;
    m_unk_B8 = m_unk_10.m_unk_4 + (m_unk_10.m_unk_C - m_unk_10.m_unk_4) / 2;
}

void WeaponSwitcher::ProcessRelease(int, int)
{
}

void WeaponSwitcher::ProcessMove(int, int)
{
}

void WeaponSwitcher::ProcessTouch(int, int)
{
}
