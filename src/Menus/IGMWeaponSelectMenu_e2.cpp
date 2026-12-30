#include "Menus/IGMWeaponSelectMenu.h"
#include "game/SWeaponSelectData.h"
#include "game/SSkillData.h"

template <>
void std::vector<std::vector<bool> >::resize(
    std::vector<std::vector<bool> >::size_type,
    std::vector<std::vector<bool> >::value_type) __attribute__((noinline));

extern const SWeaponSelectData *GetWeaponPrimWeaponInfoIGM(int);
extern const SWeaponSelectData *GetWeaponSecWeaponInfoIGM(int);
extern const SSkillData *GetSkillInfoIGM(int);

namespace Menus {

IGMWeaponSelectMenu::~IGMWeaponSelectMenu()
{
}

void IGMWeaponSelectMenu::FillWeaponVectors()
{
    m_unk_100.resize(3, std::vector<bool>());

    std::string name;
    for (int i = 0; i < 0x10; ++i)
    {
        name = GetWeaponPrimWeaponInfoIGM(i)->m_unk_4;
        m_unk_DC.push_back(name);
    }

    for (int i = 0; i < 8; ++i)
    {
        name = GetWeaponSecWeaponInfoIGM(i)->m_unk_4;
        m_unk_E8.push_back(name);
    }

    for (int i = 0; i < 0x13; ++i)
    {
        name = GetSkillInfoIGM(i)->m_unk_4;
        m_unk_F4.push_back(name);
    }
}

IGMWeaponSelectMenu::IGMWeaponSelectMenu()
    : MenuState("IGMWeaponSelectMenu")
{
}

}
