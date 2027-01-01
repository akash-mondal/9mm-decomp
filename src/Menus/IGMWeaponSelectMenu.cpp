#include "glitch/ps/PSConstants.h"
#include "game/GlobalEventManager.h"
// Menus/IGMWeaponSelectMenu.cpp
// Choice of weapons and skill in the multiplayer game.
#include "Menus/IGMWeaponSelectMenu.h"
#include "Menus/ConfrimForActionMenuState.h"
#include "game/Application.h"
#include "game/CArmorManager.h"
#include "game/CGameProgress.h"
#include "game/CLevel.h"
#include "game/CStrings.h"
#include "game/CUpgradesManager.h"
#include "game/CWeaponManager.h"
#include "game/FlashArrowMenu.h"
#include "game/FlashButton.h"
#include "game/FlashEventManager.h"
#include "game/FlashManager.h"
#include "game/MpManager.h"
#include "game/MpProfile.h"
#include "game/SSkillData.h"
#include "game/SWeaponSelectData.h"
#include "game/VoxSoundManager.h"
#include "gameswf/edit_text_character.h"
#include "glitch/core/vector3d.h"
#include <cstdio>
#include <cstring>

void FLASH_DBG(int, char *, ...);
void GXCharToChar(char *, const char *, bool);
void FormatNumber(char *, int, int, bool);
std::string IntToString(int);
const SWeaponSelectData *GetWeaponPrimWeaponInfoIGM(int);
const SWeaponSelectData *GetWeaponSecWeaponInfoIGM(int);
const SSkillData *GetSkillInfoIGM(int);

enum SelectMode
{
    MODE_PRIMARY_WEAPON,
    MODE_SECONDARY_WEAPON,
    MODE_SKILL,
    MODE_COUNT
};

// What the arrow keys move in.
enum FocusRow
{
    ROW_SLOTS,
    ROW_SLIDER,
    ROW_BUTTONS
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

enum
{
    PRIMARY_WEAPON_COUNT = 16,
    SECONDARY_WEAPON_COUNT = 8,
    SKILL_COUNT = 19,

    // Skill ids 16 to 18 are the three kinds of armor.
    SKILL_FIRST_ARMOR = 16,
    SKILL_LAST_ARMOR = 18,

    LANGUAGE_4 = 4,
    LANGUAGE_7 = 7,
    LANGUAGE_9 = 9
};

static const char *GetString(int id)
{
    CStrings *strings = Application::GetInstance()->m_unk_44;
    return strings->m_unk_0 + strings->m_unk_4[id];
}

static FlashEventManager *GetFlashEventManager()
{
    return FlashManager::GetInstance()->GetEvManager();
}

DEFINED_IN_HEADER(SWeaponSelectData::SWeaponSelectData()
{
})

namespace Menus {

IGMWeaponSelectMenu::IGMWeaponSelectMenu()
    : MenuState("IGMWeaponSelectMenu"), m_unk_C1(true), m_unk_C2(false), m_unk_C4(-1), m_unk_C8(0), m_unk_CC(0),
      m_unk_D0(0), m_unk_D4(0), m_unk_D8(-1), m_unk_10C(-1)
{
    m_unk_90.push_back(0x11);

    std::vector<std::string> items;
    items.clear();
    FlashArrowMenu *arrowMenu = new FlashArrowMenu("btn_arrow_small_right_igm", BUTTON_ARROW_RIGHT,
                                                   "btn_arrow_small_left_igm", BUTTON_ARROW_LEFT, items, 5, 0, true,
                                                   BUTTON_SLIDER, false);
    arrowMenu->SetActiveSpot("slider_line_igm");
    m_unk_5C.push_back(arrowMenu);
    m_unk_D4 = m_unk_5C.size() - 1;

    m_unk_5C.push_back(new FlashButton("primary_slot_igm", BUTTON_PRIMARY_WEAPON, "txt_title_primary_igm", 0x269, false, false));
    m_unk_5C.push_back(new FlashButton("secondary_slot_igm", BUTTON_SECONDARY_WEAPON, "txt_title_secondary_igm", 0x26a, false, false));
    m_unk_5C.push_back(new FlashButton("skill_slot_igm", BUTTON_SKILL, "txt_title_skill_igm", 0x26c, false, false));
    m_unk_5C.push_back(new FlashButton("btn_mp_continue_igm", BUTTON_CONTINUE, "txt_continue_igm", 0x31c, true, false));
    m_unk_5C.push_back(new FlashButton("btn_igmback", BUTTON_BACK, "txt_back", 0x2fc, false, false));
    m_unk_5C.push_back(new FlashButton("btn_getit_primary", BUTTON_UNLOCK_PRIMARY, NULL, -1, false, false));
    m_unk_10C = m_unk_5C.size() - 1;
    m_unk_5C.push_back(new FlashButton("btn_getit_secondary", BUTTON_UNLOCK_SECONDARY, NULL, -1, false, false));
    m_unk_5C.push_back(new FlashButton("btn_getit_skill", BUTTON_UNLOCK_SKILL, NULL, -1, false, false));

    FillWeaponVectors();
    for (int i = 0; i < MODE_COUNT; ++i) {
        m_unk_110[i] = "lock_" + IntToString(i + 1);
    }

    m_unk_11C = FlashCharacter("txt_credits_armory", false);
    m_unk_144 = FlashCharacter("mc_credits_armory", false);
    m_unk_174 = new FlashCharacter("small_selection_igm", false);
    m_unk_178 = new FlashCharacter("getit_hightlight", false);
}

void IGMWeaponSelectMenu::FillWeaponVectors()
{
    std::string name;
    m_unk_100.resize(MODE_COUNT);
    for (int i = 0; i < PRIMARY_WEAPON_COUNT; ++i) {
        name = GetWeaponPrimWeaponInfoIGM(i)->m_unk_4;
        m_unk_DC.push_back(name);
    }
    for (int i = 0; i < SECONDARY_WEAPON_COUNT; ++i) {
        name = GetWeaponSecWeaponInfoIGM(i)->m_unk_4;
        m_unk_E8.push_back(name);
    }
    for (int i = 0; i < SKILL_COUNT; ++i) {
        name = GetSkillInfoIGM(i)->m_unk_4;
        m_unk_F4.push_back(name);
    }
}

IGMWeaponSelectMenu::~IGMWeaponSelectMenu()
{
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

    char moneyBuf[32];
    FormatNumber(moneyBuf, CGameProgress::GetInstance()->m_upgradesManager.m_unk_0, 0x1f, true);
    m_unk_11C.SetText(moneyBuf, true);
    m_unk_11C.SetVisible(true);
    m_unk_144.SetVisible(true);

    HideAllUnlockButtons();
    SetStaticTexts();
    GetFlashEventManager()->SetHandler(this);

    for (int i = 0; i < m_unk_5C.size(); ++i) {
        FlashEventableObject *obj = m_unk_5C[i];
        if (obj->m_unk_C == 0xc) {
            static_cast<FlashArrowMenu *>(obj)->AddMenuBtnsForEvents();
            m_unk_D8 = i;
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
        if (m_unk_C2)
            ActivateMode(m_unk_C4);
        else
            ActivateMode(MODE_PRIMARY_WEAPON);
        GetFlashEventManager()->GetObject(0x14)->SetState(0);
    }

    static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_D4])->RefreshMenuButtons();
    GetFlashEventManager()->SetMenuBehavior(static_cast<FlashEventManager::MenuBehavior>(1));

    m_unk_16C = 0;
    m_unk_170 = 1;
    FocusButton(1);
    m_unk_174->SetVisible(false);
    m_unk_178->SetVisible(false);
    flash->SetVisible("small_selection_igm2", true, false);
    Application::GetInstance()->m_unk_99 = 0;
}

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
        VoxSoundManager::GetInstance()->Play("sfx_tap_continue", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        break;
    }

    case BUTTON_ARROW_RIGHT: {
        FlashArrowMenu *arrowMenu = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_D4]);
        if (!arrowMenu->IsSlideingNow()) {
            arrowMenu->GoForward(-1);
            int index = arrowMenu->GetCurrentMenuIndex();
            ProcesSlide(index);
            FLASH_DBG(8, "MP_ARM_WEAPON_SELECT Active %d ", index);
            VoxSoundManager::GetInstance()->Play("sfx_tap_continue", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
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
            VoxSoundManager::GetInstance()->Play("sfx_tap_continue", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        }
        break;
    }

    case BUTTON_PRIMARY_WEAPON: {
        FlashArrowMenu *arrowMenu = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_D4]);
        if (CanPressBtn()) {
            FLASH_DBG(8, "MP_PRIMARY_WEAPON ");
            VoxSoundManager::GetInstance()->Play("sfx_tap_continue", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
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
            VoxSoundManager::GetInstance()->Play("sfx_tap_continue", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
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
            VoxSoundManager::GetInstance()->Play("sfx_tap_continue", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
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
            VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        }
        break;

    case BUTTON_UNLOCK_SECONDARY:
        if (CanPressBtn()) {
            TryToBuyItem(GetWeaponSecWeaponInfoIGM(m_unk_CC)->m_unk_24);
            FLASH_DBG(8, "IGM_WS_SEC_UNLOCK ");
            VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        }
        break;

    case BUTTON_UNLOCK_SKILL:
        if (CanPressBtn()) {
            TryToBuyItem(GetSkillInfoIGM(m_unk_D0)->m_unk_14);
            FLASH_DBG(8, "IGM_WS_SKILL_UNLOCK ");
            VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        }
        break;

    case BUTTON_CONTINUE:
        if (CanPressBtn()) {
            VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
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
            VoxSoundManager::GetInstance()->Play("sfx_dealer_int_wrong_answer", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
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
        const char *icon = GetWeaponPrimWeaponInfoIGM(m_unk_C8)->m_unk_0.c_str();
        FlashManager::GetInstance()->SetVisible(icon, true, false);
    }
    if (static_cast<unsigned int>(m_unk_CC) < SECONDARY_WEAPON_COUNT) {
        const char *icon = GetWeaponSecWeaponInfoIGM(m_unk_CC)->m_unk_0.c_str();
        FlashManager::GetInstance()->SetVisible(icon, true, false);
    }
    if (static_cast<unsigned int>(m_unk_D0) < SKILL_COUNT) {
        const char *icon = GetSkillInfoIGM(m_unk_D0)->m_unk_0.c_str();
        FlashManager::GetInstance()->SetVisible(icon, true, false);
    }

    SetWeaponData();
}

void IGMWeaponSelectMenu::HideAllWeapons()
{
    FlashManager *flash = FlashManager::GetInstance();
    SWeaponSelectData weaponData;
    SSkillData skillData;

    for (int i = 0; i < 16; ++i) {
        weaponData = *GetWeaponPrimWeaponInfoIGM(i);
        flash->SetVisible(weaponData.m_unk_0.c_str(), false, false);
        flash->SetVisible(weaponData.m_unk_4.c_str(), false, false);
    }

    for (int i = 0; i < 8; ++i) {
        weaponData = *GetWeaponSecWeaponInfoIGM(i);
        flash->SetVisible(weaponData.m_unk_0.c_str(), false, false);
        flash->SetVisible(weaponData.m_unk_4.c_str(), false, false);
    }

    for (int i = 0; i < 19; ++i) {
        skillData = *GetSkillInfoIGM(i);
        flash->SetVisible(skillData.m_unk_0.c_str(), false, false);
        flash->SetVisible(skillData.m_unk_4.c_str(), false, false);
    }
}

void IGMWeaponSelectMenu::FocusRightControl()
{
    int index = m_unk_A4;
    if (m_unk_16C == ROW_SLOTS) {
        ++index;
        if (index >= 5)
            index = 1;
        m_unk_170 = index;
    } else if (m_unk_16C == ROW_SLIDER) {
        FlashArrowMenu *arrowMenu = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_D4]);
        if (!arrowMenu->IsSlideingNow()) {
            arrowMenu->GoForward(-1);
            int item = arrowMenu->GetCurrentMenuIndex();
            ProcesSlide(item);
            FLASH_DBG(8, "MP_ARM_WEAPON_SELECT Active %d ", item);
            VoxSoundManager::GetInstance()->Play("sfx_tap_continue", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        }
    } else if (m_unk_16C == ROW_BUTTONS) {
        if (index == 5) {
            index = m_unk_10C + m_unk_C4;
            if (m_unk_5C[index]->m_unk_4 != 0)
                index = 4;
            else
                m_unk_178->SetVisible(true);
        } else if (index >= 6 && index <= 8) {
            m_unk_178->SetVisible(false);
            index = 4;
        } else if (index == 4) {
            if (m_unk_5C[5]->m_unk_4 == 0) {
                index = 5;
            } else {
                index = m_unk_10C + m_unk_C4;
                if (m_unk_5C[index]->m_unk_4 != 0)
                    return;
                m_unk_178->SetVisible(true);
            }
        } else {
            return;
        }
    } else {
        return;
    }
    if (m_unk_A4 != index)
        FocusButton(index);
}

void IGMWeaponSelectMenu::FocusLeftControl()
{
    int index = m_unk_A4;
    if (m_unk_16C == ROW_SLOTS) {
        --index;
        if (index <= 0)
            index = 3;
        m_unk_170 = index;
    } else if (m_unk_16C == ROW_SLIDER) {
        FlashArrowMenu *arrowMenu = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_D4]);
        if (!arrowMenu->IsSlideingNow()) {
            arrowMenu->GoBackward(-1);
            int item = arrowMenu->GetCurrentMenuIndex();
            ProcesSlide(item);
            FLASH_DBG(8, "MP_ARM_WEAPON_SELECT Active %d ", item);
            VoxSoundManager::GetInstance()->Play("sfx_tap_continue", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        }
    } else if (m_unk_16C == ROW_BUTTONS) {
        if (index == 5) {
            index = 4;
        } else if (index >= 6 && index <= 8) {
            if (m_unk_5C[5]->m_unk_4 == 0)
                index = 5;
            else
                index = 4;
        } else if (index == 4) {
            index = m_unk_10C + m_unk_C4;
            if (m_unk_5C[index]->m_unk_4 != 0) {
                if (m_unk_5C[5]->m_unk_4 != 0)
                    return;
                index = 5;
            }
        } else {
            return;
        }
    } else {
        return;
    }
    if (m_unk_A4 != index)
        FocusButton(index);
}

void IGMWeaponSelectMenu::ProcesSlide(int item)
{
    HideAllUnlockButtons();

    if (m_unk_C4 == 0) {
        FlashManager::GetInstance()->SetVisible(GetWeaponPrimWeaponInfoIGM(m_unk_C8)->m_unk_0.c_str(), false, false);
        m_unk_C8 = item;
        FlashManager::GetInstance()->SetVisible(GetWeaponPrimWeaponInfoIGM(item)->m_unk_0.c_str(), true, false);
    } else if (m_unk_C4 == 1) {
        FlashManager::GetInstance()->SetVisible(GetWeaponSecWeaponInfoIGM(m_unk_CC)->m_unk_0.c_str(), false, false);
        m_unk_CC = item;
        FlashManager::GetInstance()->SetVisible(GetWeaponSecWeaponInfoIGM(item)->m_unk_0.c_str(), true, false);
    } else if (m_unk_C4 == 2) {
        FlashManager::GetInstance()->SetVisible(GetSkillInfoIGM(m_unk_D0)->m_unk_0.c_str(), false, false);
        m_unk_D0 = item;
        FlashManager::GetInstance()->SetVisible(GetSkillInfoIGM(item)->m_unk_0.c_str(), true, false);
    }

    ShowUnlockButtonIfNeeded();
    SetWeaponData();
}

void IGMWeaponSelectMenu::SetWeaponData()
{
    FlashManager *flash = FlashManager::GetInstance();

    switch (m_unk_C4) {
    case MODE_PRIMARY_WEAPON: {
        char text[1024];
        SWeaponSelectData weapon(*GetWeaponPrimWeaponInfoIGM(m_unk_C8));
        bool specialNameLayout = Application::GetInstance()->m_unk_88 == LANGUAGE_9;
        GXCharToChar(text, GetString(weapon.m_unk_C), false);
        flash->SetText("txt_primaryname_igm", text, false, specialNameLayout);
        GXCharToChar(text, GetString(weapon.m_unk_10), false);
        flash->SetText("txt_primary_accuracy_data_igm", text, false);
        GXCharToChar(text, GetString(weapon.m_unk_14), false);
        flash->SetText("txt_primary_damage_data_igm", text, false);
        GXCharToChar(text, GetString(weapon.m_unk_18), false);
        flash->SetText("txt_primary_firerate_data_igm", text, false);
        GXCharToChar(text, GetString(weapon.m_unk_1C), false);
        flash->SetText("txt_primary_capacity_data_igm", text, false);
        break;
    }

    case MODE_SECONDARY_WEAPON: {
        char text[1024];
        SWeaponSelectData weapon(*GetWeaponSecWeaponInfoIGM(m_unk_CC));
        GXCharToChar(text, GetString(weapon.m_unk_C), false);
        flash->SetText("txt_secondaryname_igm", text, false);
        GXCharToChar(text, GetString(weapon.m_unk_10), false);
        flash->SetText("txt_secondary_accuracy_data_igm", text, false);
        GXCharToChar(text, GetString(weapon.m_unk_14), false);
        flash->SetText("txt_secondary_damage_data_igm", text, false);
        GXCharToChar(text, GetString(weapon.m_unk_18), false);
        flash->SetText("txt_secondary_firerate_data_igm", text, false);
        GXCharToChar(text, GetString(weapon.m_unk_1C), false);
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
            else if (skill.m_unk_10 >= 4 && skill.m_unk_10 <= 6) {
                nameScale = 0.6f;
            }
            else
                nameScale = 0.8f;
        } else if (Application::GetInstance()->m_unk_88 == LANGUAGE_4) {
            if (skill.m_unk_10 == 16 || skill.m_unk_10 == 17) {
                nameScale = 0.8f;
            }
            else if (skill.m_unk_10 == 18) {
                nameScale = 0.75f;
            }
        }

        const CArmorManager *armorManager = CGameProgress::GetInstance()->m_upgradesManager.m_armorManager;

        GXCharToChar(text, GetString(skill.m_unk_8), false);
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

        if (skill.m_unk_C > -1) {

            GXCharToChar(text, GetString(skill.m_unk_C), false);

            flash->SetText("txt_skill_info_igm", text, false);
        }
        break;
    }

    default:
        break;
    }
}


void IGMWeaponSelectMenu::ShowUnlockButtonIfNeeded()
{
    int index;
    int item;
    switch (m_unk_C4) {
    case MODE_PRIMARY_WEAPON:
        item = GetWeaponPrimWeaponInfoIGM(m_unk_C8)->m_unk_24;
        index = m_unk_C8;
        break;
    case MODE_SECONDARY_WEAPON:
        item = GetWeaponSecWeaponInfoIGM(m_unk_CC)->m_unk_24;
        index = m_unk_CC;
        break;
    case MODE_SKILL:
        item = GetSkillInfoIGM(m_unk_D0)->m_unk_14;
        index = m_unk_D0;
        break;
    }

    if (!m_unk_100[m_unk_C4][index] && (m_unk_C4 != MODE_SKILL || index != 0)) {
        char text[1024];
        GXCharToChar(text, GetString(0x485), false);
        FlashManager::GetInstance()->SetText("txt_unlock_desc", text, false);
        FlashManager::GetInstance()->SetVisible("txt_unlock_desc", true, false);
        m_unk_5C[m_unk_10C + m_unk_C4]->SetState(0);

        const char *lock = m_unk_110[m_unk_C4].c_str();
        FlashManager::GetInstance()->SetVisible(lock, true, false);

        std::string price = IntToString(CGameProgress::GetInstance()->m_upgradesManager.GetItemCost(item));
        std::string priceField = "txt_price_" + IntToString(m_unk_C4 + 1);
        FlashManager::GetInstance()->SetText(priceField.c_str(), price.c_str(), false);
        FlashManager::GetInstance()->SetVisible(priceField.c_str(), true, false);
    } else {
        const char *lock = m_unk_110[m_unk_C4].c_str();
        FlashManager::GetInstance()->SetVisible(lock, false, false);
    }
    ShowTexts(m_unk_C4, true);
}

void IGMWeaponSelectMenu::FillItemUnlockStatus(bool onlyCurrent)
{
    if (onlyCurrent) {
        int item;
        int index;
        switch (m_unk_C4) {
        case MODE_PRIMARY_WEAPON:
            item = GetWeaponPrimWeaponInfoIGM(m_unk_C8)->m_unk_24;
            index = m_unk_C8;
            break;
        case MODE_SECONDARY_WEAPON:
            item = GetWeaponSecWeaponInfoIGM(m_unk_CC)->m_unk_24;
            index = m_unk_CC;
            break;
        case MODE_SKILL:
            item = GetSkillInfoIGM(m_unk_D0)->m_unk_14;
            index = m_unk_D0;
            break;
        }
        m_unk_100[m_unk_C4][index] = IsItemUnlocked(m_unk_C4, item);
    } else {
        m_unk_100.clear();
        m_unk_100.resize(MODE_COUNT);
        for (int i = 0; i < PRIMARY_WEAPON_COUNT; ++i) {
            bool unlocked = IsItemUnlocked(MODE_PRIMARY_WEAPON, GetWeaponPrimWeaponInfoIGM(i)->m_unk_24);
            float alpha = unlocked ? 1.0f : 0.3f;
            const char *name = GetWeaponPrimWeaponInfoIGM(i)->m_unk_4.c_str();
            FlashManager::GetInstance()->SetAlpha(name, alpha);
            m_unk_100[MODE_PRIMARY_WEAPON].push_back(unlocked);
        }
        for (int i = 0; i < SECONDARY_WEAPON_COUNT; ++i) {
            bool unlocked = IsItemUnlocked(MODE_SECONDARY_WEAPON, GetWeaponSecWeaponInfoIGM(i)->m_unk_24);
            float alpha = unlocked ? 1.0f : 0.3f;
            const char *name = GetWeaponSecWeaponInfoIGM(i)->m_unk_4.c_str();
            FlashManager::GetInstance()->SetAlpha(name, alpha);
            m_unk_100[MODE_SECONDARY_WEAPON].push_back(unlocked);
        }
        for (int i = 0; i < SKILL_COUNT; ++i) {
            bool unlocked = IsItemUnlocked(MODE_SKILL, GetSkillInfoIGM(i)->m_unk_14);
            float alpha = unlocked ? 1.0f : 0.3f;
            const char *name = GetSkillInfoIGM(i)->m_unk_4.c_str();
            FlashManager::GetInstance()->SetAlpha(name, alpha);
            m_unk_100[MODE_SKILL].push_back(unlocked);
        }
    }
}

void IGMWeaponSelectMenu::PrepLockIcons()
{
    if (!m_unk_100[MODE_PRIMARY_WEAPON][m_unk_C8])
        FlashManager::GetInstance()->SetVisible(m_unk_110[MODE_PRIMARY_WEAPON].c_str(), true, false);
    else
        FlashManager::GetInstance()->SetVisible(m_unk_110[MODE_PRIMARY_WEAPON].c_str(), false, false);
    if (!m_unk_100[MODE_SECONDARY_WEAPON][m_unk_CC])
        FlashManager::GetInstance()->SetVisible(m_unk_110[MODE_SECONDARY_WEAPON].c_str(), true, false);
    else
        FlashManager::GetInstance()->SetVisible(m_unk_110[MODE_SECONDARY_WEAPON].c_str(), false, false);
    if (!m_unk_100[MODE_SKILL][m_unk_D0] && m_unk_D0 != 0)
        FlashManager::GetInstance()->SetVisible(m_unk_110[MODE_SKILL].c_str(), true, false);
    else
        FlashManager::GetInstance()->SetVisible(m_unk_110[MODE_SKILL].c_str(), false, false);
}

void IGMWeaponSelectMenu::ProcessContinueButton()
{
    int primWeaponId = GetWeaponPrimWeaponInfoIGM(m_unk_C8)->m_unk_20;
    int secWeaponId = GetWeaponSecWeaponInfoIGM(m_unk_CC)->m_unk_20;
    int skillId = GetSkillInfoIGM(m_unk_D0)->m_unk_10;

    if (m_unk_100[0][m_unk_C8]) {
        MpProfile::GetInstance()->m_unk_14 = primWeaponId;
    } else {
        if (MpProfile::GetInstance()->m_unk_14 <= 0) {
            MpProfile::GetInstance()->m_unk_14 = 0x13a2;
        }
    }

    if (m_unk_100[1][m_unk_CC]) {
        MpProfile::GetInstance()->m_unk_18 = secWeaponId;
    } else {
        if (MpProfile::GetInstance()->m_unk_18 <= 0) {
            MpProfile::GetInstance()->m_unk_18 = 0x235d;
        }
    }

    if (m_unk_100[2][m_unk_D0]) {
        MpProfile::GetInstance()->m_unk_1C = skillId;
        return;
    }
    if (MpProfile::GetInstance()->m_unk_1C <= 0) {
        MpProfile::GetInstance()->m_unk_1C = -1;
    }
}

bool IGMWeaponSelectMenu::IsItemUnlocked(int type, int item)
{
    int mode;
    int id;
    if (type != -1) {
        mode = type;
        id = item;
    } else {
        mode = m_unk_C4;
        switch (mode) {
        case MODE_PRIMARY_WEAPON:
            id = GetWeaponPrimWeaponInfoIGM(m_unk_C8)->m_unk_24;
            break;
        case MODE_SECONDARY_WEAPON:
            id = GetWeaponSecWeaponInfoIGM(m_unk_CC)->m_unk_24;
            break;
        case MODE_SKILL:
            id = GetSkillInfoIGM(m_unk_D0)->m_unk_14;
            break;
        }
    }

    if (id == -1)
        return true;

    bool unlocked = false;
    if (mode == MODE_PRIMARY_WEAPON || mode == MODE_SECONDARY_WEAPON)
        unlocked = CGameProgress::GetInstance()->m_upgradesManager.IsItemUnlocked(id, 0);
    else if (mode == MODE_SKILL)
        unlocked = CGameProgress::GetInstance()->m_upgradesManager.IsItemUnlocked(id, 0);
    return unlocked;
}

void IGMWeaponSelectMenu::TryToBuyItem(int item)
{
    m_unk_C2 = true;
    if (m_unk_C4 == MODE_SKILL && CGameProgress::GetInstance()->m_upgradesManager.IsItemLockedForPurchase(item)) {
        FlashManager::GetInstance()->PushMenu("ConfrimForActionMenuState", false);
        FlashManager::GetInstance()->ConfrimForActionMenu()->SetWantedItemId(item);
        FlashManager::GetInstance()->ConfrimForActionMenu()->SetConfirmActionType(0xe);
        FlashManager::GetInstance()->ConfrimForActionMenu()->ShowConfirmText();
    } else if (CGameProgress::GetInstance()->m_upgradesManager.CanAffordItem(item)) {
        FlashManager::GetInstance()->PushMenu("ConfrimForActionMenuState", false);
        FlashManager::GetInstance()->ConfrimForActionMenu()->SetWantedItemId(item);
        FlashManager::GetInstance()->ConfrimForActionMenu()->SetConfirmActionType(4);
        FlashManager::GetInstance()->ConfrimForActionMenu()->ShowConfirmText();
    } else {
        FlashManager::GetInstance()->PushMenu("ConfrimForActionMenuState", false);
        FlashManager::GetInstance()->ConfrimForActionMenu()->SetConfirmActionType(0xd);
        FlashManager::GetInstance()->ConfrimForActionMenu()->ShowConfirmText();
    }
}

void IGMWeaponSelectMenu::OnFirstRun(bool useSelection)
{
    MpManager::GetInstance()->MP_UpdatePlayerActiveSkill();
    CLevel::GetLevel()->m_weaponManager->InitMPWeapons(useSelection, false);
    if (MpManager::GetInstance()->IsServer())
        MpManager::GetInstance()->MP_UpdateAloneStatus();
    else
        MpManager::GetInstance()->MP_AddStartMatchMessage(false);
    m_unk_C1 = false;
}

void IGMWeaponSelectMenu::LostFocus()
{
    MenuState::LostFocus();
    FlashManager::GetInstance()->SetVisible("btn_igmback", false, false);
    GetFlashEventManager()->RemoveAllObjects();
    GetFlashEventManager()->SetHandler(0);
    for (int i = 0; i < m_unk_5C.size(); ++i) {
        FlashEventableObject *object = m_unk_5C[i];
        if (object->m_unk_C == 0)
            object->SetState(4);
    }
}

void IGMWeaponSelectMenu::FocusLowerControl()
{
    int index;
    if (m_unk_16C == ROW_SLOTS) {
        m_unk_16C = ROW_SLIDER;
        m_unk_174->SetVisible(true);
        index = 0;
    } else if (m_unk_16C == ROW_SLIDER) {
        index = m_unk_10C + m_unk_C4;
        if (m_unk_5C[index]->m_unk_4 == 4)
            index = 4;
        else
            m_unk_178->SetVisible(true);
        m_unk_16C = ROW_BUTTONS;
        m_unk_174->SetVisible(false);
    } else if (m_unk_16C == ROW_BUTTONS) {
        m_unk_16C = ROW_SLOTS;
        index = m_unk_170;
        m_unk_178->SetVisible(false);
    } else {
        return;
    }
    if (m_unk_A4 != index)
        FocusButton(index);
}

void IGMWeaponSelectMenu::FocusUpperControl()
{
    int index;
    if (m_unk_16C == ROW_SLOTS) {
        index = m_unk_10C + m_unk_C4;
        if (m_unk_5C[index]->m_unk_4 == 4)
            index = 4;
        else
            m_unk_178->SetVisible(true);
        m_unk_16C = ROW_BUTTONS;
    } else if (m_unk_16C == ROW_SLIDER) {
        m_unk_16C = ROW_SLOTS;
        index = m_unk_170;
        m_unk_174->SetVisible(false);
    } else if (m_unk_16C == ROW_BUTTONS) {
        m_unk_16C = ROW_SLIDER;
        m_unk_174->SetVisible(true);
        m_unk_178->SetVisible(false);
        index = 0;
    } else {
        return;
    }
    if (m_unk_A4 != index)
        FocusButton(index);
}

void IGMWeaponSelectMenu::SetStaticTexts()
{
    FlashManager *flash = FlashManager::GetInstance();
    char text[1024];

    GXCharToChar(text, GetString(0x40b), false);
    flash->SetText("txt_select_weapon_igm", text, false);
    flash->SetVisible("txt_select_weapon_igm", true, false);

    GXCharToChar(text, GetString(0x269), false);
    flash->SetText("txt_title_primary_igm", text, false);
    flash->SetVisible("txt_title_primary_igm", true, false);

    GXCharToChar(text, GetString(0x26a), false);
    flash->SetText("txt_title_secondary_igm", text, false);
    flash->SetVisible("txt_title_secondary_igm", true, false);

    GXCharToChar(text, GetString(0x26c), false);
    flash->SetText("txt_title_skill_igm", text, false);
    flash->SetVisible("txt_title_skill_igm", true, false);

    GXCharToChar(text, GetString(0x26d), false);
    flash->SetText("txt_primary_accuracy_igm", text, false);

    GXCharToChar(text, GetString(0x26e), false);
    flash->SetText("txt_primary_damage_igm", text, false);

    GXCharToChar(text, GetString(0x26f), false);
    flash->SetText("txt_primary_firerate_igm", text, false);

    GXCharToChar(text, GetString(0x270), false);
    flash->SetText("txt_primary_capacity_igm", text, false);

    GXCharToChar(text, GetString(0x26d), false);
    flash->SetText("txt_secondary_accuracy_igm", text, false);

    GXCharToChar(text, GetString(0x26e), false);
    flash->SetText("txt_secondary_damage_igm", text, false);

    GXCharToChar(text, GetString(0x26f), false);
    flash->SetText("txt_secondary_firerate_igm", text, false);

    GXCharToChar(text, GetString(0x270), false);
    flash->SetText("txt_secondary_capacity_igm", text, false);

    GXCharToChar(text, GetString(0x390), false);
    float scale = (Application::GetInstance()->m_unk_88 == LANGUAGE_7) ? 0.9f : 1.0f;
    flash->SetTextScaled("txt_getit_primary", text, false, scale);
    flash->SetVisible("txt_getit_primary", true, false);
    flash->SetTextScaled("txt_getit_secondary", text, false, scale);
    flash->SetVisible("txt_getit_secondary", true, false);
    flash->SetTextScaled("txt_getit_skill", text, false, scale);
    flash->SetVisible("txt_getit_skill", true, false);
}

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

void IGMWeaponSelectMenu::HideAllUnlockButtons()
{
    FlashManager::GetInstance()->SetVisible("txt_unlock_desc", false, false);
    m_unk_5C[m_unk_10C]->SetState(4);
    m_unk_5C[m_unk_10C + 1]->SetState(4);
    m_unk_5C[m_unk_10C + 2]->SetState(4);
}

void IGMWeaponSelectMenu::HandleKeyboardEvent(EvKeyboard *event)
{
    MenuState::HandleKeyboardEvent(event);
}

bool IGMWeaponSelectMenu::CanPressBtn()
{
    if (m_unk_D8 < 0 || static_cast<unsigned int>(m_unk_D8) >= m_unk_5C.size())
        return false;
    FlashArrowMenu *arrow = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_D8]);
    return !arrow->IsSlideingNow();
}

void IGMWeaponSelectMenu::HandleMouseMoveEvent(const SEventInfo &event)
{
    if (event.m_unk_20 == BUTTON_ARROW_RIGHT || event.m_unk_20 == BUTTON_ARROW_LEFT)
        return;

    MenuState::HandleMouseMoveEvent(event);

    if (event.m_unk_20 == BUTTON_SLIDER) {
        FocusButton(0);
        m_unk_16C = ROW_SLIDER;
        m_unk_174->SetVisible(true);
    } else if (m_unk_A4 >= 1 && m_unk_A4 <= 3) {
        m_unk_16C = ROW_SLOTS;
        m_unk_174->SetVisible(false);
    } else {
        m_unk_16C = ROW_BUTTONS;
        m_unk_174->SetVisible(false);
        if (m_unk_A4 >= 6 && m_unk_A4 <= 8) {
            m_unk_178->SetVisible(true);
            return;
        }
    }
    m_unk_178->SetVisible(false);
}

bool IGMWeaponSelectMenu::Notify(const MenuWidget *, int)
{
    return true;
}

void IGMWeaponSelectMenu::Update()
{
}

}
