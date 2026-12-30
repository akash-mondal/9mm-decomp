#include "Menus/IGMWeaponSelectMenu.h"
#include "Menus/ConfrimForActionMenuState.h"
#include "game/Application.h"
#include "game/CGameProgress.h"
#include "game/CStrings.h"
#include "game/CUpgradesManager.h"
#include "game/FlashManager.h"
#include "game/MpProfile.h"
#include "game/SSkillData.h"
#include "game/SWeaponSelectData.h"

extern const SWeaponSelectData *GetWeaponPrimWeaponInfoIGM(int);
extern const SWeaponSelectData *GetWeaponSecWeaponInfoIGM(int);
extern const SSkillData *GetSkillInfoIGM(int);
extern void GXCharToChar(char *, const char *, bool);
extern int *g_005146dc __attribute__((visibility("internal")));
extern "C" void __stack_chk_fail();

struct TextBlock {
    unsigned int w0, w1, w2, w3, w4, w5, w6, w7;
};

struct TextBuffer {
    TextBlock q0, q1, q2, q3, q4, q5, q6, q7;
    TextBlock q8, q9, q10, q11, q12, q13, q14, q15;
    TextBlock q16, q17, q18, q19, q20, q21, q22, q23;
    TextBlock q24, q25, q26, q27, q28, q29, q30, q31;
    int guard;
};

namespace Menus {

void IGMWeaponSelectMenu::ShowTexts(int mode, bool visible)
{
    FlashManager *flash = FlashManager::GetInstance();
    if (mode == 0) {
        flash->SetVisible("txt_primaryname_igm", visible, false);
        flash->SetVisible("txt_primary_accuracy_igm", visible, false);
        flash->SetVisible("txt_primary_damage_igm", visible, false);
        flash->SetVisible("txt_primary_firerate_igm", visible, false);
        flash->SetVisible("txt_primary_capacity_igm", visible, false);
        flash->SetVisible("txt_primary_accuracy_data_igm", visible, false);
        flash->SetVisible("txt_primary_damage_data_igm", visible, false);
        flash->SetVisible("txt_primary_firerate_data_igm", visible, false);
        flash->SetVisible("txt_primary_capacity_data_igm", visible, false);
    } else if (mode == 1) {
        flash->SetVisible("txt_secondaryname_igm", visible, false);
        flash->SetVisible("txt_secondary_accuracy_igm", visible, false);
        flash->SetVisible("txt_secondary_damage_igm", visible, false);
        flash->SetVisible("txt_secondary_firerate_igm", visible, false);
        flash->SetVisible("txt_secondary_capacity_igm", visible, false);
        flash->SetVisible("txt_secondary_accuracy_data_igm", visible, false);
        flash->SetVisible("txt_secondary_damage_data_igm", visible, false);
        flash->SetVisible("txt_secondary_firerate_data_igm", visible, false);
        flash->SetVisible("txt_secondary_capacity_data_igm", visible, false);
    } else if (mode == 2) {
        flash->SetVisible("txt_skillname_igm", visible, false);
        flash->SetVisible("txt_skill_info_igm", visible, false);
    }
}

void IGMWeaponSelectMenu::SetStaticTexts()
{
    FlashManager *flash = FlashManager::GetInstance();
    TextBuffer buffer;
    buffer.guard = *g_005146dc;
    char *text = reinterpret_cast<char *>(&buffer);

    CStrings *s1 = Application::GetInstance()->m_unk_44;
    GXCharToChar(text, s1->m_unk_0 + s1->m_unk_4[0x102c / 4], false);
    flash->SetText("txt_select_weapon_igm", text, false);
    flash->SetVisible("txt_select_weapon_igm", true, false);

    CStrings *s2 = Application::GetInstance()->m_unk_44;
    GXCharToChar(text, s2->m_unk_0 + s2->m_unk_4[0x9a4 / 4], false);
    flash->SetText("txt_title_primary_igm", text, false);
    flash->SetVisible("txt_title_primary_igm", true, false);

    CStrings *s3 = Application::GetInstance()->m_unk_44;
    GXCharToChar(text, s3->m_unk_0 + s3->m_unk_4[0x9a8 / 4], false);
    flash->SetText("txt_title_secondary_igm", text, false);
    flash->SetVisible("txt_title_secondary_igm", true, false);

    CStrings *s4 = Application::GetInstance()->m_unk_44;
    GXCharToChar(text, s4->m_unk_0 + s4->m_unk_4[0x9b0 / 4], false);
    flash->SetText("txt_title_skill_igm", text, false);
    flash->SetVisible("txt_title_skill_igm", true, false);

    CStrings *s5 = Application::GetInstance()->m_unk_44;
    GXCharToChar(text, s5->m_unk_0 + s5->m_unk_4[0x9b4 / 4], false);
    flash->SetText("txt_primary_accuracy_igm", text, false);

    CStrings *s6 = Application::GetInstance()->m_unk_44;
    GXCharToChar(text, s6->m_unk_0 + s6->m_unk_4[0x9b8 / 4], false);
    flash->SetText("txt_primary_damage_igm", text, false);

    CStrings *s7 = Application::GetInstance()->m_unk_44;
    GXCharToChar(text, s7->m_unk_0 + s7->m_unk_4[0x9bc / 4], false);
    flash->SetText("txt_primary_firerate_igm", text, false);

    CStrings *s8 = Application::GetInstance()->m_unk_44;
    GXCharToChar(text, s8->m_unk_0 + s8->m_unk_4[0x9c0 / 4], false);
    flash->SetText("txt_primary_capacity_igm", text, false);

    CStrings *s9 = Application::GetInstance()->m_unk_44;
    GXCharToChar(text, s9->m_unk_0 + s9->m_unk_4[0x9b4 / 4], false);
    flash->SetText("txt_secondary_accuracy_igm", text, false);

    CStrings *s10 = Application::GetInstance()->m_unk_44;
    GXCharToChar(text, s10->m_unk_0 + s10->m_unk_4[0x9b8 / 4], false);
    flash->SetText("txt_secondary_damage_igm", text, false);

    CStrings *s11 = Application::GetInstance()->m_unk_44;
    GXCharToChar(text, s11->m_unk_0 + s11->m_unk_4[0x9bc / 4], false);
    flash->SetText("txt_secondary_firerate_igm", text, false);

    CStrings *s12 = Application::GetInstance()->m_unk_44;
    GXCharToChar(text, s12->m_unk_0 + s12->m_unk_4[0x9c0 / 4], false);
    flash->SetText("txt_secondary_capacity_igm", text, false);

    CStrings *s13 = Application::GetInstance()->m_unk_44;
    GXCharToChar(text, s13->m_unk_0 + s13->m_unk_4[0xe40 / 4], false);
    float scale = (Application::GetInstance()->m_unk_88 == 7) ? 0.9f : 1.0f;
    flash->SetTextScaled("txt_getit_primary", text, false, scale);
    flash->SetVisible("txt_getit_primary", true, false);
    flash->SetTextScaled("txt_getit_secondary", text, false, scale);
    flash->SetVisible("txt_getit_secondary", true, false);
    flash->SetTextScaled("txt_getit_skill", text, false, scale);
    flash->SetVisible("txt_getit_skill", true, false);

    if (buffer.guard != *g_005146dc)
        __stack_chk_fail();
}

void IGMWeaponSelectMenu::TryToBuyItem(int itemId)
{
    m_unk_C2 = true;

    if (m_unk_C4 == 2) {
        if (CGameProgress::Singleton[0] == 0) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x1b, "../../src/GameProgress.h");
        }
        CGameProgress *progress = CGameProgress::Singleton[0];
        if (progress->m_upgradesManager.IsItemLockedForPurchase(itemId)) {
            FlashManager::GetInstance()->PushMenu("ConfrimForActionMenuState", false);
            FlashManager::GetInstance()->ConfrimForActionMenu()->SetWantedItemId(itemId);
            FlashManager::GetInstance()->ConfrimForActionMenu()->SetConfirmActionType(0xe);
            FlashManager::GetInstance()->ConfrimForActionMenu()->ShowConfirmText();
            return;
        }
    }

    if (CGameProgress::Singleton[0] == 0) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x1b, "../../src/GameProgress.h");
    }
    CGameProgress *progress = CGameProgress::Singleton[0];
    if (progress->m_upgradesManager.CanAffordItem(itemId)) {
        FlashManager::GetInstance()->PushMenu("ConfrimForActionMenuState", false);
        FlashManager::GetInstance()->ConfrimForActionMenu()->SetWantedItemId(itemId);
        FlashManager::GetInstance()->ConfrimForActionMenu()->SetConfirmActionType(4);
    } else {
        FlashManager::GetInstance()->PushMenu("ConfrimForActionMenuState", false);
        FlashManager::GetInstance()->ConfrimForActionMenu()->SetConfirmActionType(0xd);
    }
    FlashManager::GetInstance()->ConfrimForActionMenu()->ShowConfirmText();
}

void IGMWeaponSelectMenu::ProcessContinueButton()
{
    int primWeaponId = GetWeaponPrimWeaponInfoIGM(m_unk_C8)->m_unk_20;
    int secWeaponId = GetWeaponSecWeaponInfoIGM(m_unk_CC)->m_unk_20;
    int skillId = GetSkillInfoIGM(m_unk_D0)->m_unk_10;
    MpProfile **profile = &MpProfile::Singleton;

    if (m_unk_100[0][m_unk_C8]) {
        if (!*profile) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x11,
                   "../../src/MultiplayerManager/MpProfile.h");
        }
        (*profile)->m_unk_14 = primWeaponId;
    } else {
        if (!*profile) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x11,
                   "../../src/MultiplayerManager/MpProfile.h");
        }
        if ((*profile)->m_unk_14 <= 0) {
            (*profile)->m_unk_14 = 0x13a2;
        }
    }

    if (m_unk_100[1][m_unk_CC]) {
        if (!*profile) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x11,
                   "../../src/MultiplayerManager/MpProfile.h");
        }
        (*profile)->m_unk_18 = secWeaponId;
    } else {
        if (!*profile) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x11,
                   "../../src/MultiplayerManager/MpProfile.h");
        }
        if ((*profile)->m_unk_18 <= 0) {
            (*profile)->m_unk_18 = 0x235d;
        }
    }

    if (m_unk_100[2][m_unk_D0]) {
        if (!*profile) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x11,
                   "../../src/MultiplayerManager/MpProfile.h");
        }
        (*profile)->m_unk_1C = skillId;
        return;
    }
    if (!*profile) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x11,
               "../../src/MultiplayerManager/MpProfile.h");
    }
    if ((*profile)->m_unk_1C <= 0) {
        (*profile)->m_unk_1C = -1;
    }
}

}
