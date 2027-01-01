#include "glitch/ps/PSConstants.h"
#include "game/WeaponSwitcher.h"
#include "game/CBulletTime.h"
#include "game/CWeaponManager.h"
#include "glitch/core/position2d.h"
#include "game/CGameSettings.h"
#include <stdio.h>

HEADER_INLINE void FlashEventableObject::SetState(int state)
{
    switch (m_unk_8)
    {
    case 1:
    case 2:
    case 11:
    case 13:
    case 15:
    case 16:
    case 17:
        m_unk_4 = E_STATE_4;
        return;
    }

    eState previousState = m_unk_4;
    if (state != previousState)
    {
        m_unk_4 = static_cast<eState>(state);
        OnStateChange(previousState);
    }
}

static const float SWITCH_DURATION = 150.0f;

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
    glitch::core::recti &bounds = m_unk_10;
    {
        FlashCharacter boundsSource(boundsName, false);
        boundsSource.GetBounds(bounds);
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

    for (int i = 0; i != weaponIDs.size(); ++i) {
        SWeapon weapon;
        weapon.m_unk_28 = 0;
        weapon.m_unk_2C = 0;
        weapon.m_unk_30 = weaponIDs[i];

        const int width = m_unk_10.LowerRightCorner.X - m_unk_10.UpperLeftCorner.X;
        weapon.m_unk_28 = m_unk_10.UpperLeftCorner.X + width / 2 - width * m_unk_A8;
        weapon.m_unk_28 += width * i;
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
    if (m_unk_A8 < 0)
        return;

    m_unk_B0 += CBulletTime::GetInstance()->GetTimeDelta();
    const float progress = static_cast<float>(m_unk_B0) / SWITCH_DURATION;
    if (!(progress >= 1.0f)) {
        Move(static_cast<int>(m_unk_AC * (m_unk_B0 / SWITCH_DURATION)), 0);
    } else {
        Move(static_cast<int>(static_cast<float>(m_unk_AC)), 0);
        m_unk_AC = 0;
        m_unk_B0 = 0;
        UpdatePositions();
        m_unk_B4 = false;
        m_weaponManager->RequestSwitchWeapon(m_unk_98.at(m_unk_A8).m_unk_30);
    }
}

int WeaponSwitcher::FindIndexAfterRelease() const
{
    glitch::core::position2d<int> first(0, 0);
    m_unk_98.front().pad_0.GetPosition(first.X, first.Y);
    if (first.X > m_unk_10.UpperLeftCorner.X)
        return 0;

    glitch::core::position2d<int> last(0, 0);
    m_unk_98.back().pad_0.GetPosition(last.X, last.Y);
    last.X += m_unk_10.LowerRightCorner.X - m_unk_10.UpperLeftCorner.X;
    last.Y += m_unk_10.LowerRightCorner.Y - m_unk_10.UpperLeftCorner.Y;
    if (last.X < m_unk_10.LowerRightCorner.X)
        return static_cast<int>(m_unk_98.size()) - 1;

    glitch::core::position2d<int> position(0, 0);
    int index = 0;
    for (std::vector<SWeapon>::const_iterator weapon = m_unk_98.begin(); weapon != m_unk_98.end(); ++index, ++weapon) {
        weapon->pad_0.GetPosition(position.X, position.Y);
        if (m_unk_10.UpperLeftCorner.X <= position.X && m_unk_10.UpperLeftCorner.Y <= position.Y && position.X <= m_unk_10.LowerRightCorner.X && position.Y <= m_unk_10.LowerRightCorner.Y)
            break;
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
        (m_unk_4 == E_STATE_0 || m_unk_4 == E_STATE_2 || m_unk_4 == E_STATE_3))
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
    int index = 0;
    for (std::vector<SWeapon>::const_iterator weapon = m_unk_98.begin(); weapon != m_unk_98.end(); ++weapon) {
        if (weapon->m_unk_30 == weaponId) {
            m_unk_A8 = index;
            InterpolateTo(index);
            return;
        }
        ++index;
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
    m_unk_AC = m_unk_10.UpperLeftCorner.X - positionX +
               (m_unk_10.LowerRightCorner.X - m_unk_10.UpperLeftCorner.X) / 2;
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
    return m_unk_10.isPointInside(glitch::core::position2d<int>(x, y));
}

void WeaponSwitcher::Init(CWeaponManager *weaponManager)
{
    m_weaponManager = weaponManager;
    m_unk_B8 = m_unk_10.UpperLeftCorner.Y + (m_unk_10.LowerRightCorner.Y - m_unk_10.UpperLeftCorner.Y) / 2;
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
