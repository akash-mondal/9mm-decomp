#include "glitch/ps/PSConstants.h"
#include "Menus/CreateGameMenu.h"
#include "Menus/MpCreateAdvancedMenu.h"
#include "Menus/MainMenuConfirm.h"
#include "game/Application.h"
#include "game/CGameSettings.h"
#include "game/CStrings.h"
#include "game/Comms.h"
#include "game/EvKeyboard.h"
#include "game/FlashArrowMenu.h"
#include "game/FlashButton.h"
#include "game/FlashCharacter.h"
#include "game/FlashEventManager.h"
#include "game/FlashManager.h"
#include "game/FlashMultiTextButton.h"
#include "game/FlashSwitchButtonCopSt.h"
#include "game/GS_Loading.h"
#include "game/MpManager.h"
#include "game/VoxSoundManager.h"
#include "game/gxStateStack.h"
#include "glitch/core/vector3d.h"
#include <cstdio>

void FLASH_DBG(int, char *, ...);
void GXCharToChar(char *, const char *, bool);
struct SLevelInfoMP
{
    const char *m_mapPath;
    int m_unk_4;
    int m_nameId;
};
const SLevelInfoMP *GetLevelInfoMP(int);
const SLevelInfoMP *GetIGMLevelInfoMP(int);
enum
{
    EVENT_SLIDE = 0,
    EVENT_CLICK = 2,

    SLIDER_LEVEL = 257,
    BUTTON_LEVEL_FORWARD = 258,
    BUTTON_LEVEL_BACKWARD = 259,
    BUTTON_BACK = 260,
    BUTTON_TIME_LIMIT = 468,
    BUTTON_SCORE_LIMIT = 469,
    BUTTON_PLAYER_LIMIT = 470,
    BUTTON_CREATE = 471,
    BUTTON_ADVANCED = 472,
    SWITCH_AIM_ASSIST = 473,
    SWITCH_FRIENDLY_FIRE = 474,
    BUTTON_GAME_TYPE = 475,

    OBJECT_ARROW_MENU = 12,

    KEY_RETURN = 13,
    KEY_ESCAPE = 27,
    KEY_SPACE = 32,
    KEY_LEFT = 37,
    KEY_UP = 38,
    KEY_RIGHT = 39,
    KEY_DOWN = 40,

    GAME_TYPE_DEATHMATCH = 1,
    GAME_TYPE_TEAM = 2,

    STATE_START = 1,
    STATE_WAIT_FOR_DEVICE = 2,
    STATE_START_SERVER = 3,
    STATE_LOAD = 4
};
namespace {
const int BTN_TIME_LIMIT_VAL[] = { 5, 10, 15, 20 };
}
namespace {
const int BTN_SCORE_LIMIT_VAL[] = { 10, 15, 30, 50, 0 };
}
namespace {
const int BTN_PLAYERL_VAL[] = { 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 };
}
namespace {
const int BTN_LVL_VAL[] = { 1, 3, 2, 0 };
}
namespace {
const int BTN_GAMET_VAL[] = { GAME_TYPE_DEATHMATCH, GAME_TYPE_TEAM };
}
#define COUNT_OF(table) (sizeof(table) / sizeof((table)[0]))

static const char *GetString(int id)
{
    CStrings *strings = Application::GetInstance()->m_unk_44;
    return strings->m_unk_0 + strings->m_unk_4[id];
}
static inline bool IsArrowMenu(const FlashEventableObject *object)
{
    return object->m_unk_C == OBJECT_ARROW_MENU;
}
static FlashEventManager *GetFlashEventManager()
{
    return FlashManager::GetInstance()->GetEvManager();
}

namespace Menus {
void CreateGameMenu::Update()
{
    MenuState::Update();
    UpdateInternalState();
}
}

namespace Menus {
void CreateGameMenu::UpdateInternalState()
{
    switch (m_unk_D8) {
    case STATE_START:
        if (MpManager::GetInstance()->IsBluetooth()) {
            MpManager::GetInstance()->MP_BeginCommunication();
            MpManager::GetInstance()->GetComms()->StartDiscoveryBT(true);
            m_unk_D8 = STATE_WAIT_FOR_DEVICE;
        } else if (MpManager::GetInstance()->IsWiFi()) {
            m_unk_D8 = STATE_START_SERVER;
        }
        break;
    case STATE_WAIT_FOR_DEVICE:
        if (MpManager::GetInstance()->GetComms()
            && (MpManager::GetInstance()->GetComms()->IsDiscoveryCanceled()
                || MpManager::GetInstance()->GetComms()->IsBTDeviceMismatch())) {
            MpManager::GetInstance()->GetComms()->CleanBT();
            MpManager::GetInstance()->MP_EndCommunication();
            FlashManager::GetInstance()->PopMenu(false);
        }
        if (MpManager::GetInstance()->GetComms()
            && MpManager::GetInstance()->GetComms()->IsBTDeviceConnected()
            && !MpManager::GetInstance()->GetComms()->IsBTDeviceMismatch())
            m_unk_D8 = STATE_START_SERVER;
        break;
    case STATE_START_SERVER:
        if (MpManager::GetInstance()->IsBluetooth())
            MpManager::GetInstance()->MP_StartServerBT();
        else if (MpManager::GetInstance()->IsWiFi())
            MpManager::GetInstance()->MP_StartServer(true);
        m_unk_D8 = STATE_LOAD;
        break;
    case STATE_LOAD: {
        MpManager::GetInstance()->GetComms()->m_unk_4 = 3;
        MpManager::GetInstance();
        GS_Loading *loading = new GS_Loading();
        loading->m_unk_18 = GetLevelInfoMP(MpManager::GetInstance()->m_unk_8)->m_mapPath;
        Application::GetInstance()->m_gxStateStack.ClearStateStack();
        Application::GetInstance()->m_gxStateStack.PushState(loading);
        break;
    }
    }
}
}

namespace Menus {
void CreateGameMenu::HandleEvent(const SEventInfo &event)
{
    if (m_eventInfo.m_unk_4 == 0 && event.m_unk_C == EVENT_CLICK)
        m_eventInfo = event;
    m_eventInfo.m_unk_4 = 0;

    if (event.m_unk_C == EVENT_SLIDE) {
        if (event.m_unk_20 == SLIDER_LEVEL) {
            FlashArrowMenu *menu = static_cast<FlashArrowMenu *>(GetFlashEventManager()->GetObject(SLIDER_LEVEL));
            if (!event.m_unk_24)
                menu->Slide(event.m_unk_18, event.m_unk_1C);
        }
        return;
    }
    if (event.m_unk_C != EVENT_CLICK)
        return;

    switch (event.m_unk_20) {
    case BUTTON_GAME_TYPE: {
        FlashMultiTextButton *button = static_cast<FlashMultiTextButton *>(GetFlashEventManager()->GetObject(BUTTON_GAME_TYPE));
        if (!static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_DC])->IsSlideingNow()) {
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        button->GoForward();
        int index = button->GetContentIndex();
        if (index >= 0 && index < COUNT_OF(BTN_GAMET_VAL)) {
            MpManager::GetInstance()->m_unk_C = BTN_GAMET_VAL[index];
            CGameSettings::GetInstance()->m_unk_58C = BTN_GAMET_VAL[index];
            if (BTN_GAMET_VAL[index] == GAME_TYPE_DEATHMATCH) {
                FlashManager::GetInstance()->SetVisible("freefa", true, false);
                FlashManager::GetInstance()->SetVisible("teamdm", false, false);
            } else if (BTN_GAMET_VAL[index] == GAME_TYPE_TEAM) {
                FlashManager::GetInstance()->SetVisible("freefa", false, false);
                FlashManager::GetInstance()->SetVisible("teamdm", true, false);
            }
        }
        FLASH_DBG(8, "MP_GAMETYPE %d", BTN_GAMET_VAL[index]);
        } else {
            button->SetState(0);
        }
        break;
    }
    case SLIDER_LEVEL: {
        if (!m_unk_D0) {
            m_unk_C1 = false;
            SetEnabledOtherObjects(m_unk_A4, true);
        }
        m_unk_D0 = 0;
        VoxSoundManager::GetInstance()->Play("sfx_tap_continue", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        FlashArrowMenu *menu = static_cast<FlashArrowMenu *>(GetFlashEventManager()->GetObject(event.m_unk_20));
        menu->EndSlide(false);
        int index = menu->GetCurrentMenuIndex();
        if (index >= 0 && index < COUNT_OF(BTN_LVL_VAL)) {
            MpManager::GetInstance()->m_unk_8 = BTN_LVL_VAL[index];
            SetLevelNameField(BTN_LVL_VAL[index]);
            CGameSettings::GetInstance()->m_unk_584 = BTN_LVL_VAL[index];
            FLASH_DBG(8, "ST_ARM_SLIDE %d", BTN_LVL_VAL[index]);
        } else {
            FLASH_DBG(8, "ST_ARM_SLIDE SET VAL FAILED");
        }
        break;
    }
    case BUTTON_LEVEL_FORWARD: {
        if (!m_unk_D0) {
            m_unk_C1 = false;
            SetEnabledOtherObjects(m_unk_A4, true);
        }
        m_unk_D0 = 0;
        VoxSoundManager::GetInstance()->Play("sfx_tap_continue", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        FlashArrowMenu *menu = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_DC]);
        if (!menu->IsSlideingNow()) {
        menu->GoForward(-1);
        int index = menu->GetCurrentMenuIndex();
        if (index >= 0 && index < COUNT_OF(BTN_LVL_VAL)) {
            MpManager::GetInstance()->m_unk_8 = BTN_LVL_VAL[index];
            CGameSettings::GetInstance()->m_unk_584 = BTN_LVL_VAL[index];
            SetLevelNameField(BTN_LVL_VAL[index]);
        }
        FLASH_DBG(8, "ST_ARM_FORWARD %d", BTN_LVL_VAL[index]);
        } else {
            menu->RefreshMenuButtons();
            FLASH_DBG(8, "ST_ARM_FORWARD WONT ACTIVATE PRESSED VIA SLIDE ");
        }
        break;
    }
    case BUTTON_LEVEL_BACKWARD: {
        if (!m_unk_D0) {
            m_unk_C1 = false;
            SetEnabledOtherObjects(m_unk_A4, true);
        }
        m_unk_D0 = 0;
        VoxSoundManager::GetInstance()->Play("sfx_tap_continue", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        FlashArrowMenu *menu = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_DC]);
        if (!menu->IsSlideingNow()) {
        menu->GoBackward(-1);
        int index = menu->GetCurrentMenuIndex();
        if (index >= 0 && index < COUNT_OF(BTN_LVL_VAL)) {
            MpManager::GetInstance()->m_unk_8 = BTN_LVL_VAL[index];
            CGameSettings::GetInstance()->m_unk_584 = BTN_LVL_VAL[index];
            SetLevelNameField(BTN_LVL_VAL[index]);
        }
        FLASH_DBG(8, "ST_ARM_BACKWARD %d", BTN_LVL_VAL[index]);
        } else {
            menu->RefreshMenuButtons();
            FLASH_DBG(8, "ST_ARM_BACKWARD WONT ACTIVATE PRESSED VIA SLIDE ");
        }
        break;
    }
    case BUTTON_CREATE: {
        FlashEventableObject *button = GetFlashEventManager()->GetObject(BUTTON_CREATE);
        if (!static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_DC])->IsSlideingNow()) {
            VoxSoundManager::GetInstance()->Play("sfx_menu_confirm_level", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
            FLASH_DBG(8, "MP_CREATE_CONF");
            if (MpManager::GetInstance()->m_unk_8 > -1)
                m_unk_D8 = STATE_START;
            else
                button->SetState(0);
        } else {
            button->SetState(0);
        }
        break;
    }
    case BUTTON_ADVANCED:
        if (!static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_DC])->IsSlideingNow()) {
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        FlashManager::GetInstance()->PushMenu("MpCreateGameAdvanced", false);
        m_unk_E0 = true;
        FLASH_DBG(8, "MP_ADVANCED");
        } else {
            GetFlashEventManager()->GetObject(event.m_unk_20)->SetState(0);
        }
        break;
    case BUTTON_BACK:
        if (!static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_DC])->IsSlideingNow()) {
        VoxSoundManager::GetInstance()->Play("sfx_menu_back", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        FLASH_DBG(8, "BACK");
        MpManager::GetInstance()->MP_EndCommunication();
        FlashManager::GetInstance()->PopMenu(false);
        m_unk_E0 = false;
        } else {
            GetFlashEventManager()->GetObject(event.m_unk_20)->SetState(0);
        }
        break;
    }
}
}

namespace Menus {
void CreateGameMenu::GotFocus()
{
    MenuState::GotFocus();

    char text[1024];
    GXCharToChar(text, GetString(160), false);
    FlashManager::GetInstance()->SetText("txt_local", text, false, Application::GetInstance()->m_unk_88 == 9);
    FlashManager::GetInstance()->SetVisible("title_localcreate", true, false);
    FlashManager::GetInstance()->SetVisible("mc_logo", false, false);
    GetFlashEventManager()->SetHandler(this);

    for (int i = 0; i < m_unk_5C.size(); ++i) {
        FlashEventableObject *object = m_unk_5C[i];
        if (IsArrowMenu(object)) {
            FlashArrowMenu *menu = static_cast<FlashArrowMenu *>(object);
            menu->AddMenuBtnsForEvents();
            m_unk_DC = i;
            menu->RefreshMenuButtons();
        }
    }

    if (MpManager::GetInstance()->IsBluetooth()) {
        m_flashMultiTextButton->SetVisible(false);
        char gameType[64];
        GXCharToChar(gameType, GetString(606), false);
        m_unk_EC->SetText(gameType, false);
        m_unk_E8->SetVisible(true);
        m_unk_EC->SetVisible(true);
    } else {
        m_flashMultiTextButton->SetVisible(true);
        m_unk_E8->SetVisible(false);
        m_unk_EC->SetVisible(false);
    }

    if (MpManager::GetInstance()->IsBluetooth())
        CGameSettings::GetInstance()->m_unk_68 = 5;
    else
        CGameSettings::GetInstance()->m_unk_68 = 3;

    SetDefaults();
    GXCharToChar(text, GetString(814), false);
    FlashManager::GetInstance()->SetText("txt_select_map", text, false);
    CGameSettings::GetInstance()->m_unk_4 = false;
    m_unk_CC = 1;
    m_unk_C4 = 3;
    m_unk_C8 = 0;
    m_unk_D0 = 0;
    m_unk_D4->SetVisible(false);
}
}

namespace Menus {
void CreateGameMenu::SetDefaults()
{
    int level = CGameSettings::GetInstance()->m_unk_584;
    int gameType = CGameSettings::GetInstance()->m_unk_58C;
    if (MpManager::GetInstance()->IsBluetooth())
        gameType = GAME_TYPE_DEATHMATCH;

    FlashEventManager *events = GetFlashEventManager();

    bool levelFound = false;
    int index;
    for (index = 0; index < COUNT_OF(BTN_LVL_VAL); ++index) {
        if (BTN_LVL_VAL[index] == level) {
            levelFound = true;
            FlashEventableObject *object = events->GetObject(SLIDER_LEVEL);
            if (object) {
                FlashArrowMenu *menu = static_cast<FlashArrowMenu *>(object);
                menu->SetWantedContent(index);
                menu->RefreshMenuButtons();
                SetLevelNameField(level);
                MpManager::GetInstance()->m_unk_8 = level;
            } else {
                SetLevelNameField(1);
                MpManager::GetInstance()->m_unk_8 = 1;
            }
            break;
        }
    }
    if (!levelFound) {
        SetLevelNameField(1);
        MpManager::GetInstance()->m_unk_8 = 1;
    }

    int typeIndex = -1;
    for (int i = 0; i < COUNT_OF(BTN_GAMET_VAL); ++i) {
        if (BTN_GAMET_VAL[i] == gameType) {
            typeIndex = i;
            break;
        }
    }
    FlashMultiTextButton *button = NULL;
    if (typeIndex >= 0)
        button = static_cast<FlashMultiTextButton *>(events->GetObject(BUTTON_GAME_TYPE));
    if (button) {
        button->SetDesiredIndex(typeIndex);
        MpManager::GetInstance()->m_unk_C = gameType;
    } else {
        MpManager::GetInstance()->m_unk_C = GAME_TYPE_DEATHMATCH;
    }

    if (MpManager::GetInstance()->m_unk_C == GAME_TYPE_DEATHMATCH) {
        FlashManager::GetInstance()->SetVisible("freefa", true, false);
        FlashManager::GetInstance()->SetVisible("teamdm", false, false);
    } else {
        MpManager::GetInstance()->m_unk_C = GAME_TYPE_TEAM;
        FlashManager::GetInstance()->SetVisible("freefa", false, false);
        FlashManager::GetInstance()->SetVisible("teamdm", true, false);
    }

    if (!m_unk_E0) {
        CGameSettings *settings = CGameSettings::GetInstance();
        int timeLimit = settings->m_unk_588;
        int scoreLimit = settings->m_unk_590;
        int playerLimit = settings->m_unk_594;
        int friendlyFire = settings->m_unk_598;
        int aimAssist = settings->m_unk_59C;
        MpManager::GetInstance()->m_unk_10 = timeLimit;
        MpManager::GetInstance()->m_unk_14 = scoreLimit;
        MpManager::GetInstance()->m_unk_1C = aimAssist;
        MpManager::GetInstance()->m_unk_24 = friendlyFire;
        MpManager::GetInstance()->m_unk_20 = 0;
        if (MpManager::GetInstance()->IsWiFi())
            MpManager::GetInstance()->m_unk_18 = playerLimit;
        else if (MpManager::GetInstance()->IsBluetooth())
            MpManager::GetInstance()->m_unk_18 = 2;
    }
}
}

namespace Menus {
void MpCreateAdvancedMenu::GotFocus()
{
    MenuState::GotFocus();

    char text[1024];
    GXCharToChar(text, GetString(608), false);
    FlashManager::GetInstance()->SetText("txt_custom_game", text, false);
    GetFlashEventManager()->SetHandler(this);
    SetAdvancedScreenDefautls();

    if (MpManager::GetInstance()->m_unk_C == GAME_TYPE_DEATHMATCH)
        static_cast<FlashSwitchButtonCopSt *>(GetFlashEventManager()->GetObject(SWITCH_FRIENDLY_FIRE))->SetVisible(false, true);
    else
        static_cast<FlashSwitchButtonCopSt *>(GetFlashEventManager()->GetObject(SWITCH_FRIENDLY_FIRE))->SetVisible(true, true);

    if (MpManager::GetInstance()->IsBluetooth()) {
        if (GetFlashEventManager()->GetObject(BUTTON_PLAYER_LIMIT))
            GetFlashEventManager()->GetObject(BUTTON_PLAYER_LIMIT)->SetState(4);
    } else {
        if (GetFlashEventManager()->GetObject(BUTTON_PLAYER_LIMIT))
            GetFlashEventManager()->GetObject(BUTTON_PLAYER_LIMIT)->SetState(0);
    }

    FlashSwitchButtonCopSt *friendlyFire = static_cast<FlashSwitchButtonCopSt *>(GetFlashEventManager()->GetObject(SWITCH_FRIENDLY_FIRE));
    if (friendlyFire->IsOn()) {
        FLASH_DBG(8, "MP_SW_FRIENDLY_FIRE_ON");
        MpManager::GetInstance()->m_unk_24 = 1;
        CGameSettings::GetInstance()->m_unk_598 = 1;
        friendlyFire->SetSwitcherText(true);
    } else {
        FLASH_DBG(8, "MP_SW_FRIENDLY_FIRE_OFF");
        MpManager::GetInstance()->m_unk_24 = 0;
        CGameSettings::GetInstance()->m_unk_598 = 0;
        friendlyFire->SetSwitcherText(false);
    }

    FlashSwitchButtonCopSt *aimAssist = static_cast<FlashSwitchButtonCopSt *>(GetFlashEventManager()->GetObject(SWITCH_AIM_ASSIST));
    if (aimAssist->IsOn()) {
        FLASH_DBG(8, "MP_SW_AUTO_AIM_ON");
        MpManager::GetInstance()->m_unk_1C = 1;
        CGameSettings::GetInstance()->m_unk_59C = 1;
        aimAssist->SetSwitcherText(true);
    } else {
        FLASH_DBG(8, "MP_SW_AUTO_AIM_OFF");
        MpManager::GetInstance()->m_unk_1C = 0;
        CGameSettings::GetInstance()->m_unk_59C = 0;
        aimAssist->SetSwitcherText(false);
    }

    CGameSettings::GetInstance()->m_unk_4 = false;
    m_unk_CC = 1;
    m_unk_C4 = MpManager::GetInstance()->m_unk_C == GAME_TYPE_DEATHMATCH ? 4 : 3;
    m_unk_C8 = 0;
}
}

namespace Menus {
void MpCreateAdvancedMenu::HandleEvent(const SEventInfo &event)
{
    if (m_eventInfo.m_unk_4 == 0 && event.m_unk_C == EVENT_CLICK)
        m_eventInfo = event;
    m_eventInfo.m_unk_4 = 0;

    if (event.m_unk_C != EVENT_CLICK)
        return;

    switch (event.m_unk_20) {
    case BUTTON_TIME_LIMIT: {
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        FlashMultiTextButton *button = static_cast<FlashMultiTextButton *>(GetFlashEventManager()->GetObject(event.m_unk_20));
        button->GoForward();
        int index = button->GetContentIndex();
        if (index >= 0 && index < COUNT_OF(BTN_TIME_LIMIT_VAL)) {
            MpManager::GetInstance()->m_unk_10 = BTN_TIME_LIMIT_VAL[index];
            CGameSettings::GetInstance()->m_unk_588 = BTN_TIME_LIMIT_VAL[index];
        }
        FLASH_DBG(8, "MP_TIME_LIMIT %d", BTN_TIME_LIMIT_VAL[index]);
        break;
    }
    case BUTTON_SCORE_LIMIT: {
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        FlashMultiTextButton *button = static_cast<FlashMultiTextButton *>(GetFlashEventManager()->GetObject(event.m_unk_20));
        button->GoForward();
        int index = button->GetContentIndex();
        if (index >= 0 && index < COUNT_OF(BTN_SCORE_LIMIT_VAL)) {
            MpManager::GetInstance()->m_unk_14 = BTN_SCORE_LIMIT_VAL[index];
            CGameSettings::GetInstance()->m_unk_590 = BTN_SCORE_LIMIT_VAL[index];
        }
        FLASH_DBG(8, "MP_SCORE_LIMIT %d", BTN_SCORE_LIMIT_VAL[index]);
        break;
    }
    case BUTTON_PLAYER_LIMIT: {
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        FlashMultiTextButton *button = static_cast<FlashMultiTextButton *>(GetFlashEventManager()->GetObject(event.m_unk_20));
        button->GoForward();
        int index = button->GetContentIndex();
        if (index >= 0 && index < COUNT_OF(BTN_PLAYERL_VAL)) {
            MpManager::GetInstance()->m_unk_18 = BTN_PLAYERL_VAL[index];
            CGameSettings::GetInstance()->m_unk_594 = BTN_PLAYERL_VAL[index];
        }
        FLASH_DBG(8, "MP_PLAYER_LIMIT %d", BTN_PLAYERL_VAL[index]);
        break;
    }
    case SWITCH_FRIENDLY_FIRE: {
        FlashSwitchButtonCopSt *button = static_cast<FlashSwitchButtonCopSt *>(GetFlashEventManager()->GetObject(SWITCH_FRIENDLY_FIRE));
        if (!button->IsOn()) {
            FLASH_DBG(8, "MP_SW_FRIENDLY_FIRE_ON");
            MpManager::GetInstance()->m_unk_24 = 1;
            CGameSettings::GetInstance()->m_unk_598 = 1;
            button->SetSwitcherText(true);
        } else {
            FLASH_DBG(8, "MP_SW_FRIENDLY_FIRE_OFF");
            MpManager::GetInstance()->m_unk_24 = 0;
            CGameSettings::GetInstance()->m_unk_598 = 0;
            button->SetSwitcherText(false);
        }
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        break;
    }
    case SWITCH_AIM_ASSIST: {
        FlashSwitchButtonCopSt *button = static_cast<FlashSwitchButtonCopSt *>(GetFlashEventManager()->GetObject(SWITCH_AIM_ASSIST));
        if (!button->IsOn()) {
            FLASH_DBG(8, "MP_SW_AUTO_AIM_ON");
            MpManager::GetInstance()->m_unk_1C = 1;
            CGameSettings::GetInstance()->m_unk_59C = 1;
            button->SetSwitcherText(true);
        } else {
            FLASH_DBG(8, "MP_SW_AUTO_AIM_OFF");
            MpManager::GetInstance()->m_unk_1C = 0;
            CGameSettings::GetInstance()->m_unk_59C = 0;
            button->SetSwitcherText(false);
        }
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        break;
    }
    case BUTTON_BACK:
        VoxSoundManager::GetInstance()->Play("sfx_menu_back", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        FLASH_DBG(8, "BACK");
        FlashManager::GetInstance()->PopMenu(false);
        break;
    }
}
}

namespace Menus {
void MpCreateAdvancedMenu::SetAdvancedScreenDefautls()
{
    CGameSettings *settings = CGameSettings::GetInstance();
    int timeLimit = settings->m_unk_588;
    bool timeFound = false;
    int scoreLimit = settings->m_unk_590;
    bool scoreFound = false;
    int playerLimit = settings->m_unk_594;
    bool playersFound = false;
    int friendlyFire = settings->m_unk_598;
    int aimAssist = settings->m_unk_59C;

    for (int i = 0; i < m_unk_5C.size(); ++i) {
        FlashEventableObject *object = m_unk_5C[i];
        switch (object->m_unk_8) {
        case BUTTON_TIME_LIMIT: {
            FlashMultiTextButton *button = static_cast<FlashMultiTextButton *>(object);
            for (int j = 0; j < COUNT_OF(BTN_TIME_LIMIT_VAL); ++j) {
                if (BTN_TIME_LIMIT_VAL[j] == timeLimit) {
                    button->SetDesiredIndex(j);
                    MpManager::GetInstance()->m_unk_10 = timeLimit;
                    timeFound = true;
                    break;
                }
            }
            if (!timeFound) {
                int index = button->GetContentIndex();
                MpManager::GetInstance()->m_unk_10 = BTN_TIME_LIMIT_VAL[index];
            }
            break;
        }
        case BUTTON_SCORE_LIMIT: {
            FlashMultiTextButton *button = static_cast<FlashMultiTextButton *>(object);
            for (int j = 0; j < COUNT_OF(BTN_SCORE_LIMIT_VAL); ++j) {
                if (BTN_SCORE_LIMIT_VAL[j] == scoreLimit) {
                    button->SetDesiredIndex(j);
                    MpManager::GetInstance()->m_unk_14 = scoreLimit;
                    scoreFound = true;
                    break;
                }
            }
            if (!scoreFound) {
                int index = button->GetContentIndex();
                MpManager::GetInstance()->m_unk_14 = BTN_SCORE_LIMIT_VAL[index];
            }
            break;
        }
        case BUTTON_PLAYER_LIMIT: {
            FlashMultiTextButton *button = static_cast<FlashMultiTextButton *>(object);
            for (int j = 0; j < COUNT_OF(BTN_PLAYERL_VAL); ++j) {
                if (BTN_PLAYERL_VAL[j] == playerLimit) {
                    button->SetDesiredIndex(j);
                    MpManager::GetInstance()->m_unk_18 = playerLimit;
                    playersFound = true;
                    break;
                }
            }
            if (!playersFound) {
                int index = button->GetContentIndex();
                MpManager::GetInstance()->m_unk_18 = BTN_PLAYERL_VAL[index];
            }
            break;
        }
        case SWITCH_FRIENDLY_FIRE:
            MpManager::GetInstance();
            if (MpManager::GetInstance()->m_unk_C != GAME_TYPE_DEATHMATCH) {
                static_cast<FlashSwitchButtonCopSt *>(m_unk_5C[i])->On(friendlyFire > 0);
                MpManager::GetInstance()->m_unk_24 = friendlyFire;
            }
            break;
        case SWITCH_AIM_ASSIST:
            static_cast<FlashSwitchButtonCopSt *>(m_unk_5C[i])->On(aimAssist > 0);
            MpManager::GetInstance()->m_unk_1C = aimAssist;
            break;
        }
    }

    if (MpManager::GetInstance()->IsBluetooth())
        MpManager::GetInstance()->m_unk_18 = 2;
    MpManager::GetInstance()->m_unk_20 = 0;
}
}

namespace Menus {
void MpCreateAdvancedMenu::FocusUpperControl()
{
    int target = m_unk_A4 - 1;
    if (m_unk_CC == 1) {
        if (target < 0)
            target = 2;
    } else if (target <= 2 || (MpManager::GetInstance()->m_unk_C == GAME_TYPE_DEATHMATCH && target == 3)) {
        target = 5;
    }
    FocusButton(target);
}
}

namespace Menus {
void MpCreateAdvancedMenu::FocusLowerControl()
{
    int target = m_unk_A4 + 1;
    if (m_unk_CC == 1) {
        if (target > 2)
            target = 0;
    } else if (target > 5) {
        target = MpManager::GetInstance()->m_unk_C == GAME_TYPE_DEATHMATCH ? 4 : 3;
    }
    FocusButton(target);
}
}

namespace Menus {
CreateGameMenu::CreateGameMenu()
    : MenuState("CreateGameMenu"),
      m_unk_D8(0),
      m_unk_E0(false)
{
    m_unk_90.push_back(9);

    m_unk_5C.push_back(new FlashButton(
        "btn_create_local2", BUTTON_CREATE, "txt_create_local2", 805, false, false));

    std::vector<int> texts;
    texts.clear();
    texts.push_back(606);
    texts.push_back(605);
    m_flashMultiTextButton = new FlashMultiTextButton(
        "btn_gametype", BUTTON_GAME_TYPE, "txt_mode_create", texts, 0, false);
    m_unk_5C.push_back(m_flashMultiTextButton);

    m_unk_5C.push_back(new FlashButton(
        "btn_advanced_local", BUTTON_ADVANCED, "txt_advanced_local", 769, false, false));

    std::vector<std::string> levels;
    levels.push_back("btn_level03mp");
    levels.push_back("btn_level01mp");
    levels.push_back("btn_level02mp");
    levels.push_back("btn_level04mp");
    FlashEventableObject *object = new FlashArrowMenu(
        "btn_arrow_right", BUTTON_LEVEL_FORWARD, "btn_arrow_left", BUTTON_LEVEL_BACKWARD,
        levels, 20, 0, true, SLIDER_LEVEL, false);
    m_unk_5C.push_back(object);

    m_unk_5C.push_back(new FlashButton("btn_back", BUTTON_BACK, "txt_back", 84, false, false));

    m_unk_D4 = new FlashCharacter("map_hightlight", false);
    m_unk_E8 = new FlashCharacter("btn_gametype2", false);
    m_unk_EC = new FlashCharacter("txt_mode_create2", false);
}
}

namespace Menus {
MpCreateAdvancedMenu::MpCreateAdvancedMenu()
    : MenuState("MpCreateGameAdvanced")
{
    m_unk_90.push_back(13);

    std::vector<int> texts;
    texts.clear();
    texts.push_back(304);
    texts.push_back(309);
    texts.push_back(314);
    texts.push_back(319);
    FlashMultiTextButton *button = new FlashMultiTextButton(
        "btn_timelimit", BUTTON_TIME_LIMIT, "txt_tl", texts, 1, false);
    m_unk_5C.push_back(button);

    texts.clear();
    texts.push_back(293);
    texts.push_back(294);
    texts.push_back(297);
    texts.push_back(301);
    texts.push_back(291);
    button = new FlashMultiTextButton(
        "btn_scorelimit", BUTTON_SCORE_LIMIT, "txt_sl", texts, 3, false);
    m_unk_5C.push_back(button);

    texts.clear();
    texts.push_back(288);
    texts.push_back(289);
    texts.push_back(290);
    texts.push_back(1167);
    texts.push_back(1168);
    texts.push_back(1169);
    texts.push_back(1170);
    texts.push_back(1171);
    texts.push_back(1172);
    texts.push_back(1173);
    texts.push_back(1174);
    button = new FlashMultiTextButton(
        "btn_players", BUTTON_PLAYER_LIMIT, "txt_pl", texts, 10, false);
    m_unk_5C.push_back(button);

    FlashEventableObject *object = new FlashSwitchButtonCopSt(
        false, SWITCH_FRIENDLY_FIRE, "MM_friendlyfire_switchon", "MM_friendlyfire_switchoff",
        "MM_friendlyfire_switch_bg", "txt_MM_friendlyfire", 741, 741, true);
    m_unk_5C.push_back(object);
    object = new FlashSwitchButtonCopSt(
        true, SWITCH_AIM_ASSIST, "MM_aimassist_switchon", "MM_aimassist_switchoff",
        "MM_aimassist_switch_bg", "txt_MM_aimassist", 742, 742, true);
    m_unk_5C.push_back(object);
    m_unk_5C.push_back(new FlashButton("btn_back", BUTTON_BACK, "txt_back", 84, false, false));
}
}

namespace Menus {
void CreateGameMenu::HandleKeyboardEvent(EvKeyboard *event)
{
    if (!event->m_pressed)
        return;

    switch (event->m_keycode) {
    case KEY_UP:
        if (m_unk_C1)
            break;
        VoxSoundManager::GetInstance()->Play("sfx_tap_continue", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        FocusUpperControl();
        break;
    case KEY_DOWN:
        if (m_unk_C1)
            break;
        VoxSoundManager::GetInstance()->Play("sfx_tap_continue", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        FocusLowerControl();
        break;
    case KEY_RIGHT:
        if (m_unk_C1) {
            m_unk_D0 = 1;
            FlashEventableObject *button = GetFlashEventManager()->GetObject(BUTTON_LEVEL_FORWARD);
            DoClickOnButton(button);
        } else {
            VoxSoundManager::GetInstance()->Play("sfx_tap_continue", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
            FocusRightControl();
        }
        break;
    case KEY_LEFT:
        if (m_unk_C1) {
            m_unk_D0 = 1;
            FlashEventableObject *button = GetFlashEventManager()->GetObject(BUTTON_LEVEL_BACKWARD);
            DoClickOnButton(button);
        } else {
            VoxSoundManager::GetInstance()->Play("sfx_tap_continue", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
            FocusLeftControl();
        }
        break;
    case KEY_RETURN:
    case KEY_SPACE:
        if (m_unk_A4 < 0 || m_unk_A4 > (int)m_unk_5C.size() - 1 || m_unk_5C.size() == 0)
            break;
        if (IsArrowMenu(m_unk_5C[m_unk_A4])) {
            VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
            if (!m_unk_C1) {
                m_unk_C1 = true;
                m_unk_D4->GotoFrame("start", true);
                SetEnabledOtherObjects(m_unk_A4, false);
            } else {
                m_unk_C1 = false;
                SetEnabledOtherObjects(m_unk_A4, true);
            }
        } else {
            DoClickOnButton(m_unk_5C[m_unk_A4]);
        }
        break;
    case KEY_ESCAPE:
        if (m_unk_C1) {
            VoxSoundManager::GetInstance()->Play("sfx_tap_continue", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
            SetEnabledOtherObjects(m_unk_A4, true);
            m_unk_C1 = false;
            m_unk_D0 = 0;
        } else if (m_flashEventableObject) {
            DoClickOnButton(m_flashEventableObject);
        }
        break;
    }
}
}

namespace Menus {
void CreateGameMenu::SetLevelNameField(int level)
{
    char text[1024];
    GXCharToChar(text, GetString(GetIGMLevelInfoMP(level)->m_nameId), false);
    FlashManager::GetInstance()->SetText("txt_mapname", text, false);
}
}

namespace Menus {
void CreateGameMenu::FocusUpperControl()
{
    int current = m_unk_A4;
    if (current == 3)
        m_unk_D4->SetVisible(false);

    int target = current - 1;
    if (m_unk_CC == 1) {
        if (target < 0)
            target = 2;
    } else if (target <= 2) {
        target = 4;
    }

    FocusButton(target);

    if (target == 3)
        m_unk_D4->SetVisible(true);
}
}

namespace Menus {
void CreateGameMenu::FocusLowerControl()
{
    int current = m_unk_A4;
    if (current == 3)
        m_unk_D4->SetVisible(false);

    int target = current + 1;
    if (m_unk_CC == 1) {
        if (target > 2)
            target = 0;
    } else if (target > 4) {
        target = 3;
    }

    FocusButton(target);

    if (target == 3)
        m_unk_D4->SetVisible(true);
}
}

namespace Menus {
void CreateGameMenu::FocusRightControl()
{
    int current = m_unk_A4;
    if (current == 3)
        m_unk_D4->SetVisible(false);

    int target;
    if (m_unk_CC == 1) {
        m_unk_C8 = current;
        target = m_unk_C4;
        m_unk_CC = 0;
    } else {
        m_unk_C4 = current;
        target = m_unk_C8;
        m_unk_CC = 1;
    }

    FocusButton(target);

    if (target == 3)
        m_unk_D4->SetVisible(true);
}
}

namespace Menus {
void CreateGameMenu::HandleMouseMoveEvent(const SEventInfo &event)
{
    if (event.m_unk_20 == 0x102 || event.m_unk_20 == 0x103)
        return;

    if (m_unk_A4 == 3)
        m_unk_D4->SetVisible(false);

    MenuState::HandleMouseMoveEvent(event);

    if (m_unk_A4 == 3)
        m_unk_D4->SetVisible(true);
}
}

namespace Menus {
CreateGameMenu::~CreateGameMenu()
{
}
}

namespace Menus {
MpCreateAdvancedMenu::~MpCreateAdvancedMenu()
{
}
}

namespace Menus {
void CreateGameMenu::LostFocus()
{
    m_unk_D8 = 0;
    MenuState::LostFocus();
    GetFlashEventManager()->RemoveAllObjects();
    GetFlashEventManager()->SetHandler(0);
    m_unk_E0 = false;
}
}

namespace Menus {
void MpCreateAdvancedMenu::LostFocus()
{
    MenuState::LostFocus();
    GetFlashEventManager()->RemoveAllObjects();
    GetFlashEventManager()->SetHandler(0);
}
}

namespace Menus {
void MpCreateAdvancedMenu::Update()
{
    MenuState::Update();
}
}

namespace Menus {
void MpCreateAdvancedMenu::HandleMouseMoveEvent(const SEventInfo &event)
{
    MenuState::HandleMouseMoveEvent(event);
    if (m_unk_A4 <= 2) {
        if (m_unk_CC == 0)
            m_unk_C4 = m_unk_A8;
        m_unk_CC = 1;
    } else {
        if (m_unk_CC == 1)
            m_unk_C8 = m_unk_A8;
        m_unk_CC = 0;
    }
}
}

namespace Menus {
void CreateGameMenu::FocusLeftControl()
{
    FocusRightControl();
}
}

namespace Menus {
void MpCreateAdvancedMenu::FocusRightControl()
{
    int current = m_unk_A4;
    int target;
    if (m_unk_CC == 1) {
        m_unk_C8 = current;
        target = m_unk_C4;
        m_unk_CC = 0;
    } else {
        m_unk_C4 = current;
        target = m_unk_C8;
        m_unk_CC = 1;
    }
    FocusButton(target);
}
}

namespace Menus {
bool CreateGameMenu::Notify(const MenuWidget *, int)
{
    return true;
}
}

namespace Menus {
void CreateGameMenu::SetEnabledOtherObjects(int focused, bool enabled)
{
    for (int index = 0; index < static_cast<int>(m_unk_5C.size()); ++index) {
        if (index != focused)
            m_unk_5C[index]->SetState(!enabled);
    }
}
}

namespace Menus {
void MpCreateAdvancedMenu::FocusLeftControl()
{
    FocusRightControl();
}
}

namespace Menus {
bool MpCreateAdvancedMenu::Notify(const MenuWidget *, int)
{
    return false;
}
}
