#include "Menus/IGMWeaponSelectMenu.h"
#include "game/Application.h"
#include "game/CGameProgress.h"
#include "game/CStrings.h"
#include "game/CUpgradesManager.h"
#include "game/FlashArrowMenu.h"
#include "game/FlashCharacter.h"
#include "game/FlashEventManager.h"
#include "game/FlashEventableObject.h"
#include "game/FlashManager.h"
#include "game/SSkillData.h"
#include "game/SWeaponSelectData.h"
#include "game/VoxSoundManager.h"
#include "glitch/core/vector3d.h"

extern void fn_00443bc4(int level, const char *fmt, ...);
#define FLASH_DBG fn_00443bc4

extern FlashEventManager *fn_00154960();
#define GetFlashEventManager fn_00154960

extern const SWeaponSelectData *GetWeaponPrimWeaponInfoIGM(int);
extern const SWeaponSelectData *GetWeaponSecWeaponInfoIGM(int);
extern const SSkillData *GetSkillInfoIGM(int);
extern void GXCharToChar(char *, const char *, bool);
extern void FormatNumber(char *, int, int, bool);
extern std::string IntToString(int);

namespace Menus {

void IGMWeaponSelectMenu::FocusLeftControl()
{
    int target = m_unk_A4;
    int zone = reinterpret_cast<int>(m_unk_110[0x17]);

    if (zone == 0) {
        --target;
        if (target <= 0) {
            target = 3;
        }
        m_unk_110[0x18] = reinterpret_cast<const char *>(target);
    } else if (zone == 1) {
        FlashArrowMenu *arrowMenu = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_D4]);
        if (!arrowMenu->IsSlideingNow()) {
            arrowMenu->GoBackward(-1);
            int curIdx = arrowMenu->GetCurrentMenuIndex();
            ProcesSlide(curIdx);
            FLASH_DBG(8, "MP_ARM_WEAPON_SELECT Active %d ", curIdx);
            glitch::core::vector3df soundPos = {0.0f, 0.0f, 0.0f};
            if (!VoxSoundManager::Singleton) {
                printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x3d,
                       "../../src/IO/Audio/VoxSoundManager.h");
            }
            VoxSoundManager::Singleton->Play("sfx_tap_continue", soundPos, 0, false);
        }
    } else if (zone == 2) {
        if (target == 5) {
            target = 4;
            FocusButton(target);
            return;
        }
        if (target >= 6 && target <= 8) {
            if (m_unk_5C[5]->m_unk_4 == 0) {
                FocusButton(5);
                return;
            }
            target = 4;
        } else if (target == 4) {
            target = m_unk_C4 + m_unk_10C;
            if (m_unk_5C[target]->m_unk_4 != 0) {
                if (m_unk_5C[5]->m_unk_4 == 0) {
                    FocusButton(5);
                    return;
                }
                return;
            }
        } else {
            return;
        }
    } else {
        return;
    }

    if (m_unk_A4 != target) {
        FocusButton(target);
    }
}

void IGMWeaponSelectMenu::FocusRightControl()
{
    int target = m_unk_A4;
    int zone = reinterpret_cast<int>(m_unk_110[0x17]);

    switch (zone) {
    case 0:
        ++target;
        if (target >= 5) {
            target = 1;
        }
        m_unk_110[0x18] = reinterpret_cast<const char *>(target);
        break;
    case 1: {
        FlashArrowMenu *arrowMenu = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_D4]);
        if (!arrowMenu->IsSlideingNow()) {
            arrowMenu->GoForward(-1);
            int curIdx = arrowMenu->GetCurrentMenuIndex();
            ProcesSlide(curIdx);
            FLASH_DBG(8, "MP_ARM_WEAPON_SELECT Active %d ", curIdx);
            glitch::core::vector3df soundPos = {0.0f, 0.0f, 0.0f};
            if (!VoxSoundManager::Singleton) {
                printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x3d,
                       "../../src/IO/Audio/VoxSoundManager.h");
            }
            VoxSoundManager::Singleton->Play("sfx_tap_continue", soundPos, 0, false);
        }
        break;
    }
    case 2:
        if (target == 5) {
            target = m_unk_C4 + m_unk_10C;
            if (m_unk_5C[target]->m_unk_4 != 0) {
                target = 4;
                break;
            }
            reinterpret_cast<FlashCharacter *>(const_cast<char *>(m_unk_110[0x1a]))->SetVisible(true);
            break;
        }
        if (target >= 6 && target <= 8) {
            reinterpret_cast<FlashCharacter *>(const_cast<char *>(m_unk_110[0x1a]))->SetVisible(false);
            target = 4;
            break;
        }
        if (target != 4) {
            return;
        }
        if (m_unk_5C[5]->m_unk_4 == 0) {
            FocusButton(5);
            return;
        }
        target = m_unk_C4 + m_unk_10C;
        if (m_unk_5C[target]->m_unk_4 != 0) {
            return;
        }
        reinterpret_cast<FlashCharacter *>(const_cast<char *>(m_unk_110[0x1a]))->SetVisible(true);
        break;
    default:
        return;
    }

    if (m_unk_A4 != target) {
        FocusButton(target);
    }
}

void IGMWeaponSelectMenu::HideAllWeapons()
{
    FlashManager *flash = FlashManager::GetInstance();
    SWeaponSelectData weaponData;
    SSkillData skillData;

    for (int i = 0; i < 16; ++i) {
        weaponData = *GetWeaponPrimWeaponInfoIGM(i);
        flash->SetVisible(weaponData.m_unk_0, false, false);
        flash->SetVisible(weaponData.m_unk_4.c_str(), false, false);
    }

    for (int i = 0; i < 8; ++i) {
        weaponData = *GetWeaponSecWeaponInfoIGM(i);
        flash->SetVisible(weaponData.m_unk_0, false, false);
        flash->SetVisible(weaponData.m_unk_4.c_str(), false, false);
    }

    for (int i = 0; i < 19; ++i) {
        skillData = *GetSkillInfoIGM(i);
        flash->SetVisible(skillData.m_unk_0.c_str(), false, false);
        flash->SetVisible(skillData.m_unk_4.c_str(), false, false);
    }
}

void IGMWeaponSelectMenu::GotFocus()
{
    MenuState::GotFocus();

    FlashManager *flash = FlashManager::GetInstance();
    flash->SetVisible("widgetIGM", true, false);
    flash->SetVisible("btn_restart", false, false);
    FlashManager::GetInstance()->SetVisible("btn_maimmenu_igm", false, false);
    flash->SetVisible("btn_armory", false, false);
    flash->SetVisible("btn_score", false, false);
    flash->SetVisible("btn_objective", false, false);
    flash->SetVisible("btn_shop", false, false);
    flash->SetVisible("btn_resume", false, false);
    flash->SetVisible("btn_options", false, false);
    flash->SetVisible("btn_mp_continue", true, false);
    flash->SetVisible("small_selection_igm", true, false);
    flash->SetVisible("slider_line_igm", true, false);
    flash->SetVisible("primary_slot_igm", true, false);
    flash->SetVisible("secondary_slot_igm", true, false);
    flash->SetVisible("skill_slot_igm", true, false);
    flash->SetVisible("btn_default", false, false);

    if (!CGameProgress::Singleton[0]) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x1b, "../../src/GameProgress.h");
    }
    char moneyBuf[32];
    FormatNumber(moneyBuf, CGameProgress::Singleton[0]->m_upgradesManager.m_unk_0, 0x1f, true);
    reinterpret_cast<FlashCharacter *>(&m_unk_110[3])->SetText(moneyBuf, true);
    reinterpret_cast<FlashCharacter *>(&m_unk_110[3])->SetVisible(true);
    reinterpret_cast<FlashCharacter *>(&m_unk_110[0xd])->SetVisible(true);

    HideAllUnlockButtons();
    SetStaticTexts();
    GetFlashEventManager()->SetHandler(this);

    for (unsigned int i = 0; i < m_unk_5C.size(); ++i) {
        FlashEventableObject *obj = m_unk_5C[i];
        if (obj->m_unk_C == 0xc) {
            static_cast<FlashArrowMenu *>(obj)->AddMenuBtnsForEvents();
            m_unk_D8 = static_cast<int>(i);
        } else if (obj->m_unk_C == 0) {
            obj->SetState(0);
        }
    }

    HideAllWeapons();
    FillItemUnlockStatus(false);
    PrepLockIcons();

    if (m_unk_C1 && !m_unk_C2) {
        ActivateMode(1);
        ActivateMode(2);
        ActivateMode(0);
        GetFlashEventManager()->GetObject(0x14)->SetState(4);
    } else {
        int mode = m_unk_C2 ? m_unk_C4 : 0;
        ActivateMode(mode);
        GetFlashEventManager()->GetObject(0x14)->SetState(0);
    }

    static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_D4])->RefreshMenuButtons();
    GetFlashEventManager()->SetMenuBehavior(static_cast<FlashEventManager::MenuBehavior>(1));

    m_unk_110[0x17] = reinterpret_cast<const char *>(0);
    m_unk_110[0x18] = reinterpret_cast<const char *>(1);
    FocusButton(1);
    reinterpret_cast<FlashCharacter *>(const_cast<char *>(m_unk_110[0x19]))->SetVisible(false);
    reinterpret_cast<FlashCharacter *>(const_cast<char *>(m_unk_110[0x1a]))->SetVisible(false);
    flash->SetVisible("small_selection_igm2", true, false);
    Application::GetInstance()->m_unk_99 = 0;
}

}
