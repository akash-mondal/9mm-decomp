// Menus/IGMWeaponSelectMenu_h2.cpp
#include "Menus/IGMWeaponSelectMenu.h"
#include "game/Application.h"
#include "game/FlashArrowMenu.h"
#include "game/FlashEventManager.h"
#include "game/FlashManager.h"
#include "game/SSkillData.h"
#include "game/SWeaponSelectData.h"
#include "game/VoxSoundManager.h"

extern void fn_00443bc4(int level, char *format, ...);
#define FLASH_DBG fn_00443bc4

extern FlashEventManager *fn_00154960();
#define GetFlashEventManager fn_00154960

extern const SWeaponSelectData *GetWeaponPrimWeaponInfoIGM(int);
extern const SWeaponSelectData *GetWeaponSecWeaponInfoIGM(int);
extern const SSkillData *GetSkillInfoIGM(int);

namespace {

enum SelectMode
{
    MODE_PRIMARY_WEAPON,
    MODE_SECONDARY_WEAPON,
    MODE_SKILL
};

enum EventType
{
    EVENT_SLIDE = 0,
    EVENT_RELEASED = 2
};

enum ButtonId
{
    BUTTON_BACK = 0x14,
    BUTTON_SLIDER = 0x1e5,
    BUTTON_ARROW_RIGHT = 0x1e6,
    BUTTON_ARROW_LEFT = 0x1e7,
    BUTTON_PRIMARY_WEAPON = 0x1e8,
    BUTTON_SECONDARY_WEAPON = 0x1e9,
    BUTTON_SKILL = 0x1ea,
    BUTTON_UNLOCK_PRIMARY = 0x1eb,
    BUTTON_UNLOCK_SECONDARY = 0x1ec,
    BUTTON_UNLOCK_SKILL = 0x1ed,
    BUTTON_CONTINUE = 0x1ee
};

const unsigned int PRIMARY_WEAPON_COUNT = 16;
const unsigned int SECONDARY_WEAPON_COUNT = 8;
const unsigned int SKILL_COUNT = 19;

inline VoxSoundManager *GetSoundManager()
{
    if (!VoxSoundManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 61, "../../src/IO/Audio/VoxSoundManager.h");
    }
    return VoxSoundManager::Singleton;
}

}

namespace Menus {

void IGMWeaponSelectMenu::HandleEvent(const SEventInfo &event)
{
    if (!m_eventInfo.m_unk_4 && event.m_unk_C == EVENT_RELEASED)
        m_eventInfo = event;
    m_eventInfo.m_unk_4 = 0;

    if (event.m_unk_C == EVENT_SLIDE) {
        if (event.m_unk_20 == BUTTON_SLIDER) {
            FlashArrowMenu *arrowMenu =
                static_cast<FlashArrowMenu *>(GetFlashEventManager()->GetObject(BUTTON_SLIDER));
            if (!event.m_unk_24)
                arrowMenu->Slide(event.m_unk_18, event.m_unk_1C);
        }
        return;
    }
    if (event.m_unk_C != EVENT_RELEASED)
        return;

    switch (event.m_unk_20) {
    case BUTTON_SLIDER: {
        FlashArrowMenu *arrowMenu = static_cast<FlashArrowMenu *>(GetFlashEventManager()->GetObject(BUTTON_SLIDER));
        arrowMenu->EndSlide(false);
        int index = arrowMenu->GetCurrentMenuIndex();
        ProcesSlide(index);
        FLASH_DBG(8, "MP_ARM_WEAPON_SELECT Active %d ", index);
        GetSoundManager()->Play("sfx_tap_continue", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        break;
    }

    case BUTTON_ARROW_RIGHT: {
        FlashArrowMenu *arrowMenu = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_D4]);
        if (!arrowMenu->IsSlideingNow()) {
            arrowMenu->GoForward(-1);
            int index = arrowMenu->GetCurrentMenuIndex();
            ProcesSlide(index);
            FLASH_DBG(8, "MP_ARM_WEAPON_SELECT Active %d ", index);
            GetSoundManager()->Play("sfx_tap_continue", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        }
        break;
    }

    case BUTTON_ARROW_LEFT: {
        FlashArrowMenu *arrowMenu = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_D4]);
        if (!arrowMenu->IsSlideingNow()) {
            arrowMenu->GoBackward(-1);
            int index = arrowMenu->GetCurrentMenuIndex();
            ProcesSlide(index);
            FLASH_DBG(8, "MP_ARM_WEAPON_SELECT Active %d ", index);
            GetSoundManager()->Play("sfx_tap_continue", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        }
        break;
    }

    case BUTTON_PRIMARY_WEAPON: {
        FlashArrowMenu *arrowMenu = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_D4]);
        if (CanPressBtn()) {
            FLASH_DBG(8, "MP_PRIMARY_WEAPON ");
            GetSoundManager()->Play("sfx_tap_continue", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
            if (m_unk_C4 != MODE_PRIMARY_WEAPON)
                ActivateMode(MODE_PRIMARY_WEAPON);
        }
        arrowMenu->RefreshMenuButtons();
        break;
    }

    case BUTTON_SECONDARY_WEAPON: {
        FlashArrowMenu *arrowMenu = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_D4]);
        if (CanPressBtn()) {
            FLASH_DBG(8, "MP_SECONDARY_WEAPON ");
            GetSoundManager()->Play("sfx_tap_continue", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
            if (m_unk_C4 != MODE_SECONDARY_WEAPON)
                ActivateMode(MODE_SECONDARY_WEAPON);
        }
        arrowMenu->RefreshMenuButtons();
        break;
    }

    case BUTTON_SKILL: {
        FlashArrowMenu *arrowMenu = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_D4]);
        if (CanPressBtn()) {
            FLASH_DBG(8, "IGM_SELECT_SKILL ");
            GetSoundManager()->Play("sfx_tap_continue", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
            if (m_unk_C4 != MODE_SKILL)
                ActivateMode(MODE_SKILL);
        }
        arrowMenu->RefreshMenuButtons();
        break;
    }

    case BUTTON_UNLOCK_PRIMARY:
        if (CanPressBtn()) {
            TryToBuyItem(GetWeaponPrimWeaponInfoIGM(m_unk_C8)->m_unk_24);
            FLASH_DBG(8, "IGM_WS_PRIM_UNLOCK ");
            GetSoundManager()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        }
        break;

    case BUTTON_UNLOCK_SECONDARY:
        if (CanPressBtn()) {
            TryToBuyItem(GetWeaponSecWeaponInfoIGM(m_unk_CC)->m_unk_24);
            FLASH_DBG(8, "IGM_WS_SEC_UNLOCK ");
            GetSoundManager()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        }
        break;

    case BUTTON_UNLOCK_SKILL:
        if (CanPressBtn()) {
            TryToBuyItem(GetSkillInfoIGM(m_unk_D0)->m_unk_14);
            FLASH_DBG(8, "IGM_WS_SKILL_UNLOCK ");
            GetSoundManager()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        }
        break;

    case BUTTON_CONTINUE:
        if (CanPressBtn()) {
            GetSoundManager()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
            FLASH_DBG(8, "MP_WS_CONTINUE");
            if (static_cast<unsigned int>(m_unk_C8) < PRIMARY_WEAPON_COUNT &&
                static_cast<unsigned int>(m_unk_CC) < SECONDARY_WEAPON_COUNT &&
                static_cast<unsigned int>(m_unk_D0) < SKILL_COUNT) {
                ProcessContinueButton();
                if (m_unk_C1) {
                    FlashManager::GetInstance()->SetVisible("Cursor_IG", false, false);
                    Application::GetInstance()->m_unk_99 = true;
                    OnFirstRun(true);
                }
                m_unk_C2 = false;
                FlashManager::GetInstance()->PopMenu(false);
            }
        } else {
            GetFlashEventManager()->GetObject(BUTTON_CONTINUE)->SetState(0);
        }
        break;

    case BUTTON_BACK:
        if (CanPressBtn()) {
            FLASH_DBG(8, "BACK");
            GetSoundManager()->Play("sfx_dealer_int_wrong_answer", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
            if (m_unk_C1)
                OnFirstRun(false);
            m_unk_C2 = false;
            FlashManager::GetInstance()->PopMenu(false);
        } else {
            GetFlashEventManager()->GetObject(event.m_unk_20)->SetState(0);
        }
        break;

    default:
        break;
    }
}

}
