// Menus/IGMWeaponSelectMenu_h1.cpp
#include "Menus/IGMWeaponSelectMenu.h"
#include "game/Application.h"
#include "game/CArmorManager.h"
#include "game/CGameProgress.h"
#include "game/CStrings.h"
#include "game/FlashArrowMenu.h"
#include "game/FlashManager.h"
#include "game/SSkillData.h"
#include "game/SWeaponSelectData.h"
#include "gameswf/edit_text_character.h"

extern const SWeaponSelectData *GetWeaponPrimWeaponInfoIGM(int);
extern const SWeaponSelectData *GetWeaponSecWeaponInfoIGM(int);
extern const SSkillData *GetSkillInfoIGM(int);
extern void GXCharToChar(char *dst, const char *src, bool flag);

namespace {

enum SelectMode
{
    MODE_PRIMARY_WEAPON,
    MODE_SECONDARY_WEAPON,
    MODE_SKILL
};

const unsigned int PRIMARY_WEAPON_COUNT = 16;
const unsigned int SECONDARY_WEAPON_COUNT = 8;
const unsigned int SKILL_COUNT = 19;

// Skill ids 16 to 18 are the three kinds of armor.
const int SKILL_FIRST_ARMOR = 16;
const int SKILL_LAST_ARMOR = 18;

const int LANGUAGE_4 = 4;
const int LANGUAGE_9 = 9;

inline const char *GetString(const CStrings *strings, int stringId)
{
    return strings->m_unk_0 + strings->m_unk_4[stringId];
}

}

namespace Menus {

void IGMWeaponSelectMenu::SetWeaponData()
{
    FlashManager *flash = FlashManager::GetInstance();

    switch (m_unk_C4) {
    case MODE_PRIMARY_WEAPON: {
        char text[1024];
        SWeaponSelectData weapon(*GetWeaponPrimWeaponInfoIGM(m_unk_C8));
        bool specialNameLayout = Application::GetInstance()->m_unk_88 == LANGUAGE_9;
        GXCharToChar(text, GetString(Application::GetInstance()->m_unk_44, weapon.m_unk_C), false);
        flash->SetText("txt_primaryname_igm", text, false, specialNameLayout);
        GXCharToChar(text, GetString(Application::GetInstance()->m_unk_44, weapon.m_unk_10), false);
        flash->SetText("txt_primary_accuracy_data_igm", text, false);
        GXCharToChar(text, GetString(Application::GetInstance()->m_unk_44, weapon.m_unk_14), false);
        flash->SetText("txt_primary_damage_data_igm", text, false);
        GXCharToChar(text, GetString(Application::GetInstance()->m_unk_44, weapon.m_unk_18), false);
        flash->SetText("txt_primary_firerate_data_igm", text, false);
        GXCharToChar(text, GetString(Application::GetInstance()->m_unk_44, weapon.m_unk_1C), false);
        flash->SetText("txt_primary_capacity_data_igm", text, false);
        break;
    }

    case MODE_SECONDARY_WEAPON: {
        char text[1024];
        SWeaponSelectData weapon(*GetWeaponSecWeaponInfoIGM(m_unk_CC));
        GXCharToChar(text, GetString(Application::GetInstance()->m_unk_44, weapon.m_unk_C), false);
        flash->SetText("txt_secondaryname_igm", text, false);
        GXCharToChar(text, GetString(Application::GetInstance()->m_unk_44, weapon.m_unk_10), false);
        flash->SetText("txt_secondary_accuracy_data_igm", text, false);
        GXCharToChar(text, GetString(Application::GetInstance()->m_unk_44, weapon.m_unk_14), false);
        flash->SetText("txt_secondary_damage_data_igm", text, false);
        GXCharToChar(text, GetString(Application::GetInstance()->m_unk_44, weapon.m_unk_18), false);
        flash->SetText("txt_secondary_firerate_data_igm", text, false);
        GXCharToChar(text, GetString(Application::GetInstance()->m_unk_44, weapon.m_unk_1C), false);
        flash->SetText("txt_secondary_capacity_data_igm", text, false);
        break;
    }

    case MODE_SKILL: {
        char count[1024];
        char text[1024];
        SSkillData skill(*GetSkillInfoIGM(m_unk_D0));

        // Long skill names of some languages need a smaller font.
        float nameScale = 1.0f;
        if (Application::GetInstance()->m_unk_88 == LANGUAGE_9) {
            if ((skill.m_unk_10 >= 10 && skill.m_unk_10 <= 12) || skill.m_unk_10 == 1 || skill.m_unk_10 == 2 ||
                skill.m_unk_10 == 3)
                nameScale = 0.7f;
            else if (skill.m_unk_10 >= 4 && skill.m_unk_10 <= 6)
                nameScale = 0.6f;
            else
                nameScale = 0.8f;
        } else if (Application::GetInstance()->m_unk_88 == LANGUAGE_4) {
            if (skill.m_unk_10 == 16 || skill.m_unk_10 == 17)
                nameScale = 0.8f;
            else if (skill.m_unk_10 == 18)
                nameScale = 0.75f;
        }

        if (!CGameProgress::Singleton[0]) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 27, "../../src/GameProgress.h");
        }
        const CArmorManager *armorManager = CGameProgress::Singleton[0]->m_upgradesManager.m_armorManager;

        GXCharToChar(text, GetString(Application::GetInstance()->m_unk_44, skill.m_unk_8), false);
        if (skill.m_unk_10 >= SKILL_FIRST_ARMOR && skill.m_unk_10 <= SKILL_LAST_ARMOR &&
            m_unk_100[MODE_SKILL][m_unk_D0]) {
            sprintf(count, " [%d]", armorManager->GetArmorCount(skill.m_unk_10 - SKILL_FIRST_ARMOR));
            strcat(text, count);
        }

        gameswf::edit_text_character *nameField =
            FlashManager::GetInstance()->FindEditTextChar("txt_skillname_igm");
        if (nameField) {
            static float textHeight = nameField->m_unk_194;
            nameField->m_unk_194 = nameScale * textHeight;
        }
        flash->SetText("txt_skillname_igm", text, false);

        if (skill.m_unk_C > -1)
            GXCharToChar(text, GetString(Application::GetInstance()->m_unk_44, skill.m_unk_C), false);
            flash->SetText("txt_skill_info_igm", text, false);
        break;
    }

    default:
        break;
    }
}

void IGMWeaponSelectMenu::ActivateMode(int mode)
{
    HideAllUnlockButtons();
    ShowTexts(m_unk_C4, false);
    ShowTexts(mode, true);
    m_unk_C4 = mode;
    ShowUnlockButtonIfNeeded();

    switch (m_unk_C4) {
    case MODE_PRIMARY_WEAPON:
        FlashManager::GetInstance()->SetVisible("primary_slot_select_igm", true, false);
        FlashManager::GetInstance()->SetVisible("connector1_igm", true, false);
        FlashManager::GetInstance()->SetVisible("secondary_slot_select_igm", false, false);
        FlashManager::GetInstance()->SetVisible("connector3_igm", false, false);
        FlashManager::GetInstance()->SetVisible("skill_slot_select_igm", false, false);
        FlashManager::GetInstance()->SetVisible("connector2_igm", false, false);
        static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_D4])->LoadNewContent(m_unk_DC, m_unk_C8, "slider_line_igm");
        break;

    case MODE_SECONDARY_WEAPON:
        FlashManager::GetInstance()->SetVisible("secondary_slot_select_igm", true, false);
        FlashManager::GetInstance()->SetVisible("connector3_igm", true, false);
        FlashManager::GetInstance()->SetVisible("primary_slot_select_igm", false, false);
        FlashManager::GetInstance()->SetVisible("connector1_igm", false, false);
        FlashManager::GetInstance()->SetVisible("skill_slot_select_igm", false, false);
        FlashManager::GetInstance()->SetVisible("connector2_igm", false, false);
        static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_D4])->LoadNewContent(m_unk_E8, m_unk_CC, "slider_line_igm");
        break;

    case MODE_SKILL:
        FlashManager::GetInstance()->SetVisible("skill_slot_select_igm", true, false);
        FlashManager::GetInstance()->SetVisible("connector2_igm", true, false);
        FlashManager::GetInstance()->SetVisible("primary_slot_select_igm", false, false);
        FlashManager::GetInstance()->SetVisible("connector1_igm", false, false);
        FlashManager::GetInstance()->SetVisible("secondary_slot_select_igm", false, false);
        FlashManager::GetInstance()->SetVisible("connector3_igm", false, false);
        static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_D4])->LoadNewContent(m_unk_F4, m_unk_D0, "slider_line_igm");
        break;

    default:
        break;
    }

    if (static_cast<unsigned int>(m_unk_C8) < PRIMARY_WEAPON_COUNT) {
        const char *icon = GetWeaponPrimWeaponInfoIGM(m_unk_C8)->m_unk_0;
        FlashManager::GetInstance()->SetVisible(icon, true, false);
    }
    if (static_cast<unsigned int>(m_unk_CC) < SECONDARY_WEAPON_COUNT) {
        const char *icon = GetWeaponSecWeaponInfoIGM(m_unk_CC)->m_unk_0;
        FlashManager::GetInstance()->SetVisible(icon, true, false);
    }
    if (static_cast<unsigned int>(m_unk_D0) < SKILL_COUNT) {
        const char *icon = GetSkillInfoIGM(m_unk_D0)->m_unk_0.c_str();
        FlashManager::GetInstance()->SetVisible(icon, true, false);
    }

    SetWeaponData();
}

}
