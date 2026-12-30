#include "game/WeaponSwitcher.h"
#include "game/CWeaponManager.h"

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
