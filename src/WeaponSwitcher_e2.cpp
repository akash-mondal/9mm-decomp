#include "game/WeaponSwitcher.h"
#include "game/CBulletTime.h"
#include "game/CWeaponManager.h"
#include "glitch/core/position2d.h"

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

void WeaponSwitcher::Update()
{
    if (m_unk_AC)
        InterpolateAfterRelease();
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

WeaponSwitcher::~WeaponSwitcher()
{
}

void WeaponSwitcher::SetPos(int, int)
{
}

glitch::core::position2d<int> WeaponSwitcher::GetPos() const
{
    return glitch::core::position2d<int>();
}
