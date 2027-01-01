#include "glitch/ps/PSConstants.h"
// Menus/HudState.cpp
// The in-game HUD, the pause menu with its sub-pages and the confirmation box.
#include "Menus/HudState.h"

#include "Menus/ConfrimForActionMenuState.h"
#include "Menus/IgmCheatsMenu.h"
#include "Menus/IgmDebugMenu.h"
#include "Menus/IgmRestartMenu.h"
#include "Menus/InGameMenuState.h"
#include "Menus/OptionsMenu.h"
#include "game/Application.h"
#include "game/CActorsCollisionComponent.h"
#include "game/CArmorManager.h"
#include "game/CBulletTime.h"
#include "game/CBulletsManager.h"
#include "game/CComponentWeapon.h"
#include "game/CGLLive.h"
#include "game/CGameCamera.h"
#include "game/CGameObject.h"
#include "game/CGameProgress.h"
#include "game/CGameSettings.h"
#include "game/CLevel.h"
#include "game/CLobbySkin.h"
#include "game/CMinigameControls.h"
#include "game/COnline.h"
#include "game/CStrings.h"
#include "game/CWeaponComponent.h"
#include "game/CWeaponManager.h"
#include "game/CZonesManager.h"
#include "game/EvGeneric.h"
#include "game/EvKeyboard.h"
#include "game/EvSlowMotion.h"
#include "game/FireButton.h"
#include "game/FlashButton.h"
#include "game/FlashCharacter.h"
#include "game/FlashEventManager.h"
#include "game/FlashJoystick.h"
#include "game/FlashManager.h"
#include "game/FlashMultiTextButton.h"
#include "game/FlashSwitchButton.h"
#include "game/FlashSwitchButtonCopSt.h"
#include "game/GLXPlayerUserFriend.h"
#include "game/GS_IGP.h"
#include "game/GS_MainMenuLoading.h"
#include "game/GlobalEventManager.h"
#include "game/InteractableText.h"
#include "game/MinigameArea.h"
#include "game/MpManager.h"
#include "game/MpPlayer.h"
#include "game/MpProfile.h"
#include "game/PickupManager.h"
#include "game/PlayerComponent.h"
#include "game/QuickTapButton.h"
#include "game/QuickTapMinigame.h"
#include "game/RemotePlayerComponent.h"
#include "game/RotateJoystick.h"
#include "game/SEventInfo.h"
#include "game/SlomoButton.h"
#include "game/StanceButton.h"
#include "game/TrackingLog.h"
#include "game/VoxSoundManager.h"
#include "game/WeaponSwitcher.h"
#include "game/XPlayerLeaderBoard.h"
#include "game/XPlayerManager.h"
#include "glitch/core/position2d.h"
#include "glitch/core/rect.h"
#include "glitch/core/vector3d.h"
#include "glitch/scene/CSceneManager.h"
#include <cstdio>
#include <cstring>

struct LevelInfo
{
    const char *m_fileName;
    int m_unk_4;
    int m_unk_8;
    int m_objectiveId;
};

void FLASH_DBG(int, char *, ...);
void FormatNumber(char *, int, int, bool);
void GXCharToChar(char *, const char *, bool);
LevelInfo *GetLevelInfoSP(int);
int GetSkillReqFromShopID(int);
void setWindowLevelToNormal();
extern "C" void EnableGyroscope(bool);
extern "C" int XP_API_STRCMP(const void *, const void *);
extern int g_ScreenW;
extern int g_ScreenH;
extern glitch::scene::CSceneManager *g_sceneManager;
extern bool is9mmFullscreen;
extern bool needToggleFullscreen;
extern bool storeActive;
extern bool storeFullScreenValue;

enum
{
    EVENT_PRESS = 0,
    EVENT_MOVE = 1,
    EVENT_RELEASE = 2,

    BUTTON_JOYSTICK = 0,
    BUTTON_FIRE = 1,
    BUTTON_PAUSE = 2,
    BUTTON_WEAPON_SWITCHER = 3,
    BUTTON_ROTATE_JOYSTICK = 5,
    BUTTON_MINIGAME_AREA = 6,
    BUTTON_SKIP_CINEMATIC = 10,
    BUTTON_MELEE = 11,
    BUTTON_SLOW_MOTION = 12,
    BUTTON_STANCE = 13,
    BUTTON_TEXT_HINT = 14,
    BUTTON_SPRINT = 15,
    BUTTON_ZOOM_IN = 16,
    BUTTON_ZOOM_OUT = 17,

    BUTTON_BACK = 20,
    BUTTON_RESTART = 21,
    BUTTON_RESTART_LEVEL = 22,
    BUTTON_RESTART_CHECKPOINT = 23,
    BUTTON_OPTIONS = 24,
    BUTTON_SOUNDS = 25,
    BUTTON_DISPLAY = 26,
    BUTTON_CONTROLS = 39,
    BUTTON_DIFFICULTY = 51,
    BUTTON_DEBUG = 86,
    BUTTON_DEBUG_FPS = 87,
    BUTTON_DEBUG_NAVMESH = 88,
    BUTTON_DEBUG_COLLISION = 89,
    BUTTON_CHEATS = 90,
    BUTTON_CHEAT_GOD_MODE = 91,
    BUTTON_CHEAT_AMMO = 92,
    BUTTON_CHEAT_END_LEVEL = 93,
    BUTTON_CHEAT_UNLOCK_LEVELS = 94,
    BUTTON_CHEAT_WEAPONS = 95,
    BUTTON_CHEAT_NO_HUD = 96,
    BUTTON_CHEAT_NO_CHARACTER = 97,
    BUTTON_MAIN_MENU = 98,
    BUTTON_HELP = 100,
    BUTTON_SHOP = 103,
    BUTTON_RESUME = 250,
    BUTTON_YES = 251,
    BUTTON_NO = 252,
    BUTTON_OK = 253,
    BUTTON_LATER = 254,

    OBJECT_SWITCH = 11,

    KEY_RETURN = 13,
    KEY_ESCAPE = 27,
    KEY_SPACE = 32,
    KEY_LEFT = 37,
    KEY_UP = 38,
    KEY_RIGHT = 39,
    KEY_DOWN = 40,

    LANGUAGE_FRENCH = 1,
    LANGUAGE_4 = 4,
    LANGUAGE_JAPANESE = 5,
    LANGUAGE_KOREAN = 6,
    LANGUAGE_CHINESE = 7,
    LANGUAGE_8 = 8,
    LANGUAGE_9 = 9,

    CONFIRM_RESTART_LEVEL = 1,
    CONFIRM_RESTART_CHECKPOINT = 2,
    CONFIRM_MAIN_MENU = 3,
    CONFIRM_BUY_ITEM = 4,
    CONFIRM_BUY_COINS = 5,
    CONFIRM_BUYING_COINS = 6,
    CONFIRM_ITEM_BOUGHT = 7,
    CONFIRM_TRANSACTION_FAILED = 8,
    CONFIRM_TRANSACTION_FAILED_LAST = 12,
    CONFIRM_NOT_ENOUGH_COINS = 13,
    CONFIRM_SKILL_REQUIRED = 14,
    CONFIRM_REVIEW = 15,
    CONFIRM_LEVEL_UP = 16,
    CONFIRM_NO_APPSTORE = 17,
    CONFIRM_ADD_FRIEND = 18,
    CONFIRM_ALREADY_FRIEND = 19,
    CONFIRM_FRIEND_ADDED = 20,
    CONFIRM_CONNECTION_21 = 21,
    CONFIRM_CONNECTION_22 = 22,
    CONFIRM_CONNECTION_23 = 23,
    CONFIRM_CONNECTION_24 = 24,
    CONFIRM_CONNECTION_25 = 25,

    ANSWER_YES = 0,
    ANSWER_NO = 1,
    ANSWER_OK = 2,
    ANSWER_LATER = 3,

    TRACK_MULTIPLAYER_END = 2613,
    TRACK_LEVEL_END = 2612,
    TRACK_SHOP_COINS = 1960,
    TRACK_REASON_QUIT_LEVEL = 2614,
    TRACK_REASON_RESTART_LEVEL = 2615,
    TRACK_REASON_RESTART_CHECKPOINT = 2616,
    TRACK_REASON_QUIT_MULTIPLAYER = 2617,

    ARMOR_NONE = 4,
    NO_ITEM = -1,
    ITEM_REWARD_WEAPON = 30,
    WEAPON_REWARD = 9121,
    WEAPON_CLASS_SNIPER = 5,
    CAMERA_CINEMATIC = 3,

    NUMBER_LENGTH = 32
};

#define COUNT_OF(table) (sizeof(table) / sizeof((table)[0]))

namespace
{
struct SAchievementData
{
    const char *m_character;
    int m_nameId;
    int m_descriptionId;
};

SAchievementData achievementsData[] = {
    { "achievement_usehead", 1070, 1071 },
    { "achievement_headhunter", 1072, 1073 },
    { "achievement_sharpshooter", 1074, 1075 },
    { "achievement_lead", 1076, 1077 },
    { "achievement_quickdeath", 1078, 1079 },
    { "achievement_sonic", 1080, 1081 },
    { "achievement_vandalism", 1082, 1083 },
    { "achievement_akimbo", 1084, 1085 },
    { "achievement_turf", 1086, 1087 },
    { "achievement_survivor", 1088, 1089 },
    { "achievement_tough", 1090, 1091 },
    { "achievement_badcop", 1092, 1093 },
    { "achievement_locknload", 1094, 1095 },
    { "achievement_bling", 1096, 1097 },
    { "achievement_mailman", 1098, 1099 },
    { "achievement_loco", 1100, 1101 },
    { "achievement_noescape", 1102, 1103 },
    { "achievement_vigelante", 1104, 1105 },
    { "achievement_familyguy", 1106, 1107 },
    { "achievement_hardtarget", 1108, 1109 },
    { "achievement_devil", 1110, 1111 },
    { "achievement_recruit", 1112, 1113 },
    { "achievement_trigger", 1114, 1115 },
    { "achievement_serialkiller", 1116, 1117 },
    { "achievement_gangwars", 1118, 1119 },
    { "achievement_urbanchaos", 1120, 1121 },
    { "achievement_streetblood", 1122, 1123 },
    { "achievement_relentless", 1124, 1125 },
    { "achievement_lucky", 1126, 1127 },
    { "achievement_curious", 1128, 1129 },
    { "achievement_excited", 1130, 1131 },
    { "achievement_persistent", 1132, 1133 },
    { "achievement_addict", 1134, 1135 },
    { "achievement_taste", 1136, 1137 },
    { "achievement_underdog", 1138, 1139 },
    { "achievement_topdog", 1140, 1141 },
    { "achievement_lord", 1142, 1143 },
    { "achievement_marksman", 1144, 1145 },
};

const char *SUBTITLES_ASIAN_FIELD = "txt_dialogue_asian";

char ACHIEVEMENT_EARNED_SOUND[] = "sfx_get_achievement_up";
char ACHIEVEMENT_CLOSE_SOUND[] = "sfx_get_achievement_down";

const unsigned int PLAYER_NAME_COLORS[] = { 0xCCFFFFFF, 0xCCFF3300, 0xCC33FF00 };

extern const int itemDescriptions[];
const int itemDescriptions[] = {
    861, 861, 863, 863, 865, 865, 836, 836, 838, 838, 840, 840,
    842, 842, 1301, 1301, 844, 844, 846, 846, 848, 848, 850, 850,
    852, 853, 854, 855, 856, 857, 647, 627, 641, 913, 916, 914,
    917, 915, 918, 648, 642, 644, 630, 645, 635, 643, 628, 637,
    639, 640, 633, 629, 638, 636, 943, 945, 948, 951, 953, 956,
    927, 929, 932, 919, 921, 924, 935, 937, 940
};
}

static const char *GetString(int id)
{
    CStrings *strings = Application::GetInstance()->m_unk_44;
    return strings->m_unk_0 + strings->m_unk_4[id];
}

static FlashEventManager *GetFlashEventManager()
{
    return FlashManager::GetInstance()->GetEvManager();
}

static inline FlashEventableObject *FindById(const std::vector<FlashEventableObject *> &objects, int id)
{
    for (int i = 0; i != objects.size(); ++i) {
        if (objects[i]->m_unk_8 == id)
            return objects[i];
    }
    return NULL;
}

static inline int GetState(const FlashEventableObject *object)
{
    return object->m_unk_4;
}

namespace Menus {

void ConcatenateArmorLostMessage(std::string &, char *, char *);
static const char szIGSubtitleCharName[] = "txt_dialogue";

static inline CArmorManager *GetArmorManager()
{
    return CGameProgress::GetInstance()->m_upgradesManager.m_armorManager;
}

static inline CBulletsManager *GetBulletsManager()
{
    return CGameProgress::GetInstance()->m_upgradesManager.m_bulletsManager;
}

static inline float GetSkipTextOffset()
{
    int language = Application::GetInstance()->m_unk_88;
    if (language == LANGUAGE_KOREAN || language == LANGUAGE_FRENCH || language == LANGUAGE_4 || language == LANGUAGE_8)
        return -30.0f;
    if (language == LANGUAGE_JAPANESE || language == LANGUAGE_9)
        return -11.0f;
    return -14.5f;
}

static inline void PlayMenuSound(const char *sound)
{
    VoxSoundManager::GetInstance()->Play(sound, glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
}

void HudState::Update()
{
    MenuState::Update();

    if (!m_unk_B90) {
        DrawBulletsAndGrenades();
        DrawArmors();
    } else {
        m_unk_B90 = false;
    }

    int milliseconds = CBulletTime::GetInstance()->GetTimeDelta();
    UpdateAchievementsIndicator(milliseconds);

    if (m_unk_768 > 0) {
        m_unk_768 -= milliseconds;
        if (m_unk_768 <= 0) {
            m_unk_768 = 0;
            m_unk_76C = 0;
            m_unk_718.SetVisible(false);
        }
    }

    UpdateHideCheckpoint(milliseconds);
    m_hudRadar.Update();
    m_mpNotifier.Update();
    m_crosshairManager.Update();
    m_pickableNotifier.Update();

    float alpha = 0.75f;
    if (m_unk_E4)
        alpha = 0.0f;
    m_hudRadar.SetAlpha(alpha);
    m_flashJoystick->SetAlpha(alpha);

    if (m_unk_B80) {
        FlashButton *pauseButton = static_cast<FlashButton *>(m_unk_5C[m_unk_B84]);
        if (!pauseButton->AnimationPlaying())
            CLevel::GetLevel()->OpenIngameMenu();
    }

    if (CGameSettings::GetInstance()->m_unk_D) {
        CGameSettings::GetInstance()->m_unk_D = false;
        int weapon = static_cast<WeaponSwitcher *>(FindById(m_unk_5C, BUTTON_WEAPON_SWITCHER))->FindIndexAfterRelease();
        static_cast<WeaponSwitcher *>(FindById(m_unk_5C, BUTTON_WEAPON_SWITCHER))->InterpolateTo(weapon);
    }

    if (CLevel::s_bDebugInfo) {
        std::string debugInfo = FlashManager::GetInstance()->m_unk_AC;
        debugInfo += "\n";
        debugInfo += FlashManager::GetInstance()->m_unk_B0;
        m_unk_B58.SetText(debugInfo.c_str(), true);
    }

    if (CGameSettings::GetInstance()->m_unk_6C != m_unk_B92) {
        SetCrouching(false, true);
        m_unk_B92 = CGameSettings::GetInstance()->m_unk_6C;
    }

    if (CGameSettings::GetInstance()->m_unk_6D != m_unk_B93) {
        if (CBulletTime::GetInstance()->IsActive()) {
            CBulletTime::GetInstance()->Deactivate();
            m_unk_B93 = CGameSettings::GetInstance()->m_unk_6D;
        }
    }

    if (m_unk_B91)
        m_crosshairManager.ShowCrosshair(false);

    float scale = FlashManager::GetInstance()->m_unk_B8;
    float offset = GetSkipTextOffset();
    int buttonX, buttonY;
    FlashManager::GetInstance()->GetPosition("btn_skip", buttonX, buttonY);
    int textX, textY;
    FlashManager::GetInstance()->GetPosition("txt_skip", textX, textY);
    FlashManager::GetInstance()->SetPosition("txt_skip", textX, static_cast<int>(offset / scale));
}

void InGameMenuState::HandleEvent(const SEventInfo &event)
{
    if (!m_eventInfo.m_unk_4 && event.m_unk_C == EVENT_RELEASE)
        m_eventInfo = event;

    if (event.m_unk_C == EVENT_RELEASE) {
        switch (event.m_unk_20) {
        case BUTTON_RESTART:
            FLASH_DBG(8, "IGM_RESTART");
            FlashManager::GetInstance()->PushMenu("IgmRestartMenu", false);
            VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
            CLevel::GetLevel()->SetRestarting(true);
            break;

        case BUTTON_OPTIONS:
            FLASH_DBG(8, "IGM_OPTIONS");
            FlashManager::GetInstance()->PushMenu("IgmOptions", false);
            VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
            break;

        case BUTTON_SHOP:
            FLASH_DBG(8, "IGM_SHOP");
            VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
            FlashManager::GetInstance()->PushMenu("IgmShopMenu", false);
            break;

        case BUTTON_MAIN_MENU:
            FlashManager::GetInstance()->PushMenu("ConfrimForActionMenuState", false);
            FlashManager::GetInstance()->ConfrimForActionMenu()->SetConfirmActionType(CONFIRM_MAIN_MENU);
            FlashManager::GetInstance()->ConfrimForActionMenu()->ShowConfirmText();
            VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
            CLevel::GetLevel()->SetRestarting(true);
            break;

        case BUTTON_RESUME:
            FLASH_DBG(8, "IGM_RESUME");
            CGameSettings::GetInstance()->m_unk_D = true;
            CGameSettings::GetInstance()->Save();
            Application::GetInstance()->m_gxStateStack.PopState();
            break;
        }
    }

    m_eventInfo.m_unk_4 = 0;
}

void ConfrimForActionMenuState::GotFocus()
{
    MenuState::GotFocus();

    FlashManager *fm = FlashManager::GetInstance();
    fm->SetVisible("widgetIGM", true, false);
    fm->SetVisible("btn_igmback", false, false);
    fm->SetVisible("btn_maimmenu_igm", false, false);
    fm->SetVisible("btn_options", false, false);
    fm->SetVisible("btn_shop", false, false);
    fm->SetVisible("btn_resume", false, false);
    fm->SetVisible("btn_default", false, false);
    fm->SetVisible("btn_difficulty_select", false, false);

    m_flashCharacter->SetVisible(true);
    FlashManager::GetInstance()->SetVisible("mc_objectivesbg", false, false);
    ShowConfirmText();
    GetFlashEventManager()->SetHandler(this);
    FocusButton(0);
}

void ConfrimForActionMenuState::HandleEvent(const SEventInfo &event)
{
    if (!m_eventInfo.m_unk_4 && event.m_unk_C == 2) {
        m_eventInfo = event;
    }
    m_eventInfo.m_unk_4 = 0;

    if (event.m_unk_C == 0) {
        FocusButtonById(event.m_unk_20);
        return;
    }
    if (event.m_unk_C != 2) {
        return;
    }

    switch (event.m_unk_20) {
    case 0xfb:
        FLASH_DBG(8, "CFA_BTN_YES");
        if (m_unk_C4 == 4 || m_unk_C4 == 5) {
            VoxSoundManager::GetInstance()->Play("sfx_debrief_stat_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        } else {
            VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        }
        DetermineAndDoPropperAction(0);
        break;
    case 0xfc:
        FLASH_DBG(8, "CFA_BTN_NO");
        DetermineAndDoPropperAction(1);
        VoxSoundManager::GetInstance()->Play("sfx_dealer_int_wrong_answer", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        break;
    case 0xfd:
        FLASH_DBG(8, "CFA_BTN_OK");
        DetermineAndDoPropperAction(2);
        VoxSoundManager::GetInstance()->Play("sfx_dealer_int_wrong_answer", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        break;
    case 0xfe:
        FLASH_DBG(8, "CFA_BTN_LATER");
        DetermineAndDoPropperAction(3);
        VoxSoundManager::GetInstance()->Play("sfx_dealer_int_wrong_answer", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        break;
    default:
        break;
    }
}

void ConfrimForActionMenuState::DetermineAndDoPropperAction(int answer)
{
    switch (m_unk_C4) {
    case CONFIRM_RESTART_LEVEL:
        if (answer == ANSWER_YES) {
            FLASH_DBG(8, "IGM_RESTART_LV CONFIRMED");
            FlashManager::GetInstance()->PopMenu(false);
            FlashManager::GetInstance()->PopMenu(false);
            Application::GetInstance()->m_gxStateStack.PopState();
            VoxSoundManager::GetInstance()->StopAllSounds(100);
            VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
            TrackingLog::GetInstance()->AddEntry(TRACK_LEVEL_END, CGameProgress::GetInstance()->m_unk_0, -1, -1,
                CGameProgress::GetInstance()->m_trophyManager.GetLevelStatistics()[0],
                MpManager::GetInstance()->MP_GetPlayerLevel(MpManager::GetInstance()->IsOnline() ? XPlayerManager::GetInstance()->m_online->m_unk_4->getCurrentPlayerLeaderboardXP() : MpProfile::GetInstance()->m_unk_20), -1, -1, -1, -1, -1,
                CGameProgress::GetInstance()->m_trophyManager.GetLevelStatistics()[7], TRACK_REASON_RESTART_LEVEL);
            CLevel::GetLevel()->RestartLevel(false);
        } else {
            FLASH_DBG(8, "DID NOT CONFIRMED");
            FlashManager::GetInstance()->PopMenu(false);
        }
        break;

    case CONFIRM_RESTART_CHECKPOINT:
        if (answer == ANSWER_YES) {
            FLASH_DBG(8, "IGM_RESTART_CHECK_PNT CONFIRMED");
            FlashManager::GetInstance()->PopMenu(false);
            FlashManager::GetInstance()->PopMenu(false);
            Application::GetInstance()->m_gxStateStack.PopState();
            VoxSoundManager::GetInstance()->StopAllSounds(100);
            VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
            TrackingLog::GetInstance()->AddEntry(TRACK_LEVEL_END, CGameProgress::GetInstance()->m_unk_0, -1, -1,
                CGameProgress::GetInstance()->m_trophyManager.GetLevelStatistics()[0],
                MpManager::GetInstance()->MP_GetPlayerLevel(MpManager::GetInstance()->IsOnline() ? XPlayerManager::GetInstance()->m_online->m_unk_4->getCurrentPlayerLeaderboardXP() : MpProfile::GetInstance()->m_unk_20), -1, -1, -1, -1, -1,
                CGameProgress::GetInstance()->m_trophyManager.GetLevelStatistics()[7], TRACK_REASON_RESTART_CHECKPOINT);
            CLevel::GetLevel()->RestartLevel(true);
        } else {
            FLASH_DBG(8, "DID NOT CONFIRMED");
            FlashManager::GetInstance()->PopMenu(false);
        }
        break;

    case CONFIRM_MAIN_MENU:
        if (answer == ANSWER_YES) {
            FLASH_DBG(8, "IGM_MAIN_MENU CONFIRMED");
            if (MpManager::GetInstance()->IsMultiplayerGame()) {
                if (!MpManager::GetInstance()->m_unk_34)
                    MpManager::GetInstance()->MP_UpdatePlayerStatistics();
                if (MpManager::GetInstance()->IsOnline()) {
                    XPlayerManager::GetInstance()->m_unk_4->SetOnlineState(static_cast<LobbyState>(18), static_cast<LobbyState>(3));
                    XPlayerManager::GetInstance()->m_unk_4->IsHandleEventLeaveRoom();
                }
                TrackingLog::GetInstance()->AddEntry(TRACK_MULTIPLAYER_END, -1, MpManager::GetInstance()->m_unk_8,
                    MpManager::GetInstance()->m_unk_0,
                    CGameProgress::GetInstance()->m_trophyManager.GetLevelStatistics()[0],
                    MpManager::GetInstance()->MP_GetPlayerLevel(MpManager::GetInstance()->m_unk_4510[MpManager::GetInstance()->m_unk_4]->m_unk_34), -1, -1, -1, -1, -1,
                    CGameProgress::GetInstance()->m_trophyManager.GetLevelStatistics()[7], TRACK_REASON_QUIT_MULTIPLAYER);
                MpManager::GetInstance()->MP_EndCommunication();
            } else {
                TrackingLog::GetInstance()->AddEntry(TRACK_LEVEL_END, CGameProgress::GetInstance()->m_unk_0, -1, -1,
                    CGameProgress::GetInstance()->m_trophyManager.GetLevelStatistics()[0],
                    MpManager::GetInstance()->MP_GetPlayerLevel(MpManager::GetInstance()->IsOnline() ? XPlayerManager::GetInstance()->m_online->m_unk_4->getCurrentPlayerLeaderboardXP() : MpProfile::GetInstance()->m_unk_20), -1, -1, -1, -1, -1,
                    CGameProgress::GetInstance()->m_trophyManager.GetLevelStatistics()[7], TRACK_REASON_QUIT_LEVEL);
            }
            if (GetArmorManager()->IsArmorActive())
                GetArmorManager()->DestroyArmor();
            VoxSoundManager::GetInstance()->StopAllSounds(100);
            Application::GetInstance()->m_gxStateStack.ClearStateStack();
            GS_MainMenuLoading *loading = new GS_MainMenuLoading(false);
            Application::GetInstance()->m_gxStateStack.PushState(loading);
        } else {
            FLASH_DBG(8, "DID NOT CONFIRMED");
            FlashManager::GetInstance()->PopMenu(false);
        }
        break;

    case CONFIRM_BUY_ITEM:
        if (answer == ANSWER_YES) {
            FLASH_DBG(8, "ITEM BOUGHT");
            if (CGameProgress::GetInstance()->m_upgradesManager.BuyItem(m_unk_CC)) {
                SetConfirmActionType(CONFIRM_ITEM_BOUGHT);
                if (m_unk_CC == ITEM_REWARD_WEAPON)
                    CLevel::GetLevel()->m_weaponManager->PickUpWeapon(WEAPON_REWARD, false);
                ShowConfirmText();
            } else {
                SetConfirmActionType(CONFIRM_TRANSACTION_FAILED);
                ShowConfirmText();
            }
        } else {
            FLASH_DBG(8, "DID NOT CONFIRMED");
            FlashManager::GetInstance()->PopMenu(false);
        }
        break;

    case CONFIRM_BUY_COINS:
        if (answer == ANSWER_YES) {
            FLASH_DBG(8, "Trying to buy coins...");
            SetConfirmActionType(CONFIRM_BUYING_COINS);
            CGameProgress::GetInstance()->m_upgradesManager.BuyGameMoney(m_unk_D0);
            ShowConfirmText();
            if (is9mmFullscreen) {
                storeFullScreenValue = false;
                needToggleFullscreen = true;
            }
            storeActive = true;
            setWindowLevelToNormal();
        } else {
            FLASH_DBG(8, "DID NOT CONFIRMED");
            FlashManager::GetInstance()->PopMenu(false);
        }
        break;

    case CONFIRM_ITEM_BOUGHT:
    case CONFIRM_TRANSACTION_FAILED:
    case CONFIRM_TRANSACTION_FAILED + 1:
    case CONFIRM_TRANSACTION_FAILED + 2:
    case CONFIRM_TRANSACTION_FAILED + 3:
    case CONFIRM_TRANSACTION_FAILED_LAST:
        storeActive = false;
        if (!storeFullScreenValue) {
            storeFullScreenValue = true;
            needToggleFullscreen = true;
        }
        if (answer == ANSWER_OK) {
            FLASH_DBG(8, "OK");
            FlashManager::GetInstance()->PopMenu(false);
        }
        break;

    case CONFIRM_NOT_ENOUGH_COINS:
        if (answer == ANSWER_YES) {
            FLASH_DBG(8, "BUY COINS");
            FlashManager *flash = FlashManager::GetInstance();
            flash->PopMenu(false);
            if (flash->GetCurrentMenuName() != "IGMWeaponSelectMenu") {
                while (flash->GetCurrentMenuName() != "IgmShopMenu")
                    flash->PopMenu(false);
            }
            TrackingLog::GetInstance()->AddEntry(TRACK_SHOP_COINS, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1);
            if (CGameProgress::GetInstance()->m_upgradesManager.CanUseAppstore()) {
                FlashManager::GetInstance()->PushMenu("IgmShopCoinsMenu", false);
                FLASH_DBG(8, "IGM_SHOP_GET_MORE_COINS");
            } else {
                FLASH_DBG(8, "CAN'T CONNECT TO APPSTORE");
                FlashManager::GetInstance()->PushMenu("ConfrimForActionMenuState", false);
                SetConfirmActionType(CONFIRM_NO_APPSTORE);
                ShowConfirmText();
            }
        } else {
            FLASH_DBG(8, "DID NOT CONFIRMED");
            FlashManager::GetInstance()->PopMenu(false);
        }
        break;

    case CONFIRM_REVIEW:
        if (answer == ANSWER_YES) {
            FLASH_DBG(8, "YES PRESSED - TO DO");
            CGameSettings::GetInstance()->OnReviewGiven();
            Application::GetInstance()->m_unk_7C = 0;
            CGameSettings::GetInstance()->m_unk_68 = 0;
            FLASH_DBG(8, "MORE GAMES");
            GS_IGP *moreGames = new GS_IGP();
            Application::GetInstance()->m_gxStateStack.PushState(moreGames);
        } else if (answer == ANSWER_NO) {
            FLASH_DBG(8, "NO PRESSED");
            CGameSettings::GetInstance()->OnReviewIgnored();
        } else if (answer == ANSWER_LATER) {
            FLASH_DBG(8, "LATER PRESSED");
            CGameSettings::GetInstance()->OnReviewLater();
        }
        if (!MpManager::GetInstance()->IsMultiplayerGame())
            CLevel::GetLevel()->StartNextLevel();
        else
            CLevel::GetLevel()->QuitToMainMenu(false);
        break;

    case CONFIRM_ADD_FRIEND:
        if (answer == ANSWER_YES) {
            XPlayerManager::GetInstance()->m_cglLive->m_glxPlayerUserFriend->sendAddUserFriend(const_cast<char *>(m_unk_C8.c_str()), NULL, false);
            FLASH_DBG(8, "YES PRESSED");
            FlashManager::GetInstance()->PopMenu(false);
            FlashManager::GetInstance()->PushMenu("ConfrimForActionMenuState", false);
            FlashManager::GetInstance()->ConfrimForActionMenu()->SetConfirmActionType(CONFIRM_FRIEND_ADDED);
            FlashManager::GetInstance()->ConfrimForActionMenu()->ShowConfirmText();
        } else if (answer == ANSWER_NO) {
            FLASH_DBG(8, "NO PRESSED");
            FlashManager::GetInstance()->PopMenu(false);
        }
        break;

    case CONFIRM_ALREADY_FRIEND:
    case CONFIRM_FRIEND_ADDED:
        if (answer == ANSWER_OK)
            FlashManager::GetInstance()->PopMenu(false);
        break;

    case CONFIRM_CONNECTION_21:
        if (answer == ANSWER_OK) {
            FLASH_DBG(8, "OK PRESSED ");
            MpManager::GetInstance()->MP_EndCommunication();
            FlashManager::GetInstance()->PopAll();
            CLevel::GetLevel()->QuitToMainMenu(false);
        }
        break;

    case CONFIRM_CONNECTION_22:
        if (answer == ANSWER_OK) {
            FLASH_DBG(8, "OK PRESSED ");
            MpManager::GetInstance()->MP_EndCommunication();
            FlashManager::GetInstance()->PopAll();
            CLevel::GetLevel()->QuitToMainMenu(false);
        }
        break;

    case CONFIRM_CONNECTION_23:
        if (answer == ANSWER_OK) {
            FLASH_DBG(8, "OK PRESSED ");
            MpManager::GetInstance()->MP_EndCommunication();
            FlashManager::GetInstance()->PopAll();
            CLevel::GetLevel()->QuitToMainMenu(false);
        }
        break;

    case CONFIRM_CONNECTION_24:
        if (answer == ANSWER_OK) {
            FLASH_DBG(8, "OK PRESSED ");
            MpManager::GetInstance()->MP_EndCommunication();
            FlashManager::GetInstance()->PopAll();
            CLevel::GetLevel()->QuitToMainMenu(false);
        }
        break;

    case CONFIRM_CONNECTION_25:
        if (answer == ANSWER_OK) {
            FLASH_DBG(8, "OK PRESSED ");
            MpManager::GetInstance()->MP_EndCommunication();
            FlashManager::GetInstance()->PopAll();
            CLevel::GetLevel()->QuitToMainMenu(false);
        }
        break;

    case CONFIRM_LEVEL_UP:
        if (answer == ANSWER_OK) {
            FLASH_DBG(8, "OK PRESSED");
            ++m_unk_D4;
            if (m_unk_D4 <= m_unk_D8)
                ShowConfirmText();
            else
                FlashManager::GetInstance()->PopMenu(false);
        }
        break;

    case CONFIRM_SKILL_REQUIRED:
    case CONFIRM_NO_APPSTORE:
        if (answer == ANSWER_OK) {
            FLASH_DBG(8, "OK PRESSED");
            FlashManager::GetInstance()->PopMenu(false);
        }
        break;
    }
}

void ShowTransactionSuccessfulMessage()
{
    if (FlashManager::GetInstance()->ConfrimForActionMenu()) {
        FlashManager::GetInstance()->ConfrimForActionMenu()->SetConfirmActionType(7);
        FlashManager::GetInstance()->ConfrimForActionMenu()->ShowConfirmText();
    }
}

void ShowTransactionFailedMessage(int reason)
{
    if (FlashManager::GetInstance()->ConfrimForActionMenu()) {
        FlashManager::GetInstance()->ConfrimForActionMenu()->SetConfirmActionType(reason + 8);
        FlashManager::GetInstance()->ConfrimForActionMenu()->ShowConfirmText();
    }
}

void IgmRestartMenu::HandleEvent(const SEventInfo &event)
{
    if (!m_eventInfo.m_unk_4 && event.m_unk_C == EVENT_RELEASE)
        m_eventInfo = event;
    m_eventInfo.m_unk_4 = 0;

    if (event.m_unk_C == EVENT_RELEASE) {
        switch (event.m_unk_20) {
        case BUTTON_RESTART_LEVEL:
            FLASH_DBG(8, "IGM_RESTART_LV");
            FlashManager::GetInstance()->PushMenu("ConfrimForActionMenuState", false);
            FlashManager::GetInstance()->ConfrimForActionMenu()->SetConfirmActionType(CONFIRM_RESTART_LEVEL);
            FlashManager::GetInstance()->ConfrimForActionMenu()->ShowConfirmText();
            VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
            break;

        case BUTTON_RESTART_CHECKPOINT:
            FLASH_DBG(8, "IGM_RESTART_CHECK_PNT");
            FlashManager::GetInstance()->PushMenu("ConfrimForActionMenuState", false);
            FlashManager::GetInstance()->ConfrimForActionMenu()->SetConfirmActionType(CONFIRM_RESTART_CHECKPOINT);
            FlashManager::GetInstance()->ConfrimForActionMenu()->ShowConfirmText();
            VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
            break;

        case BUTTON_BACK:
            FLASH_DBG(8, "IGM_BACK");
            VoxSoundManager::GetInstance()->Play("sfx_dealer_int_wrong_answer", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
            FlashManager::GetInstance()->PopMenu(false);
            break;
        }
    }
}

void ConfrimForActionMenuState::ShowConfirmText()
{
    static const int failedID[] = { 1154, 1342, 1343, 1344, 1345 };

    char text[1024];
    char levelMessage[1024];
    char secondText[256];
    char itemText[64];
    char levelText[NUMBER_LENGTH];
    char number[NUMBER_LENGTH];

    switch (m_unk_C4) {
    case CONFIRM_RESTART_LEVEL: {
        GXCharToChar(text, GetString(120), false);
        std::string message;
        if (GetArmorManager()->IsArmorActive()) {
            GXCharToChar(secondText, GetString(1036), false);
            ConcatenateArmorLostMessage(message, text, secondText);
        } else {
            message = text;
        }
        FlashManager::GetInstance()->SetText("txt_message", message.c_str(), false);
        break;
    }

    case CONFIRM_RESTART_CHECKPOINT: {
        GXCharToChar(text, GetString(121), false);
        std::string message;
        if (GetArmorManager()->IsArmorActive()) {
            GXCharToChar(secondText, GetString(1036), false);
            ConcatenateArmorLostMessage(message, text, secondText);
        } else {
            message = text;
        }
        FlashManager::GetInstance()->SetText("txt_message", message.c_str(), false);
        break;
    }

    case CONFIRM_MAIN_MENU: {
        GXCharToChar(text, GetString(119), false);
        std::string message;
        if (GetArmorManager()->IsArmorActive()) {
            GXCharToChar(secondText, GetString(1036), false);
            ConcatenateArmorLostMessage(message, text, secondText);
        } else {
            message = text;
        }
        FlashManager::GetInstance()->SetText("txt_message", message.c_str(), false);
        FlashManager::GetInstance()->SetVisible("txt_mainmenu_HUD", false, false);
        FlashManager::GetInstance()->SetVisible("btn_maimmenu_igm", false, false);
        FlashManager::GetInstance()->SetVisible("txt_retry_HUD", false, false);
        break;
    }

    case CONFIRM_BUY_ITEM:
        GXCharToChar(text, GetString(829), false);
        FlashManager::GetInstance()->SetText("txt_message", text, false);
        break;

    case CONFIRM_BUY_COINS:
        GXCharToChar(text, GetString(829), false);
        FlashManager::GetInstance()->SetText("txt_message", text, false);
        break;

    case CONFIRM_BUYING_COINS:
        GXCharToChar(text, GetString(1155), false);
        FlashManager::GetInstance()->SetText("txt_message", text, false);
        break;

    case CONFIRM_ITEM_BOUGHT:
        GXCharToChar(text, GetString(1153), false);
        if (MpManager::GetInstance()->IsMultiplayerGame() && (m_unk_CC == 0 || m_unk_CC == 2 || m_unk_CC == 4)) {
            GXCharToChar(secondText, GetString(1310), false);
            strcat(text, "\n\n");
            strcat(text, secondText);
        }
        FlashManager::GetInstance()->SetText("txt_message", text, false);
        break;

    case CONFIRM_TRANSACTION_FAILED:
    case CONFIRM_TRANSACTION_FAILED + 1:
    case CONFIRM_TRANSACTION_FAILED + 2:
    case CONFIRM_TRANSACTION_FAILED + 3:
    case CONFIRM_TRANSACTION_FAILED_LAST:
        GXCharToChar(text, GetString(failedID[m_unk_C4 - CONFIRM_TRANSACTION_FAILED]), false);
        FlashManager::GetInstance()->SetText("txt_message", text, false);
        m_unk_E8->SetVisible(true);
        break;

    case CONFIRM_NOT_ENOUGH_COINS:
        GXCharToChar(text, GetString(1041), false);
        FlashManager::GetInstance()->SetText("txt_message", text, false);
        break;

    case CONFIRM_SKILL_REQUIRED: {
        GXCharToChar(text, GetString(1162), false);
        std::string message(text);
        if (Application::GetInstance()->m_unk_88 == LANGUAGE_JAPANESE)
            message += "\n";
        else
            message += " ";
        GXCharToChar(text, GetString(GetSkillReqFromShopID(m_unk_CC)), false);
        message += text;
        FlashManager::GetInstance()->SetText("txt_message", message.c_str(), false);
        break;
    }

    case CONFIRM_REVIEW:
        GXCharToChar(text, GetString(1259), false);
        FlashManager::GetInstance()->SetText("txt_message", text, false);
        break;

    case CONFIRM_ADD_FRIEND: {
        GXCharToChar(text, GetString(1306), false);
        FlashManager::GetInstance()->SetText("txt_message", text, false);
        std::string message(text);
        message += " ";
        message += m_unk_C8;
        FlashManager::GetInstance()->SetText("txt_message", message.c_str(), false);
        break;
    }

    case CONFIRM_ALREADY_FRIEND:
        GXCharToChar(text, GetString(1307), false);
        FlashManager::GetInstance()->SetText("txt_message", text, false);
        break;

    case CONFIRM_FRIEND_ADDED:
        GXCharToChar(text, GetString(1305), false);
        FlashManager::GetInstance()->SetText("txt_message", text, false);
        break;

    case CONFIRM_CONNECTION_22:
        GXCharToChar(text, GetString(247), false);
        FlashManager::GetInstance()->SetText("txt_message", text, false);
        break;

    case CONFIRM_CONNECTION_23:
        GXCharToChar(text, GetString(1272), false);
        FlashManager::GetInstance()->SetText("txt_message", text, false);
        break;

    case CONFIRM_CONNECTION_21:
    case CONFIRM_CONNECTION_25:
        GXCharToChar(text, GetString(248), false);
        FlashManager::GetInstance()->SetText("txt_message", text, false);
        break;

    case CONFIRM_CONNECTION_24:
        GXCharToChar(text, GetString(1284), false);
        FlashManager::GetInstance()->SetText("txt_message", text, false);
        break;

    case CONFIRM_LEVEL_UP: {
        GXCharToChar(levelMessage, GetString(1289), false);
        GXCharToChar(levelText, GetString(758), false);
        strcat(levelMessage, levelText);
        FormatNumber(number, m_unk_D4, NUMBER_LENGTH - 1, true);
        strcat(levelMessage, " ");
        strcat(levelMessage, number);

        SLevelUpAwards awards = CGameProgress::GetInstance()->m_upgradesManager.GetAwardsForLevel(m_unk_D4, m_unk_DC);
        if (awards.m_unk_0 != NO_ITEM) {
            strcat(levelMessage, "\n");
            GXCharToChar(text, GetString(1068), false);
            strcat(levelMessage, text);
            strcat(levelMessage, " ");
            GXCharToChar(itemText, GetString(itemDescriptions[awards.m_unk_0]), false);
            strcat(levelMessage, itemText);
        }
        if (awards.m_unk_4 != NO_ITEM) {
            strcat(levelMessage, "\n");
            GXCharToChar(text, GetString(1068), false);
            strcat(levelMessage, text);
            strcat(levelMessage, " ");
            GXCharToChar(itemText, GetString(itemDescriptions[awards.m_unk_4]), false);
            strcat(levelMessage, itemText);
        }
        if (awards.m_unk_8 != NO_ITEM) {
            strcat(levelMessage, "\n");
            GXCharToChar(secondText, GetString(1069), false);
            strcat(levelMessage, secondText);
            strcat(levelMessage, " ");
            GXCharToChar(text, GetString(itemDescriptions[awards.m_unk_8]), false);
            strcat(levelMessage, text);
            if (awards.m_unk_C > 1) {
                FormatNumber(itemText, awards.m_unk_C, NUMBER_LENGTH - 1, true);
                strcat(levelMessage, " x");
                strcat(levelMessage, itemText);
            }
        }
        FlashManager::GetInstance()->SetText("txt_message", levelMessage, false);
        break;
    }

    case CONFIRM_NO_APPSTORE:
        GXCharToChar(levelMessage, GetString(1300), false);
        FlashManager::GetInstance()->SetText("txt_message", levelMessage, false);
        break;
    }

    int textHeight = FlashManager::GetInstance()->GetTextHeight("txt_message");
    glitch::core::recti bounds(0, 0, 0, 0);
    m_flashCharacter->GetBounds(bounds);
    int backgroundX = 0;
    int backgroundY = 0;
    m_flashCharacter->GetPosition(backgroundX, backgroundY);
    int textX = 0;
    int textY = 0;
    FlashManager::GetInstance()->GetPosition("txt_message", textX, textY);
    if (static_cast<HudState *>(FlashManager::GetInstance()->GetHud())->m_unk_D8) {
        static_cast<HudState *>(FlashManager::GetInstance()->GetHud())->m_unk_D8 = false;
        FlashManager::GetInstance()->SetPosition("txt_message", textX, bounds.UpperLeftCorner.Y);
    } else {
        FlashManager::GetInstance()->SetPosition("txt_message", textX, bounds.UpperLeftCorner.Y + (bounds.LowerRightCorner.Y - bounds.UpperLeftCorner.Y - textHeight) / 2);
    }
    FlashManager::GetInstance()->SetVisible("txt_message", true, false);
    FlashManager::GetInstance()->SetVisible("btn_igmback", false, false);
}

OptionsMenu::OptionsMenu()
    : MenuState("IgmOptions")
{
    m_unk_90.push_back(3);

    m_unk_5C.push_back(new FlashButton("btn_sounds", BUTTON_SOUNDS, "txt_sounds", 767, false, false));
    m_unk_5C.push_back(new FlashButton("btn_controls", BUTTON_CONTROLS, "txt_controls_igm", 768, false, false));
    m_unk_5C.push_back(new FlashButton("btn_advanced", BUTTON_DISPLAY, "txt_advanced", 1360, false, false));
    m_unk_5C.push_back(new FlashButton("btn_help_igm", BUTTON_HELP, "txt_help_igm", 135, false, false));

    std::vector<int> difficultyNames;
    difficultyNames.push_back(1058);
    difficultyNames.push_back(1059);
    difficultyNames.push_back(1060);
    difficultyNames.push_back(1261);
    FlashMultiTextButton *difficultyButton = new FlashMultiTextButton("btn_difficulty_select", BUTTON_DIFFICULTY, "txt_difficulty_select", difficultyNames, 0, false);
    m_unk_5C.push_back(difficultyButton);

    m_unk_5C.push_back(new FlashButton("btn_igmback", BUTTON_BACK, "txt_back", 764, false, false));
}

ConfrimForActionMenuState::ConfrimForActionMenuState()
    : MenuState("ConfrimForActionMenuState")
{
    m_unk_90.push_back(2);

    m_unk_E4 = new FlashButton("btn_no", BUTTON_NO, "txt_no", 137, false, false);
    m_unk_5C.push_back(m_unk_E4);
    m_unk_E0 = new FlashButton("btn_yes", BUTTON_YES, "txt_yes", 136, false, false);
    m_unk_5C.push_back(m_unk_E0);
    m_unk_E8 = new FlashButton("btn_ok_igm", BUTTON_OK, "txt_ok_igm", 83, false, false);
    m_unk_5C.push_back(m_unk_E8);
    m_unk_EC = new FlashButton("btn_later_igm", BUTTON_LATER, "txt_later_igm", 1260, false, false);
    m_unk_5C.push_back(m_unk_EC);

    m_flashCharacter = new FlashCharacter("confirm_message_background", false);
}

void HudState::UpdateMpTargetVisibility(bool visible)
{
    CWeaponManager *weaponManager = CLevel::GetLevel()->m_weaponManager;
    CWeaponManager *otherManager = CLevel::GetLevel()->m_weaponManager;
    CGameObject *target = weaponManager->m_unk_104.m_unk_0;
    if (!target)
        target = otherManager->m_unk_160.m_unk_0;
    if (target) {
        MpPlayer *player = MpManager::GetInstance()->GetMpPlayer(target);
        if (player) {
            m_mpPlayer = player;
            m_unk_B8C = 1500;
        }
    }

    if (visible && m_unk_B8C > 0 && m_mpPlayer) {
        float height = static_cast<RemotePlayerComponent *>(m_mpPlayer->GetRemotePlayerComponent())->GetHeight();
        glitch::core::vector3df position = m_mpPlayer->m_gameObject->m_unk_58 + glitch::core::vector3df(0.0f, 0.0f, height + 10.0f);
        glitch::core::position2d<int> screenPosition(0, 0);
        if (CLevel::GetLevel()->GetScreenCoordinatesFrom3DPosition(position, screenPosition.X, screenPosition.Y)) {
            MpManager *manager = MpManager::Singleton;
            int ownTeam = manager->m_unk_4510[manager->m_unk_4]->m_unk_18;
            int team = m_mpPlayer->m_unk_18;
            unsigned int color = PLAYER_NAME_COLORS[manager->IsTeamGame() ? (ownTeam == team ? 2 : 1) : 0];

            FlashCharacter *name = &m_unk_798[COUNT_OF(m_unk_798) - 1];
            glitch::core::recti bounds(0, 0, 0, 0);
            name->GetBounds(bounds);
            name->SetPosition(screenPosition.X - (bounds.LowerRightCorner.X - bounds.UpperLeftCorner.X) / 2, screenPosition.Y - 20);
            name->SetText(reinterpret_cast<const char *>(MpManager::GetInstance()->MP_GetPlayerNameForIndex(m_mpPlayer->m_unk_C)), false);
            name->SetColorTransform(color, 0);
            name->SetVisible(true);
            name->SetAlpha(m_unk_B8C / 1000.0f);
            m_unk_B8C -= Application::GetInstance()->m_unk_74;
            return;
        }
    } else {
        m_mpPlayer = NULL;
    }
    m_unk_798[COUNT_OF(m_unk_798) - 1].SetVisible(false);
}

void HudState::HandleEvent(const SEventInfo &event)
{
    switch (event.m_unk_20) {
    case BUTTON_FIRE:
        HandleRotateScreenEvent(event);
        if (event.m_unk_8) {
            EvGeneric fireEvent(0x17);
            GlobalEventManager::GetInstance()->raiseSync(fireEvent);
        }
        if (event.m_unk_C == EVENT_RELEASE) {
            EvGeneric fireEvent(0x18);
            GlobalEventManager::GetInstance()->raiseSync(fireEvent);
        }
        break;

    case BUTTON_SLOW_MOTION:
        if (m_unk_DD) {
            if (event.m_unk_C == EVENT_RELEASE)
                CLevel::GetLevel()->GetPlayerComponent()->Interact();
        } else {
            if (event.m_unk_8)
                GlobalEventManager::GetInstance()->raiseSync(EvSlowMotion(true, 0, 0));
            SlomoButton *button = static_cast<SlomoButton *>(event.m_weaponSwitcher);
            int dragX = event.m_unk_18 - event.m_unk_10;
            int dragY = event.m_unk_1C - event.m_unk_14;
            if (event.m_unk_C == EVENT_MOVE) {
                button->Drag(dragX, dragY);
                if (dragX * dragX + dragY * dragY >= 625) {
                    GlobalEventManager::GetInstance()->raiseSync(EvSlowMotion(false, dragX, dragY));
                    button->ResetDrag();
                    button->SetState(FlashEventableObject::E_STATE_3);
                    const_cast<SEventInfo &>(event).m_unk_C = EVENT_RELEASE;
                }
            } else if (event.m_unk_C == EVENT_RELEASE) {
                button->ResetDrag();
            }
        }
        break;

    case BUTTON_STANCE:
        if (event.m_unk_C == EVENT_RELEASE) {
            if (CLevel::GetLevel() && CLevel::GetLevel()->GetPlayerComponent() && CLevel::GetLevel()->GetPlayerComponent()->IsWatchingCinematic())
                return;
            if (event.m_weaponSwitcher->IsPointIn(event.m_unk_18, event.m_unk_1C))
                ToggleCrouching();
        }
        break;

    case BUTTON_PAUSE:
        if (event.m_unk_C == EVENT_RELEASE) {
            if (FindById(m_unk_5C, BUTTON_PAUSE)->m_unk_4 != FlashEventableObject::E_STATE_4 && FindById(m_unk_5C, BUTTON_PAUSE)->m_unk_4 != FlashEventableObject::E_STATE_1) {
                if (!CLevel::GetLevel()->GetPlayer()->IsDead() || MpManager::GetInstance()->IsMultiplayerGame())
                    m_unk_B80 = true;
            }
        }
        break;

    case BUTTON_JOYSTICK: {
        FlashJoystick *joystick = static_cast<FlashJoystick *>(event.m_weaponSwitcher);
        if (event.m_unk_8) {
            joystick->FadeIn();
            joystick->SetPos(event.m_unk_10, event.m_unk_14);
            m_hudRadar.FadeIn();
            joystick->Move(event.m_unk_18, event.m_unk_1C);
        }
        if (event.m_unk_C == EVENT_MOVE)
            joystick->Move(event.m_unk_18, event.m_unk_1C);
        if (event.m_unk_C == EVENT_RELEASE) {
            if (CMinigameControls::GetInstance()->started() && CMinigameControls::GetInstance()->m_unk_4C == 2)
                return;
            joystick->FadeOut();
            joystick->ReturnToInitPos();
            m_hudRadar.FadeOut();
        }
        break;
    }

    case BUTTON_WEAPON_SWITCHER: {
        WeaponSwitcher *switcher = static_cast<WeaponSwitcher *>(event.m_weaponSwitcher);
        if (event.m_unk_8) {
            switcher->ProcessTouch(event.m_unk_18, event.m_unk_1C);
        } else {
            switch (event.m_unk_C) {
            case EVENT_MOVE:
                switcher->ProcessMove(event.m_unk_18 - event.m_unk_10, event.m_unk_1C - event.m_unk_14);
                break;
            case EVENT_RELEASE:
                switcher->ProcessRelease(event.m_unk_18 - event.m_unk_10, event.m_unk_1C - event.m_unk_14);
                break;
            }
        }
        break;
    }

    case BUTTON_MELEE:
        if (event.m_unk_C == EVENT_RELEASE)
            CLevel::GetLevel()->GetPlayerComponent()->MeleeAttack();
        break;

    case BUTTON_ZOOM_IN:
        if ((FindById(m_unk_5C, BUTTON_SPRINT)->m_unk_4 == FlashEventableObject::E_STATE_4 || FindById(m_unk_5C, BUTTON_SPRINT)->m_unk_4 == FlashEventableObject::E_STATE_0) && event.m_unk_C == EVENT_PRESS)
            SniperZoomIn();
        break;

    case BUTTON_ZOOM_OUT:
        if (event.m_unk_C == EVENT_RELEASE)
            SniperZoomOut();
        break;

    case BUTTON_MINIGAME_AREA:
        if (event.m_unk_8) {
            CMinigameControls::GetInstance()->updateTouch(false, glitch::core::position2d<int>(-1, -1), false);
            m_unk_E0 = event.m_unk_4;
        }
        if (m_unk_E0 == event.m_unk_4) {
            bool isTouched = event.m_unk_C != EVENT_RELEASE;
            const glitch::core::position2d<int> position(event.m_unk_18, event.m_unk_1C);
            CMinigameControls::GetInstance()->updateTouch(isTouched, position, event.m_unk_8);
        }
        break;

    case BUTTON_ROTATE_JOYSTICK:
        HandleRotateScreenEvent(event);
        break;

    case BUTTON_TEXT_HINT:
        HandleRotateScreenEvent(event);
        if (event.m_unk_C == EVENT_RELEASE)
            HideTextHint();
        break;

    case BUTTON_SPRINT:
        if (FindById(m_unk_5C, BUTTON_SPRINT)->m_unk_4 == FlashEventableObject::E_STATE_4 || FindById(m_unk_5C, BUTTON_ZOOM_IN)->m_unk_4 == FlashEventableObject::E_STATE_2 || FindById(m_unk_5C, BUTTON_ZOOM_IN)->m_unk_4 == FlashEventableObject::E_STATE_3)
            return;
        HandleRotateScreenEvent(event);
        if (!CLevel::GetLevel()->GetPlayerComponent()->m_unk_180) {
            if (event.m_unk_C == EVENT_PRESS) {
                FlashManager::GetInstance()->SetVisible("sprint_border", true, false);
                CLevel::GetLevel()->GetPlayerComponent()->SetSprinting(true, false);
            }
        }
        if (event.m_unk_C == EVENT_RELEASE) {
            FlashManager::GetInstance()->SetVisible("sprint_border", false, false);
            CLevel::GetLevel()->GetPlayerComponent()->SetSprinting(false, false);
            GetFlashEventManager()->GetObject(event.m_unk_20)->SetState(FlashEventableObject::E_STATE_0);
        }
        break;

    case BUTTON_SKIP_CINEMATIC:
        if (event.m_unk_C == EVENT_RELEASE && FlashManager::GetInstance()->IsButtonVisible(BUTTON_SKIP_CINEMATIC)) {
            CLevel::GetLevel()->SkipCinematic();
            VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        }
        break;
    }
}

void OptionsMenu::GotFocus()
{
    MenuState::GotFocus();

    FlashManager *manager = FlashManager::GetInstance();
    manager->SetVisible("widgetIGM", true, false);
    manager->SetVisible("btn_resume", false, false);
    manager->SetVisible("btn_options", false, false);
    FlashManager::GetInstance()->SetVisible("btn_maimmenu_igm", false, false);
    manager->SetVisible("btn_armory", false, false);
    manager->SetVisible("btn_score", false, false);
    manager->SetVisible("btn_objective", false, false);
    manager->SetVisible("btn_shop", false, false);

    if (MpManager::GetInstance()->IsMultiplayerGame()) {
        int i = 0;
        while (m_unk_5C.size() > static_cast<unsigned int>(i)) {
            FlashEventableObject *object = m_unk_5C[i];
            if (object->m_unk_8 == 0x5a)
                GetFlashEventManager()->Remove(object);
            ++i;
        }
        manager->SetVisible("btn_cheats", false, false);
    }

    FlashMultiTextButton *difficultyButton =
        static_cast<FlashMultiTextButton *>(GetFlashEventManager()->GetObject(0x33));

    difficultyButton->SetDesiredIndex(CGameSettings::GetInstance()->m_unk_58);
    difficultyButton->UpdateButton(false);

    FlashEventableObject *difficultyObject;
    if (!MpManager::GetInstance()->IsMultiplayerGame()) {
        char text[1024];
        GXCharToChar(text, GetString(123.0), false);
        manager->SetText("txt_selectdifficulty_title_igm", text, false);
        manager->SetVisible("txt_selectdifficulty_title_igm", true, false);
        manager->SetVisible("txt_difficulty_select", true, false);
        difficultyObject = GetFlashEventManager()->GetObject(0x33);
        difficultyObject->SetVisible(true);
    } else {
        manager->SetVisible("txt_selectdifficulty_title_igm", false, false);
        manager->SetVisible("txt_difficulty_select", false, false);
        difficultyObject = GetFlashEventManager()->GetObject(0x33);
        difficultyObject->SetVisible(false);
    }

    GetFlashEventManager()->SetHandler(this);
}

void HudState::ShowKillerInfo()
{
    if (MpManager::GetInstance()->IsMultiplayerGame())
        m_mpNotifier.ShowKillerInfo();
}

void HudState::UpdateSniperAndJumpButtonsMP()
{
    if (!MpManager::GetInstance()->IsMultiplayerGame())
        return;
    if (CLevel::GetLevel() && CLevel::GetLevel()->GetPlayer() && CLevel::GetLevel()->GetPlayer()->IsDead())
        return;
    if (CLevel::GetLevel() && CLevel::GetLevel()->m_weaponManager && CLevel::GetLevel()->m_weaponManager->GetCurrentWeaponComponent()) {
        CWeaponComponent *weapon = static_cast<CWeaponComponent *>(CLevel::GetLevel()->m_weaponManager->GetCurrentWeaponComponent());
        bool hasSniper = weapon->m_componentWeapon->m_unk_4 == WEAPON_CLASS_SNIPER;
        bool isZoomed = CLevel::GetLevel()->m_unk_71;
        bool isSlowMotionVisible = !hasSniper;
        FindById(m_unk_5C, BUTTON_SLOW_MOTION)->SetVisible(isSlowMotionVisible);
        bool isZoomInVisible = hasSniper && !isZoomed;
        FindById(m_unk_5C, BUTTON_ZOOM_IN)->SetVisible(isZoomInVisible);
        bool isZoomOutVisible = hasSniper && isZoomed;
        FindById(m_unk_5C, BUTTON_ZOOM_OUT)->SetVisible(isZoomOutVisible);
    }
}

void IgmCheatsMenu::HandleEvent(const SEventInfo &event)
{
    if (!m_eventInfo.m_unk_4 && event.m_unk_C == EVENT_RELEASE)
        m_eventInfo = event;
    m_eventInfo.m_unk_4 = 0;

    if (event.m_unk_C == EVENT_RELEASE) {
        switch (event.m_unk_20) {
        case BUTTON_CHEAT_WEAPONS: {
            FlashSwitchButtonCopSt *button = static_cast<FlashSwitchButtonCopSt *>(GetFlashEventManager()->GetObject(BUTTON_CHEAT_WEAPONS));
            if (!button->IsOn()) {
                FLASH_DBG(8, "ALL WEAPONS CHEAT ON");
                CLevel::GetLevel()->m_weaponManager->WeaponsCheat();
                button->SetSwitcherText(true);
            } else {
                FLASH_DBG(8, "ALL WEAPONS CHEAT OFF");
                button->SetSwitcherText(false);
            }
            break;
        }

        case BUTTON_CHEAT_GOD_MODE: {
            FlashSwitchButtonCopSt *button = static_cast<FlashSwitchButtonCopSt *>(GetFlashEventManager()->GetObject(BUTTON_CHEAT_GOD_MODE));
            if (!button->IsOn()) {
                FLASH_DBG(8, "IGM_GODMODE_CHEATS_ON");
                CGameSettings::GetInstance()->m_unk_13 = true;
                button->SetSwitcherText(true);
            } else {
                FLASH_DBG(8, "IGM_GODMODE_CHEATS_OFF");
                CGameSettings::GetInstance()->m_unk_13 = false;
                button->SetSwitcherText(false);
            }
            break;
        }

        case BUTTON_CHEAT_AMMO: {
            FlashSwitchButtonCopSt *button = static_cast<FlashSwitchButtonCopSt *>(GetFlashEventManager()->GetObject(BUTTON_CHEAT_AMMO));
            if (!button->IsOn()) {
                FLASH_DBG(8, "IGM_UNL_AMMO_CHEATS_ON");
                CGameSettings::GetInstance()->m_unk_15 = true;
                button->SetSwitcherText(true);
            } else {
                FLASH_DBG(8, "IGM_UNL_AMMO_CHEATS_OFF");
                CGameSettings::GetInstance()->m_unk_15 = false;
                button->SetSwitcherText(false);
            }
            break;
        }

        case BUTTON_CHEAT_UNLOCK_LEVELS: {
            FlashSwitchButtonCopSt *button = static_cast<FlashSwitchButtonCopSt *>(GetFlashEventManager()->GetObject(BUTTON_CHEAT_UNLOCK_LEVELS));
            if (!button->IsOn())
                button->SetSwitcherText(true);
            FLASH_DBG(8, "IGM_UNLOCK_LV_CHEATS_ON");
            for (int i = 0; i < 12; ++i)
                CGameProgress::GetInstance()->m_unk_8[i] = true;
            break;
        }

        case BUTTON_CHEAT_END_LEVEL: {
            FlashSwitchButtonCopSt *button = static_cast<FlashSwitchButtonCopSt *>(GetFlashEventManager()->GetObject(BUTTON_CHEAT_END_LEVEL));
            if (!button->IsOn())
                button->SetSwitcherText(true);
            FLASH_DBG(8, "IGM_COMPLETE_LV_CHEATS_ON");
            CLevel::GetLevel()->RequestEndLevel(true);
            break;
        }

        case BUTTON_CHEAT_NO_CHARACTER: {
            FlashSwitchButtonCopSt *button = static_cast<FlashSwitchButtonCopSt *>(GetFlashEventManager()->GetObject(BUTTON_CHEAT_NO_CHARACTER));
            if (!button->IsOn()) {
                FLASH_DBG(8, "IGM_NO_CHAR_CHEATS_ON");
                CLevel::GetLevel()->GetPlayer()->SetVisible(false);
                button->SetSwitcherText(true);
            } else {
                FLASH_DBG(8, "IGM_NO_CHAR_CHEATS_OFF");
                CLevel::GetLevel()->GetPlayer()->SetVisible(true);
                button->SetSwitcherText(false);
            }
            break;
        }

        case BUTTON_CHEAT_NO_HUD: {
            FlashSwitchButtonCopSt *button = static_cast<FlashSwitchButtonCopSt *>(GetFlashEventManager()->GetObject(BUTTON_CHEAT_NO_HUD));
            HudState *hud = static_cast<HudState *>(m_menuFX->GetState("Hud"));
            if (!button->IsOn()) {
                FLASH_DBG(8, "IGM_NO_HUD_CHEATS_CHEATS_ON");
                hud->HideHudViaCheat(true);
                button->SetSwitcherText(true);
            } else {
                FLASH_DBG(8, "IGM_NO_HUD_CHEATS_CHEATS_OFF");
                hud->HideHudViaCheat(false);
                button->SetSwitcherText(false);
            }
            break;
        }

        case BUTTON_BACK:
            FLASH_DBG(8, "IGM_BACK");
            VoxSoundManager::GetInstance()->Play("sfx_dealer_int_wrong_answer", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
            FlashManager::GetInstance()->PopMenu(false);
            break;
        }
    }
}

void HudState::GotFocus()
{
    m_unk_E0 = -1;
    MenuState::GotFocus();
    FlashManager::GetInstance()->SetVisible("btn_maimmenu_igm", false, false);

    for (int i = 0; i < m_unk_5C.size(); ++i) {
        GetFlashEventManager()->Add(m_unk_5C[i]);
        FlashEventableObject *button = m_unk_5C[i];
        int id = button->m_unk_8;
        if (id == BUTTON_FIRE || id == BUTTON_SLOW_MOTION || id == BUTTON_STANCE || id == BUTTON_SPRINT || id == BUTTON_MELEE || id == BUTTON_ZOOM_IN || id == BUTTON_ZOOM_OUT)
            FlashManager::GetInstance()->AddSavedBtnToSetList(button, false);
    }

    if (!Application::GetInstance()->m_gxStateStack.CurrentState()->isKindOf(0x23))
        FlashManager::GetInstance()->SetButtonVisible(BUTTON_PAUSE, true);

    if (m_unk_420) {
        m_unk_420 = false;
        Application::GetInstance()->LoadInterfaceData();
        SetLoadedInterfacePositions();
        FlashManager::GetInstance()->SetJoystickPosition(true);
    }

    m_flashJoystick->ReturnToInitPos();
    m_slomoButton->ResetDrag();
    EnableGyroscope(CGameSettings::GetInstance()->m_unk_60);
    m_rotateJoystick->UseGyroscope(CGameSettings::GetInstance()->m_unk_60);
    m_unk_684.SetVisible(true);
    m_unk_65C.SetVisible(false);
    GetFlashEventManager()->SetMenuBehavior(FlashEventManager::MENU_BEHAVIOR_0);

    if (m_unk_6B8.size() != 0) {
        m_unk_684.SetVisible(true);
        m_unk_65C.SetVisible(true);
        m_unk_5E4.SetVisible(true);
        m_unk_60C.SetVisible(true);
        m_unk_634.SetVisible(true);
        SetAchievementIndicatorValues();
    }

    if (CMinigameControls::GetInstance()->started() && CMinigameControls::GetInstance()->m_unk_4C == 2 && !CLevel::GetLevel()->IsRestarting()) {
        FlashManager::GetInstance()->SetVisible("btn_crane_up", true, false);
        FlashManager::GetInstance()->SetVisible("btn_crane_down", true, false);
        FlashManager::GetInstance()->SetVisible("btn_crane_left", true, false);
        FlashManager::GetInstance()->SetVisible("btn_crane_right", true, false);
    }

    GetFlashEventManager()->SetHandler(this);
    m_unk_B58.SetVisible(CLevel::s_bDebugInfo);
    m_unk_B30.SetVisible(false);

    float scale = FlashManager::GetInstance()->m_unk_B8;
    int lineHeight = static_cast<int>(CLevel::consts.m_cinematicLineHeight);
    int buttonX, buttonY;
    FlashManager::GetInstance()->GetPosition("btn_skip", buttonX, buttonY);
    glitch::core::recti bounds(0, 0, 0, 0);
    FlashManager::GetInstance()->GetBounds(bounds, "btn_skip");
    FlashManager::GetInstance()->SetPosition("btn_skip", buttonX, g_ScreenH - lineHeight - ((bounds.LowerRightCorner.Y - bounds.UpperLeftCorner.Y) >> 1) - static_cast<int>(5.0f / scale));

    float offset = GetSkipTextOffset();
    FlashManager::GetInstance()->GetPosition("btn_skip", buttonX, buttonY);
    int textX, textY;
    FlashManager::GetInstance()->GetPosition("txt_skip", textX, textY);
    FlashManager::GetInstance()->SetPosition("txt_skip", textX, static_cast<int>(offset / scale));
}

void OnAchievementEarned(int achievement)
{
    if (FlashManager::GetInstance()->GetHud())
        static_cast<HudState *>(FlashManager::GetInstance()->GetHud())->OnAchievementEarned(achievement);
}

void HudState::OnAchievementEarned(int achievement)
{
    if (achievement < static_cast<int>(COUNT_OF(achievementsData))) {
        m_unk_6B8.push_back(achievement);
        if (m_unk_6B8.size() == 1) {
            m_unk_5E4.SetVisible(true);
            m_unk_60C.SetVisible(true);
            m_unk_634.SetVisible(true);
            m_unk_65C.SetVisible(true);
            m_unk_684.GotoFrame("fade_in", true);
            m_unk_6C4 = 5000;
            SetAchievementIndicatorValues();
        }
    }
}

void HudState::UpdateAchievementsIndicator(int milliseconds)
{
    if (m_unk_6C4 > 0) {
        m_unk_6C4 -= milliseconds;
        int achievement = m_unk_6B8[0];
        char text[256];
        GXCharToChar(text, GetString(achievementsData[achievement].m_nameId), false);
        m_unk_60C.SetText(text, true);
        GXCharToChar(text, GetString(achievementsData[achievement].m_descriptionId), false);
        m_unk_634.SetText(text, true);

        if (m_unk_6C4 <= 0) {
            m_unk_6B8.erase(m_unk_6B8.begin());
            if (m_unk_6B8.size() != 0) {
                m_unk_6C4 = 4000;
                SetAchievementIndicatorValues();
            } else {
                m_unk_6C4 = 0;
                m_unk_684.GotoFrame("fade_out", true);
                VoxSoundManager::GetInstance()->Play(ACHIEVEMENT_CLOSE_SOUND, glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
            }
        }
    }
}

void HudState::SetAchievementIndicatorValues()
{
    VoxSoundManager::GetInstance()->Play(ACHIEVEMENT_EARNED_SOUND, glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
    if (m_unk_6B8.size() != 0) {
        int achievement = m_unk_6B8[0];
        for (int i = 0; i < static_cast<int>(COUNT_OF(achievementsData)); ++i)
            m_unk_6AC[i]->SetVisible(false);
        m_unk_6AC[achievement]->SetVisible(true);

        char text[256];
        GXCharToChar(text, GetString(achievementsData[achievement].m_nameId), false);
        m_unk_60C.SetText(text, true);
        GXCharToChar(text, GetString(achievementsData[achievement].m_descriptionId), false);
        m_unk_634.SetText(text, true);
    }
}

void HudState::SniperZoomIn()
{
    if (CLevel::GetLevel() && CLevel::GetLevel()->GetPlayer())
        CLevel::GetLevel()->GetPlayer()->SetVisible(false);
    CLevel::GetLevel()->m_gameCamera->SetFovInterpolation(m_unk_C4, 190.0f);
    FlashManager::GetInstance()->SetButtonVisible(BUTTON_ZOOM_IN, false);
    FlashManager::GetInstance()->SetButtonVisible(BUTTON_ZOOM_OUT, true);
    FlashManager::GetInstance()->SetButtonVisible(BUTTON_SPRINT, false);
    CLevel::GetLevel()->m_unk_71 = true;
    m_unk_770.SetVisible(true);
    if (!VoxSoundManager::GetInstance()->IsPlaying("sfx_dsr1_zoom_in"))
        VoxSoundManager::GetInstance()->Play("sfx_dsr1_zoom_in", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
}

void HudState::SniperZoomOut()
{
    if (CLevel::GetLevel() && CLevel::GetLevel()->GetPlayer())
        CLevel::GetLevel()->GetPlayer()->SetVisible(true);
    if (CLevel::GetLevel()->m_unk_71 && !VoxSoundManager::GetInstance()->IsPlaying("sfx_dsr1_zoom_out"))
        VoxSoundManager::GetInstance()->Play("sfx_dsr1_zoom_out", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
    CLevel::GetLevel()->m_gameCamera->SetFovInterpolation(CGameCamera::FOV, 190.0f);
    FlashManager::GetInstance()->SetButtonVisible(BUTTON_ZOOM_IN, m_unk_DB);
    FlashManager::GetInstance()->SetButtonVisible(BUTTON_ZOOM_OUT, false);
    if (CLevel::GetLevel() && CLevel::GetLevel()->m_unk_6C == "di_mission.lvc" && CLevel::GetLevel()->m_unk_84 == 7009)
        FlashManager::GetInstance()->SetButtonVisible(BUTTON_SPRINT, false);
    else
        FlashManager::GetInstance()->SetButtonVisible(BUTTON_SPRINT, true);
    CLevel::GetLevel()->m_unk_71 = false;
    m_unk_770.SetVisible(false);
}

void HudState::ShowCheckpoint()
{
    VoxSoundManager::GetInstance()->Play("sfx_hint_panel", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
    char text[1024];
    GXCharToChar(text, GetString(612), false);
    m_unk_978.SetText(text, true);
    m_unk_9A0.SetVisible(true);
    m_unk_9C8.SetVisible(true);
    m_unk_978.SetVisible(true);
    m_unk_9A0.GotoFrame(1, true);
    m_unk_CC = 4000;
}

void ConfrimForActionMenuState::HandleKeyboardEvent(EvKeyboard *event)
{
    if (!event->m_pressed) {
        return;
    }

    switch (event->m_keycode) {
    case 0x26:
        VoxSoundManager::GetInstance()->Play("sfx_tap_continue", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        FocusUpperControl();
        break;
    case 0x28:
        VoxSoundManager::GetInstance()->Play("sfx_tap_continue", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        FocusLowerControl();
        break;
    case 0x27:
        VoxSoundManager::GetInstance()->Play("sfx_tap_continue", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        FocusRightControl();
        break;
    case 0x25:
        VoxSoundManager::GetInstance()->Play("sfx_tap_continue", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        FocusLeftControl();
        break;
    case 0x0d:
    case 0x20:
        if (m_unk_A4 < 0 || m_unk_A4 > static_cast<int>(m_unk_5C.size()) - 1 || !m_unk_5C.size())
            break;
        DoClickOnButton(m_unk_5C[m_unk_A4]);
        break;
    case 0x1b:
        if (m_unk_E4 != 0) {
            DoClickOnButton(m_unk_E4);
        }
        break;
    }
}

void OptionsMenu::HandleEvent(const SEventInfo &event)
{
    if (!m_eventInfo.m_unk_4 && event.m_unk_C == EVENT_RELEASE)
        m_eventInfo = event;
    m_eventInfo.m_unk_4 = 0;

    if (event.m_unk_C == EVENT_RELEASE) {
        switch (event.m_unk_20) {
        case BUTTON_CONTROLS:
            FlashManager::GetInstance()->PushMenu("IgmControlsMenu", false);
            FLASH_DBG(8, "IGM_CONTROLS");
            VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
            break;

        case BUTTON_DISPLAY:
            FlashManager::GetInstance()->PushMenu("IgmDisplay", false);
            FLASH_DBG(8, "IGM_DISPLAY");
            VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
            break;

        case BUTTON_HELP:
            FlashManager::GetInstance()->PushMenu("IgmHelp", false);
            FLASH_DBG(8, "IGM_HELP");
            VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
            break;

        case BUTTON_DEBUG:
            FlashManager::GetInstance()->PushMenu("IgmDebugMenu", false);
            FLASH_DBG(8, "IGM_DEBUG");
            VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
            break;

        case BUTTON_CHEATS:
            FLASH_DBG(8, "IGM_CHEATS");
            FlashManager::GetInstance()->PushMenu("IgmCheatsMenu", false);
            VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
            break;

        case BUTTON_SOUNDS:
            FLASH_DBG(8, "IGM_SOUNDS");
            FlashManager::GetInstance()->PushMenu("IgmOptionsSound", false);
            VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
            break;

        case BUTTON_DIFFICULTY: {
            VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
            FlashMultiTextButton *button = static_cast<FlashMultiTextButton *>(GetFlashEventManager()->GetObject(event.m_unk_20));
            button->GoForward();
            int difficulty = button->GetContentIndex();
            if (difficulty == 3 && !CGameSettings::GetInstance()->m_unk_5D) {
                button->GoForward();
                difficulty = 0;
            }
            CGameSettings::GetInstance()->m_unk_58 = difficulty;
            break;
        }

        case BUTTON_BACK:
            FLASH_DBG(8, "IGM_BACK");
            VoxSoundManager::GetInstance()->Play("sfx_dealer_int_wrong_answer", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
            FlashManager::GetInstance()->PopMenu(false);
            break;
        }
    }
}

void IgmDebugMenu::HandleEvent(const SEventInfo &event)
{
    if (!m_eventInfo.m_unk_4 && event.m_unk_C == EVENT_RELEASE)
        m_eventInfo = event;
    m_eventInfo.m_unk_4 = 0;

    if (event.m_unk_C == EVENT_RELEASE) {
        switch (event.m_unk_20) {
        case BUTTON_DEBUG_FPS: {
            FlashSwitchButtonCopSt *button = static_cast<FlashSwitchButtonCopSt *>(GetFlashEventManager()->GetObject(BUTTON_DEBUG_FPS));
            if (!button->IsOn()) {
                FLASH_DBG(8, "IGM_FPS_DEBUG_ON");
                CLevel::s_bDebugInfo = true;
                button->SetSwitcherText(true);
            } else {
                FLASH_DBG(8, "IGM_FPS_DEBUG_OFF");
                CLevel::s_bDebugInfo = false;
                button->SetSwitcherText(false);
            }
            break;
        }

        case BUTTON_DEBUG_NAVMESH: {
            FlashSwitchButtonCopSt *button = static_cast<FlashSwitchButtonCopSt *>(GetFlashEventManager()->GetObject(BUTTON_DEBUG_NAVMESH));
            if (!button->IsOn()) {
                FLASH_DBG(8, "IGM_NAVMESH_DEBUG_ON");
                CZonesManager::GetInstance()->UpdateNavMeshVisibility();
                button->SetSwitcherText(true);
            } else {
                FLASH_DBG(8, "IGM_NAVMESH_DEBUG_OFF");
                CLevel::s_bDebugNavMesh = false;
                CZonesManager::GetInstance()->UpdateNavMeshVisibility();
                button->SetSwitcherText(false);
            }
            break;
        }

        case BUTTON_DEBUG_COLLISION: {
            FlashSwitchButtonCopSt *button = static_cast<FlashSwitchButtonCopSt *>(GetFlashEventManager()->GetObject(BUTTON_DEBUG_COLLISION));
            if (!button->IsOn()) {
                FLASH_DBG(8, "IGM_COLLISION_DEBUG_ON");
                button->SetSwitcherText(true);
            } else {
                FLASH_DBG(8, "IGM_COLLISION_DEBUG_OFF");
                CLevel::s_bDebugCol = false;
                button->SetSwitcherText(false);
            }
            break;
        }

        case BUTTON_BACK:
            FLASH_DBG(8, "IGM_BACK");
            FlashManager::GetInstance()->PopMenu(false);
            VoxSoundManager::GetInstance()->Play("sfx_dealer_int_wrong_answer", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
            break;
        }
    }
}

void HudState::ToggleCrouching()
{
    SetCrouching(!m_isCrouching, true);
}

void HudState::SetCrouching(bool crouching, bool animate)
{
    if (m_isCrouching != crouching) {
        m_isCrouching = crouching;
        StanceButton *button = static_cast<StanceButton *>(FindById(m_unk_5C, BUTTON_STANCE));
        if (CLevel::GetLevel()->GetPlayerComponent()->IsWatchingCinematic())
            animate = false;
        button->SetCrouching(m_isCrouching, animate);
        CLevel::GetLevel()->GetPlayer()->m_actorsCollisionComponent->SetCrouching(m_isCrouching);
    }
}

void HudState::ShowTextHint(const char *text, bool isWarning, bool keepVisible)
{
    VoxSoundManager::GetInstance()->Play("sfx_hint_panel", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
    InteractableText *hint = static_cast<InteractableText *>(FindById(m_unk_5C, BUTTON_TEXT_HINT));
    hint->SetText(text, isWarning, keepVisible);
    hint->SetEnable(true);
}

void HudState::ShowAll()
{
    m_unk_DA = false;
    m_pickableNotifier.Enable(true);
    for (unsigned int i = 0; i < m_unk_408.size(); ++i) {
        int id = m_unk_5C.at(m_unk_408[i])->m_unk_8;
        if ((id == BUTTON_ZOOM_IN || id == BUTTON_ZOOM_OUT) && !m_unk_DB)
            continue;
        if (id == BUTTON_SLOW_MOTION && m_unk_DB)
            continue;
        m_unk_5C.at(m_unk_408[i])->SetVisible(true);
    }
    m_hudRadar.ShowAll();
    m_unk_408.clear();
    HideTextHint();
}

void HudState::HideTextHint()
{
    FindById(m_unk_5C, BUTTON_TEXT_HINT)->SetEnable(false);
}

FlashEventableObject *HudState::GetWeaponSwitcher()
{
    return FindById(m_unk_5C, BUTTON_WEAPON_SWITCHER);
}

void HudState::DrawBulletsAndGrenades()
{
    static char loadedAmmoString[NUMBER_LENGTH];
    static char notLoadedAmmoString[NUMBER_LENGTH];
    static char bullets[2 * NUMBER_LENGTH];

    if (FindById(m_unk_5C, BUTTON_WEAPON_SWITCHER)->m_unk_4 != FlashEventableObject::E_STATE_4) {
        CWeaponManager *weaponManager = CLevel::GetLevel()->m_weaponManager;
        int notLoadedAmmo = weaponManager->GetNotLoadedAmmo();
        int loadedAmmo = weaponManager->GetLoadedAmmo();
        FormatNumber(loadedAmmoString, loadedAmmo, NUMBER_LENGTH - 1, false);
        FormatNumber(notLoadedAmmoString, notLoadedAmmo, NUMBER_LENGTH - 1, false);
        sprintf(bullets, "%s/%s", loadedAmmoString, notLoadedAmmoString);

        int bulletType = static_cast<CWeaponComponent *>(weaponManager->GetCurrentWeaponComponent())->m_componentWeapon->m_unk_48;
        if (GetBulletsManager()->HasExplosiveBullets(bulletType)) {
            m_unk_44C.SetVisible(true);
            m_unk_44C.SetText(bullets, false);
            m_unk_424.SetVisible(false);
        } else {
            m_unk_424.SetVisible(true);
            m_unk_424.SetText(bullets, false);
            m_unk_44C.SetVisible(false);
        }
    } else {
        m_unk_424.SetVisible(false);
        m_unk_44C.SetVisible(false);
    }
}

void HudState::DrawArmors()
{
    int switcherState = GetState(FindById(m_unk_5C, BUTTON_WEAPON_SWITCHER));
    m_unk_49C.SetVisible(false);
    m_unk_4C4.SetVisible(false);
    m_unk_4EC.SetVisible(false);
    m_unk_53C.SetVisible(false);
    m_unk_564.SetVisible(false);
    m_unk_514.SetVisible(false);

    bool isDestroyed = GetArmorManager()->IsArmorDestroyed();
    if (!isDestroyed)
        m_unk_5DC = GetArmorManager()->GetActiveArmorType();

    if (switcherState != FlashEventableObject::E_STATE_4 && m_unk_5DC != ARMOR_NONE) {
        if (m_unk_5DC == 0)
            m_unk_49C.SetVisible(true);
        else if (m_unk_5DC == 1)
            m_unk_4C4.SetVisible(true);
        else if (m_unk_5DC == 2)
            m_unk_4EC.SetVisible(true);

        char count[NUMBER_LENGTH];
        FormatNumber(count, GetArmorManager()->GetArmorCount(m_unk_5DC), NUMBER_LENGTH - 1, true);
        m_unk_53C.SetText(count, true);
        m_unk_53C.SetVisible(true);

        if (isDestroyed) {
            m_unk_514.SetVisible(true);
        } else {
            m_unk_564.SetVisible(true);
            int amount = GetArmorManager()->GetArmorAmount();
            int resistance = GetArmorManager()->GetArmorResistance(m_unk_5DC);
            char percentage[NUMBER_LENGTH];
            FormatNumber(percentage, amount * 100 / resistance, NUMBER_LENGTH - 1, true);
            if (Application::GetInstance()->m_unk_88 == LANGUAGE_FRENCH)
                strcat(percentage, " ");
            strcat(percentage, "%");
            m_unk_564.SetText(percentage, true);
        }
    }
}

IgmCheatsMenu::IgmCheatsMenu()
    : MenuState("IgmCheatsMenu")
{
    m_unk_90.push_back(6);

    FlashEventableObject *button = new FlashSwitchButtonCopSt(false, BUTTON_CHEAT_END_LEVEL, "mc_endlevel_switchon", "mc_endlevel_switchoff", "endlevel_switch_bg", "txt_endlevel", 436, 436, false);
    m_unk_5C.push_back(button);
    button = new FlashSwitchButtonCopSt(false, BUTTON_CHEAT_UNLOCK_LEVELS, "mc_unlock_switchon", "mc_unlock_switchoff", "unlock_switch_bg", "txt_unlock", 353, 353, false);
    m_unk_5C.push_back(button);
    bool isGodMode = CGameSettings::GetInstance()->m_unk_13;
    button = new FlashSwitchButtonCopSt(isGodMode, BUTTON_CHEAT_GOD_MODE, "mc_god_switchon", "mc_god_switchoff", "god_switch_bg", "txt_god", 57, 58, false);
    m_unk_5C.push_back(button);
    button = new FlashSwitchButtonCopSt(false, BUTTON_CHEAT_WEAPONS, "mc_weapons_switchon", "mc_weapons_switchoff", "weapons_switch_bg", "txt_weapons", 783, 783, true);
    m_unk_5C.push_back(button);
    bool hasInfiniteAmmo = CGameSettings::GetInstance()->m_unk_15;
    button = new FlashSwitchButtonCopSt(hasInfiniteAmmo, BUTTON_CHEAT_AMMO, "mc_ammo_switchon", "mc_ammo_switchoff", "ammo_switch_bg", "txt_ammo", 613, 613, true);
    m_unk_5C.push_back(button);
    button = new FlashSwitchButtonCopSt(false, BUTTON_CHEAT_NO_HUD, "mc_nohud_switchon", "mc_nohud_switchoff", "nohud_switch_bg", "txt_nohud", 614, 614, true);
    m_unk_5C.push_back(button);
    button = new FlashSwitchButtonCopSt(false, BUTTON_CHEAT_NO_CHARACTER, "mc_nochar_switchon", "mc_nochar_switchoff", "nochar_switch_bg", "txt_nochar", 615, 615, true);
    m_unk_5C.push_back(button);

    m_unk_5C.push_back(new FlashButton("btn_igmback", BUTTON_BACK, "txt_back", 764, false, false));
}

bool ConfrimForActionMenuState::AlreadyFriend(const char *name)
{
    for (int i = 0; i < XPlayerManager::GetInstance()->m_cglLive->m_glxPlayerUserFriend->GetFriendsCount(); ++i) {
        if (!XP_API_STRCMP(XPlayerManager::GetInstance()->m_cglLive->m_glxPlayerUserFriend->GetName(i), name))
            return false;
    }
    return true;
}

void OnArmorHit()
{
    if (FlashManager::GetInstance()->GetHud()) {
        HudState *hud = static_cast<HudState *>(FlashManager::GetInstance()->GetHud());
        hud->m_unk_58C.GotoFrame("fade_in", true);
    }
}

void HudState::SlomoButtonShouldInteract(bool shouldInteract)
{
    m_unk_DD = shouldInteract;
    m_uiHint.ShowUIHint(5, shouldInteract);
}

ConfrimForActionMenuState::~ConfrimForActionMenuState()
{
}

HudState::HudState()
    : MenuState("Hud"),
      m_unk_C4(12.0f),
      m_unk_D9(false),
      m_unk_DA(false),
      m_unk_DB(false),
      m_isCrouching(false),
      m_unk_DD(false),
      m_unk_E0(-1),
      m_unk_E4(false),
      m_unk_420(true),
      m_unk_424("ammo_txt", false),
      m_unk_44C("explosive_ammo_txt", false),
      m_unk_474("noconnection_anim", false),
      m_unk_49C("vest1", false),
      m_unk_4C4("vest2", false),
      m_unk_4EC("vest3", false),
      m_unk_514("no_vest", false),
      m_unk_53C("vest_num", false),
      m_unk_564("vest_percentage", false),
      m_unk_58C("widgetVestsused", false),
      m_unk_5B4("vestsused_animation", false),
      m_unk_60C("txt_achievement_name", false),
      m_unk_634("txt_achievement_description", false),
      m_unk_65C("achievements_animation", false),
      m_unk_684("widgetAchievements", false),
      m_unk_6C8("coins_earned", false),
      m_unk_6F0("txt_coins_earned", false),
      m_unk_718("widgetCoinsearned", false),
      m_unk_740("coinsearned_animation", false),
      m_unk_770("scope", false),
      m_unk_978("txt_checkpoint_anim", false),
      m_unk_9A0("widgetCheckpoint", false),
      m_unk_9C8("text_checkpoint_animation", false),
      m_unk_9F0("txt_waiting", false),
      m_unk_A18("widgetMessagewait", false),
      m_unk_A40("widget_waiting", false),
      m_unk_A68("txt_startcount", false),
      m_unk_A90("widgetMessagestart", false),
      m_unk_AB8("text_countdown_animation", false),
      m_unk_AE0(szIGSubtitleCharName, false),
      m_unk_B08(SUBTITLES_ASIAN_FIELD, false),
      m_unk_B30("subtitles_korean", false),
      m_unk_B80(false),
      m_unk_B90(true),
      m_unk_B91(false)
{
    m_unk_90.push_back(0);
    HideAllElements();
    m_crosshairManager.SetCrosshairPosition(g_ScreenW / 2, g_ScreenH / 2);
    FlashManager *flash = FlashManager::GetInstance();

    FlashJoystick *joystick = new FlashJoystick("btn_joystick_stick", "hint_pad", "hint_arrows1", "btn_joystick_bg");
    m_unk_5C.push_back(joystick);
    m_flashJoystick = joystick;

    m_unk_5C.push_back(new FireButton("btn_primary", BUTTON_FIRE));
    flash->SetButtonInitialPos(BUTTON_FIRE);
    m_unk_D4 = m_unk_5C.size() - 1;

    SlomoButton *slomoButton = new SlomoButton(BUTTON_SLOW_MOTION);
    m_unk_5C.push_back(slomoButton);
    flash->SetButtonInitialPos(BUTTON_SLOW_MOTION);
    m_slomoButton = slomoButton;

    m_unk_5C.push_back(new StanceButton("btn_stand", "btn_crouch", BUTTON_STANCE));
    flash->SetButtonInitialPos(BUTTON_STANCE);

    m_unk_5C.push_back(new InteractableText("txt_bgspot", "txt_hint", "txt_warning", BUTTON_TEXT_HINT));

    m_unk_5C.push_back(new FlashButton("btn_igm", BUTTON_PAUSE, NULL, -1, false, false));
    m_unk_B84 = m_unk_5C.size() - 1;

    FlashButton *zoomInButton = new FlashButton("btn_zoomin", BUTTON_ZOOM_IN, NULL, -1, false, false);
    m_unk_5C.push_back(zoomInButton);
    zoomInButton->SetVisible(false);

    FlashButton *zoomOutButton = new FlashButton("btn_zoomout", BUTTON_ZOOM_OUT, NULL, -1, false, false);
    m_unk_5C.push_back(zoomOutButton);
    zoomOutButton->SetVisible(false);

    FlashButton *skipButton = new FlashButton("btn_skip", BUTTON_SKIP_CINEMATIC, "txt_skip", 1417, false, false);
    skipButton->SetBounds(g_ScreenW - 25, g_ScreenH - 25, 50, 50, false);
    m_unk_5C.push_back(skipButton);

    FlashButton *sprintButton = new FlashButton("btn_sprint", BUTTON_SPRINT, NULL, -1, false, false);
    flash->SetButtonInitialPos(BUTTON_SPRINT);
    m_unk_5C.push_back(sprintButton);

    m_unk_5C.push_back(new FlashButton("btn_melee", BUTTON_MELEE, NULL, -1, false, false));
    flash->SetButtonInitialPos(BUTTON_MELEE);

    m_unk_5C.push_back(new WeaponSwitcher("btn_beretta", "btn_weapon_bg", "arrows"));

    CLevel::GetLevel()->m_pickupManager.Init();
    m_mpNotifier.Init();

    QuickTapButton *leftButton = new QuickTapButton(0, 50, g_ScreenH / 2);
    QuickTapButton *rightButton = new QuickTapButton(1, g_ScreenW - 50, g_ScreenH / 2);
    m_unk_5C.push_back(leftButton);
    m_unk_5C.push_back(rightButton);
    new QuickTapMinigame(leftButton, rightButton);

    m_rotateJoystick = new RotateJoystick();
    m_unk_5C.push_back(m_rotateJoystick);
    m_unk_5C.push_back(new MinigameArea());

    for (int i = 0; i < static_cast<int>(COUNT_OF(m_unk_798)); ++i) {
        char name[32] = { 0 };
        sprintf(name, "txt_mp_playername%d", i + 1);
        m_unk_798[i] = name;
    }

    m_unk_58C.SetVisible(true);
    m_unk_5B4.SetVisible(true);
    m_unk_768 = 0;
    m_unk_6C8.SetVisible(true);
    m_unk_6F0.SetVisible(true);
    m_unk_740.SetVisible(true);
    m_unk_718.SetVisible(false);

    m_unk_6C4 = 0;
    for (int i = 0; i < static_cast<int>(COUNT_OF(achievementsData)); ++i)
        m_unk_6AC.push_back(new FlashCharacter(achievementsData[i].m_character, false));

    m_unk_C8 = false;
    m_unk_CC = 0;
    m_unk_B58 = FlashCharacter("txt_fps_igm", false);
    m_unk_B92 = false;
    m_unk_B93 = false;
}

void HudState::HideAll()
{
    HideQuickHint();
    m_unk_DA = true;
    m_pickableNotifier.Enable(false);
    for (unsigned int i = 0; i < m_unk_5C.size(); ++i) {
        FlashEventableObject *button = m_unk_5C[i];
        if (button->m_unk_8 == BUTTON_PAUSE || button->m_unk_8 == BUTTON_TEXT_HINT) {
            m_unk_408.push_back(i);
        } else {
            if (button->m_unk_4 == FlashEventableObject::E_STATE_4)
                continue;
            button->SetVisible(false);
            m_unk_408.push_back(i);
        }
    }
    m_uiHint.HideAll();
    m_hudRadar.HideAll();
}

InGameMenuState::InGameMenuState()
    : MenuState("InGameMenuState")
{
    m_unk_90.push_back(1);
    m_unk_90.push_back(19);

    m_unk_5C.push_back(new FlashButton("btn_resume", BUTTON_RESUME, "txt_resume", 774, false, false));
    m_unk_5C.push_back(new FlashButton("btn_shop", BUTTON_SHOP, "txt_shop", 902, false, false));
    m_unk_5C.push_back(new FlashButton("btn_options", BUTTON_OPTIONS, "txt_options", 778, false, false));
    m_unk_5C.push_back(new FlashButton("btn_restart", BUTTON_RESTART, "txt_restart", 611, false, false));
    m_unk_5C.push_back(new FlashButton("btn_maimmenu_igm", BUTTON_MAIN_MENU, "txt_mainmenu_igm", 779, false, false));
}

IgmRestartMenu::IgmRestartMenu()
    : MenuState("IgmRestartMenu")
{
    m_unk_90.push_back(4);

    m_unk_5C.push_back(new FlashButton("btn_rescheck", BUTTON_RESTART_CHECKPOINT, "txt_rescheck", 612, true, false));
    m_unk_5C.push_back(new FlashButton("btn_reslevel", BUTTON_RESTART_LEVEL, "txt_reslevel", 47, true, false));
    m_unk_5C.push_back(new FlashButton("btn_igmback", BUTTON_BACK, "txt_back", 764, false, false));
}

IgmDebugMenu::IgmDebugMenu()
    : MenuState("IgmDebugMenu")
{
    m_unk_90.push_back(5);

    FlashEventableObject *button = new FlashSwitchButtonCopSt(false, BUTTON_DEBUG_FPS, "mc_fps_switchon", "mc_fps_switchoff", "fps_switch_bg", "txt_fps", 62, 63, false);
    m_unk_5C.push_back(button);
    button = new FlashSwitchButtonCopSt(false, BUTTON_DEBUG_NAVMESH, "mc_navmesh_switchon", "mc_navmesh_switchoff", "navmesh_switch_bg", "txt_navmesh", 60, 61, false);
    m_unk_5C.push_back(button);
    bool isCollisionShown = CLevel::s_bDebugCol;
    button = new FlashSwitchButtonCopSt(isCollisionShown, BUTTON_DEBUG_COLLISION, "mc_collision_switchon", "mc_collision_switchoff", "collision_switch_bg", "txt_collision", 64, 65, false);
    m_unk_5C.push_back(button);

    m_unk_5C.push_back(new FlashButton("btn_igmback", BUTTON_BACK, "txt_back", 764, false, false));
}

void HudState::SetLoadedInterfacePositions()
{
    std::vector<glitch::core::position2d<int> > positions = CLevel::GetLevel()->m_unk_324;
    std::vector<FlashEventableObject *> buttons = FlashManager::GetInstance()->m_unk_20C;
    if (buttons.size() != positions.size())
        return;
    for (int i = 0; i < positions.size(); ++i) {
        int x = positions[i].X;
        int y = positions[i].Y;
        if (x != 0 && y != 0) {
            int id = buttons[i]->m_unk_8;
            FlashManager::GetInstance()->SetCustomButtonPosition(x, y, id);
        }
    }
}

void IgmRestartMenu::GotFocus()
{
    MenuState::GotFocus();
    FlashManager *flash = FlashManager::GetInstance();
    flash->SetVisible("btn_rescheck", true, false);
    flash->SetVisible("btn_reslevel", true, false);
    flash->SetVisible("btn_igmback", true, false);
    flash->SetVisible("widgetIGM", true, false);
    flash->SetVisible("btn_shop", false, false);
    flash->SetVisible("btn_resume", false, false);
    flash->SetVisible("btn_options", false, false);
    flash->SetVisible("mc_objectivesbg", false, false);
    GetFlashEventManager()->SetHandler(this);
}

void IgmRestartMenu::LostFocus()
{
    MenuState::LostFocus();
    FlashManager::GetInstance()->SetVisible("widgetIGM", false, false);
    GetFlashEventManager()->RemoveAllObjects();
    GetFlashEventManager()->SetHandler(NULL);
}

void IgmDebugMenu::GotFocus()
{
    FlashManager *flash = FlashManager::GetInstance();
    MenuState::GotFocus();
    flash->SetVisible("widgetIGM", true, false);
    flash->SetVisible("mc_objectivesbg", true, false);
    flash->SetVisible("btn_restart", false, false);
    FlashManager::GetInstance()->SetVisible("btn_maimmenu_igm", false, false);
    flash->SetVisible("btn_armory", false, false);
    flash->SetVisible("btn_score", false, false);
    flash->SetVisible("btn_objective", false, false);
    flash->SetVisible("btn_shop", false, false);
    for (int i = 0; m_unk_5C.size() > i; ++i) {
        if (m_unk_5C[i]->m_unk_C == OBJECT_SWITCH)
            static_cast<FlashSwitchButtonCopSt *>(m_unk_5C[i])->PrepSwitcher();
    }
    GetFlashEventManager()->SetHandler(this);
}

void IgmDebugMenu::LostFocus()
{
    MenuState::LostFocus();

    FlashManager::GetInstance()->SetVisible("widgetIGM", false, false);
    FlashManager::GetInstance()->SetVisible("mc_objectivesbg", false, false);
    GetFlashEventManager()->RemoveAllObjects();
    GetFlashEventManager()->SetHandler(NULL);
}

void HudState::ReleaseSprintButton()
{
    FlashManager::GetInstance()->SetVisible("sprint_border", false, false);
}

void HudState::ShowQuickHint(const char *text)
{
    FlashManager::GetInstance()->SetText("txt_objective", text, true);
    FlashManager::GetInstance()->SetVisible("objective_anim", true, false);
    FlashManager::GetInstance()->GotoFrame("objective_anim", 0, true);
}

void HudState::ShowDialog(const char *text)
{
    FlashManager::GetInstance()->SetVisible("txt_bgspot_down", true, false);
    float scale = FlashManager::GetInstance()->m_unk_B8;
    if (Application::GetInstance()->m_unk_88 == LANGUAGE_JAPANESE || Application::GetInstance()->m_unk_88 == LANGUAGE_KOREAN || Application::GetInstance()->m_unk_88 == LANGUAGE_CHINESE) {
        m_unk_AE0.SetVisible(false);
        m_unk_AE0.SetText("", true);
        m_unk_B08.SetVisible(true);
        m_unk_B08.SetText(text, true);
        int textHeight = FlashManager::GetInstance()->GetTextHeight(SUBTITLES_ASIAN_FIELD);
        int x, y;
        m_unk_B08.GetPosition(x, y);
        m_unk_B08.SetPosition(x, static_cast<int>(g_ScreenH - static_cast<int>(textHeight * 2 / scale) - static_cast<int>(CLevel::consts.m_cinematicLineHeight / scale) + scale * -10.0f));
        if (text[0]) {
            m_unk_B08.GetPosition(x, y);
            glitch::core::recti backgroundBounds(0, 0, 0, 0);
            glitch::core::recti textBounds(0, 0, 0, 0);
            m_unk_B30.GetBounds(backgroundBounds);
            m_unk_B08.GetBounds(textBounds);
            m_unk_B30.SetPosition(g_ScreenW / 2, static_cast<int>(y + 50.0f / scale));
            m_unk_B30.SetVisible(true);
        }
    } else {
        m_unk_AE0.SetVisible(true);
        m_unk_AE0.SetText(text, true);
        m_unk_B08.SetVisible(false);
        m_unk_B08.SetText("", true);
        int textHeight = FlashManager::GetInstance()->GetTextHeight(szIGSubtitleCharName);
        int x, y;
        m_unk_AE0.GetPosition(x, y);
        m_unk_AE0.SetPosition(x, static_cast<int>(g_ScreenH - static_cast<int>(textHeight * 2 / scale) - static_cast<int>(CLevel::consts.m_cinematicLineHeight / scale) + scale * -10.0f));
    }
}

void HudState::HideDialog()
{
    FlashManager::GetInstance()->SetVisible("txt_bgspot_down", false, false);
    m_unk_AE0.SetVisible(false);
    m_unk_AE0.SetText("", true);
    m_unk_B08.SetVisible(false);
    m_unk_B08.SetText("", false);
    m_unk_B30.SetVisible(false);
}

void OnArmorEquipped(int armor)
{
    if (FlashManager::GetInstance()->GetHud()) {
        HudState *hud = static_cast<HudState *>(FlashManager::GetInstance()->GetHud());
        hud->m_unk_5DC = armor;
        hud->m_unk_5E0 = false;
    }
}

void OnCoinsEarned(int amount)
{
    if (FlashManager::GetInstance()->GetHud())
        static_cast<HudState *>(FlashManager::GetInstance()->GetHud())->OnCoinsEarned(amount);
}

void HudState::EnableSniperMode(bool enable)
{
    PlayerComponent *player = CLevel::GetLevel()->GetPlayerComponent();
    if (player->IsWatchingCinematic())
        return;

    bool isSprinting = player->IsSprinting();
    bool isZoomVisible = enable && !isSprinting;
    FlashManager::GetInstance()->SetButtonVisible(BUTTON_ZOOM_IN, isZoomVisible);
    FlashManager::GetInstance()->SetButtonVisible(BUTTON_ZOOM_OUT, false);
    if (!g_sceneManager->m_unk_1AB)
        FlashManager::GetInstance()->SetButtonVisible(BUTTON_SLOW_MOTION, !enable);
    if (!static_cast<HudState *>(FlashManager::GetInstance()->GetHud())->m_unk_B91)
        m_crosshairManager.ShowCrosshair(!enable);
    CLevel::GetLevel()->m_unk_71 = false;
    m_unk_770.SetVisible(false);

    if (CLevel::GetLevel()) {
        if ((CLevel::GetLevel()->m_weaponManager->NextWeaponIsSniper() && !CLevel::GetLevel()->m_weaponManager->CurrentWeaponIsSniper()) || (CLevel::GetLevel()->GetPlayerComponent()->IsSprinting() && CLevel::GetLevel()->m_weaponManager->CurrentWeaponIsSniper()))
            FlashManager::GetInstance()->SetButtonVisible(BUTTON_SLOW_MOTION, false);
    }
    m_unk_DB = enable;
}

void InGameMenuState::GotFocus()
{
    MenuState::GotFocus();
    FlashManager *flash = FlashManager::GetInstance();
    flash->SetVisible("mc_objectivesbg", true, false);
    flash->SetVisible("btn_igmback", false, false);
    flash->SetVisible("btn_armory", false, false);
    flash->SetVisible("btn_score", false, false);
    flash->SetVisible("btn_default", false, false);
    flash->SetVisible("btn_maimmenu", true, false);

    char text[1024];
    GXCharToChar(text, GetString(779), false);
    flash->SetText("txt_mainmenu_IGM", text, false);
    flash->SetVisible("txt_mainmenu_IGM", true, false);
    GXCharToChar(text, GetString(141), false);
    FlashManager::GetInstance()->SetText("txt_title_objective", text, false);
    FlashManager::GetInstance()->SetVisible("txt_title_objective", true, false);

    if (CLevel::GetLevel()->m_unk_5C != -1) {
        Application *application = Application::GetInstance();
        application->m_unk_44 = application->m_unk_4C;
        GXCharToChar(text, GetString(CLevel::GetLevel()->m_unk_5C), true);
        application = Application::GetInstance();
        application->m_unk_44 = application->m_unk_48;
        CLevel::GetLevel()->FormatMessage(CLevel::GetLevel()->m_unk_5C, text);
        FlashManager::GetInstance()->SetText("txt_objective", text, false);
        FlashManager::GetInstance()->SetVisible("txt_objective", true, false);
    } else {
        Application *application = Application::GetInstance();
        application->m_unk_44 = application->m_unk_48;
        const char *fileName = CLevel::GetLevel()->m_unk_6C.c_str();
        int messageId = GetLevelInfoSP(Application::GetInstance()->GetLevelIndexSP(fileName))->m_objectiveId;
        if (messageId >= 0) {
            GXCharToChar(text, GetString(messageId), true);
            FlashManager::GetInstance()->SetText("txt_objective", text, false);
            FlashManager::GetInstance()->SetVisible("txt_objective", true, false);
        } else {
            FlashManager::GetInstance()->SetVisible("txt_objective", false, false);
        }
    }

    GetFlashEventManager()->SetHandler(this);
    m_flashEventableObject = GetFlashEventManager()->GetObject(BUTTON_RESUME);
    GetFlashEventManager()->SetMenuBehavior(FlashEventManager::MENU_BEHAVIOR_1);
}

void InGameMenuState::LostFocus()
{
    FlashManager *flash = FlashManager::GetInstance();

    MenuState::LostFocus();
    flash->SetVisible("mc_objectivesbg", false, false);
    flash->SetVisible("btn_options", false, false);
    flash->SetVisible("btn_restart", false, false);
    flash->SetVisible("btn_shop", false, false);
    flash->SetVisible("btn_maimmenu_igm", false, false);
    flash->SetVisible("btn_resume", false, false);
    flash->SetVisible("btn_igmback", false, false);
    flash->SetVisible("txt_objective", false, false);

    FlashEventManager *eventManager = GetFlashEventManager();
    eventManager->RemoveAllObjects();
    GetFlashEventManager()->SetHandler(NULL);
}

void InGameMenuState::Update()
{
    MenuState::Update();
    FlashManager::GetInstance()->SetVisible("btn_mainmenu", true, false);
}

void ConfrimForActionMenuState::LostFocus()
{
    MenuState::LostFocus();
    FlashManager::GetInstance()->SetVisible("widgetIGM", false, false);
    FlashManager::GetInstance()->SetVisible("widgetMeassagebox", false, false);
    FlashManager::GetInstance()->SetVisible("txt_message", false, false);
    m_flashCharacter->SetVisible(true);
    m_unk_E0->SetVisible(false);
    m_unk_E4->SetVisible(false);
    m_unk_E8->SetVisible(false);
    m_unk_EC->SetVisible(false);
    GetFlashEventManager()->RemoveAllObjects();
    GetFlashEventManager()->SetHandler(NULL);
}

void OptionsMenu::LostFocus()
{
    MenuState::LostFocus();
    FlashManager::GetInstance()->SetVisible("widgetIGM", false, false);
    GetFlashEventManager()->RemoveAllObjects();
    GetFlashEventManager()->SetHandler(NULL);
}

void HudState::LostFocus()
{
    FlashManager::GetInstance()->SetVisible("btn_crane_up", false, false);
    FlashManager::GetInstance()->SetVisible("btn_crane_down", false, false);
    FlashManager::GetInstance()->SetVisible("btn_crane_left", false, false);
    FlashManager::GetInstance()->SetVisible("btn_crane_right", false, false);
    if (CLevel::GetLevel())
        CLevel::GetLevel()->SetRestarting(false);
    MenuState::LostFocus();
    m_unk_B80 = false;
    GetFlashEventManager()->RemoveAllObjects();
    GetFlashEventManager()->SetHandler(NULL);
}

void IgmCheatsMenu::LostFocus()
{
    MenuState::LostFocus();
    FlashManager::GetInstance()->SetVisible("widgetIGM", false, false);
    FlashManager::GetInstance()->SetVisible("mc_objectivesbg", false, false);
    FlashManager::GetInstance()->SetVisible("txt_nohud", false, false);
    GetFlashEventManager()->RemoveAllObjects();
    GetFlashEventManager()->SetHandler(NULL);
}

void IgmCheatsMenu::GotFocus()
{
    MenuState::GotFocus();

    FlashManager *fm = FlashManager::GetInstance();
    fm->SetVisible("widgetIGM", true, false);
    fm->SetVisible("mc_objectivesbg", true, false);
    fm->SetVisible("btn_restart", false, false);
    fm->SetVisible("btn_mainmenu", false, false);
    fm->SetVisible("btn_armory", false, false);
    fm->SetVisible("btn_score", false, false);
    fm->SetVisible("btn_objective", false, false);
    fm->SetVisible("btn_shop", false, false);

    int i = 0;
    while (m_unk_5C.size() > i) {
        if (m_unk_5C[i]->m_unk_C == 0xb) {
            static_cast<FlashSwitchButtonCopSt *>(m_unk_5C[i])->PrepSwitcher();
        }
        ++i;
    }

    GetFlashEventManager()->SetHandler(this);
}

void HudState::Show321(bool visible, const char *text)
{
    char countdown[64];
    if (visible) {
        if (text) {
            m_unk_A68.SetText(text, true);
        } else {
            GXCharToChar(countdown, GetString(166), false);
            m_unk_A68.SetText(countdown, true);
        }
        m_unk_A90.GotoFrame(1, true);
    }
    m_unk_A90.SetVisible(visible);
    m_unk_AB8.SetVisible(visible);
    m_unk_A68.SetVisible(visible);
}

HudState::~HudState()
{
    delete QuickTapMinigame::Singleton;
    m_rotateJoystick->UseGyroscope(false);
    EnableGyroscope(false);
    for (int i = 0; i < static_cast<int>(COUNT_OF(achievementsData)); ++i)
        delete m_unk_6AC[i];
    m_unk_6AC.clear();
}

void HudState::ShowUIHint(int hint, bool show)
{
    m_uiHint.ShowUIHint(hint, show);
}

void HudState::ShowHitIndicator(const glitch::core::vector3df &position)
{
    m_crosshairManager.ShowHitIndicator(position);
}

void HudState::PickNotify(int item, int amount)
{
    m_pickableNotifier.PickNotify(item, amount);
}

void HudState::AddRadarTarget(CGameObject *target)
{
    m_hudRadar.AddTarget(target);
}

void HudState::RemoveRadarTarget(CGameObject *target)
{
    m_hudRadar.RemoveTarget(target);
}

void HudState::ClearRadarTargets()
{
    m_hudRadar.ClearTargets();
}

void HudState::SetTargetObjective(glitch::core::vector3df position)
{
    m_hudRadar.SetObjective(position);
}

void HudState::AddNotification(int message, int parameter)
{
    m_mpNotifier.AddNotification(message, parameter);
}

void HudState::AddXPNotification(int amount, int reason)
{
    m_mpNotifier.AddXPNotification(amount, reason & 15);
}

void HudState::AddKillNotification(int killer, int victim, int weapon, bool isHeadshot)
{
    m_mpNotifier.AddKillNotification(killer, victim, weapon, isHeadshot);
}

void HudState::SetCrosshairPosition(int x, int y)
{
    m_crosshairManager.SetCrosshairPosition(x, y);
}

void HudState::SetCrosshairScale(float scale)
{
    m_crosshairManager.SetCrosshairScale(scale);
}

void HudState::SetCrosshairColorTransform(unsigned int multiply, unsigned int add)
{
    m_crosshairManager.SetCrosshairColorTransform(multiply, add);
}

void HudState::SetCrosshairType(CrosshairManager::ECrosshairType type)
{
    m_crosshairManager.SetCrosshairType(type);
}

void HudState::OnCoinsEarned(int amount)
{
    m_unk_768 = 3000;
    m_unk_76C += amount;

    char text[32];
    FormatNumber(text, m_unk_76C, 31, true);
    m_unk_6F0.SetText(text, false);
    m_unk_718.SetVisible(true);
    m_unk_718.GotoFrame("fade_in", true);
}

bool HudState::Notify(const MenuWidget *widget, int id)
{
    return MenuState::Notify(widget, id);
}

void HudState::HandleRotateScreenEvent(const SEventInfo &event)
{
    if (CLevel::GetLevel()->m_gameCamera->GetCameraState() != 3) {
        if (event.m_unk_8) {
            m_rotateJoystick->AttachMoveEvent(event.m_unk_4, event.m_unk_10, event.m_unk_14);
            CLevel::GetLevel()->m_pickupManager.OnScreenPress(event.m_unk_10, event.m_unk_14);
        }

        if (event.m_unk_C == 1) {
            m_rotateJoystick->AttachMoveEvent(event.m_unk_4, event.m_unk_18, event.m_unk_1C);
        }

        if (event.m_unk_C == 2) {
            m_rotateJoystick->DettachMoveEvent(event.m_unk_4);
            CLevel::GetLevel()->m_pickupManager.OnScreenRelease(event.m_unk_18, event.m_unk_1C);
        }
    }
}

void HudState::ShowCrosshair(bool show)
{
    m_crosshairManager.ShowCrosshair(show);
}

void HudState::ShowConnectivityProblem(bool show)
{
    FlashCharacter *problem = &m_unk_474;
    problem->SetVisible(show);
    if (show) {
        problem->GotoFrame(1, true);
    }
}

void HudState::ShowWaitingText(bool show, bool hideInstantly)
{
    if (show) {
        if (!m_unk_C8) {
            char text[1024];
            GXCharToChar(text, GetString(167), false);
            m_unk_9F0.SetText(text, true);
            m_unk_A18.SetVisible(true);
            m_unk_A40.SetVisible(true);
            m_unk_9F0.SetVisible(true);
            m_unk_A18.GotoFrame(1, true);
            m_unk_C8 = true;
        }
    } else {
        if (hideInstantly) {
            m_unk_A18.SetVisible(false);
            m_unk_9F0.SetVisible(false);
            m_unk_A40.SetVisible(false);
        } else if (m_unk_C8) {
            m_unk_A18.GotoFrame(32, true);
        }
        m_unk_C8 = false;
    }
}

void HudState::HideHudViaCheat(bool hide)
{
    int alpha = hide ? 0 : 100;
    FlashManager *flash = FlashManager::GetInstance();
    flash->SetAlpha("btn_primary", alpha);
    flash->SetAlpha("primary_icon", alpha);
    flash->SetAlpha("btn_primary_bg", alpha);
    flash->SetAlpha("btn_stand", alpha);
    flash->SetAlpha("btn_crouch", alpha);
    flash->SetAlpha("txt_bgspot", alpha);
    flash->SetAlpha("txt_hint", alpha);
    flash->SetAlpha("txt_warning", alpha);
    flash->SetAlpha("btn_hand", alpha);
    flash->SetAlpha("btn_melee", alpha);
    flash->SetAlpha("btn_zoomin", alpha);
    flash->SetAlpha("btn_zoomout", alpha);
    flash->SetAlpha("btn_sprint", alpha);
    flash->SetAlpha("btn_sprint_hitzone", alpha);
    flash->SetAlpha("btn_weapon_bg", alpha);
    flash->SetAlpha("btn_ak47", alpha);
    flash->SetAlpha("btn_armsel", alpha);
    flash->SetAlpha("btn_benelli", alpha);
    flash->SetAlpha("btn_beretta", alpha);
    flash->SetAlpha("btn_beretta_akimbo", alpha);
    flash->SetAlpha("btn_g36", alpha);
    flash->SetAlpha("btn_aksu47", alpha);
    flash->SetAlpha("btn_deagle_akimbo", alpha);
    flash->SetAlpha("btn_steyr", alpha);
    flash->SetAlpha("btn_deagle", alpha);
    flash->SetAlpha("btn_m4a1", alpha);
    flash->SetAlpha("btn_mp5k", alpha);
    flash->SetAlpha("btn_mp5k_akimbo", alpha);
    flash->SetAlpha("btn_mp5sd", alpha);
    flash->SetAlpha("btn_mp7", alpha);
    flash->SetAlpha("btn_usp", alpha);
    flash->SetAlpha("btn_usp_akimbo", alpha);
    flash->SetAlpha("btn_remington", alpha);
    flash->SetAlpha("btn_rpg", alpha);
    flash->SetAlpha("btn_taurus", alpha);
    flash->SetAlpha("btn_sniper", alpha);
    flash->SetAlpha("btn_steyr", alpha);
    flash->SetAlpha("btn_steyr_akimbo", alpha);
    flash->SetAlpha("btn_taurus_akimbo", alpha);
    flash->SetAlpha("arrows", alpha);
    flash->SetAlpha("pickup1", alpha);
    flash->SetAlpha("btn_igm", alpha);
    flash->SetAlpha("btn_jumpicon", alpha);
    flash->SetAlpha("btn_jump", alpha);
    flash->SetAlpha("btn_slomo", alpha);
    flash->SetAlpha("slomo_icon", alpha);
    flash->SetAlpha("arrowsslomo", alpha);
    flash->SetAlpha("slomo_filled", alpha);
    flash->SetAlpha("slomo_anim_fill", alpha);
    flash->SetAlpha("btn_skip", alpha);
    flash->SetAlpha("sprint_border", alpha);
    flash->SetAlpha("objective_dot", alpha);
    flash->SetAlpha("objective_left", alpha);
    flash->SetAlpha("objective_right", alpha);
    flash->SetAlpha("ammo_txt", alpha);
    flash->SetAlpha("txt_dialogue", alpha);
    flash->SetAlpha("hint_pad", alpha);
    flash->SetAlpha("hint_arrows1", alpha);
    flash->SetAlpha("hint_crouch", alpha);
    flash->SetAlpha("hint_look", alpha);
    flash->SetAlpha("hint_text", alpha);
    flash->SetAlpha("hint_sprint", alpha);
    flash->SetAlpha("hint_reload", alpha);
    flash->SetAlpha("hint_primary", alpha);
    flash->SetAlpha("hint_slomo", alpha);
    flash->SetAlpha("hint_slomo_drag", alpha);
    flash->SetAlpha("hint_arrows2", alpha);
    if (CLevel::GetLevel())
        CLevel::GetLevel()->s_bHideInterface = hide;
    m_unk_E4 = hide;
}

void HudState::UpdateHideCheckpoint(int milliseconds)
{
    if (m_unk_CC > 0) {
        m_unk_CC -= milliseconds;
        if (m_unk_CC < 0) {
            m_unk_9A0.SetVisible(false);
            m_unk_978.SetVisible(false);
            m_unk_9C8.SetVisible(false);
            m_unk_CC = 0;
        }
    }
}

void ConfrimForActionMenuState::SetConfirmActionType(int type)
{
    m_unk_C4 = type;
    m_unk_E0->SetVisible(false);
    m_unk_E4->SetVisible(false);
    m_unk_E8->SetVisible(false);
    m_unk_EC->SetVisible(false);

    if ((type >= 7 && type <= 12) ||
        type == 14 ||
        type == 21 || type == 22 || type == 23 || type == 24 ||
        type == 16 || type == 17 || type == 19 || type == 20 || type == 25) {
        m_unk_E8->SetVisible(true);
    } else if (type == 6) {
        m_unk_E8->SetVisible(false);
        m_unk_E0->SetVisible(false);
        m_unk_E4->SetVisible(false);
    } else if (type == 15) {
        FocusButton(0);
        m_unk_E0->SetVisible(true);
        m_unk_E4->SetVisible(true);
        m_unk_EC->SetVisible(true);
    } else {
        FocusButton(0);
        m_unk_E0->SetVisible(true);
        m_unk_E4->SetVisible(true);
    }
}

void HudState::HideQuickHint()
{
    FlashManager::GetInstance()->SetVisible("objective_anim", false, false);
    FlashManager::GetInstance()->SetText("txt_objective", "", true);
}

void ConcatenateArmorLostMessage(std::string &message, char *textA, char *textB)
{
    if (Application::GetInstance()->m_unk_88 != 5) {
        message.assign(textB);
        message.append("\n");
        message.append(textA);
    } else {
        message.assign(textA);
        message.append("\n");
        message.append(textB);
    }
}

InGameMenuState::~InGameMenuState()
{
}

OptionsMenu::~OptionsMenu()
{
}

IgmRestartMenu::~IgmRestartMenu()
{
}

IgmDebugMenu::~IgmDebugMenu()
{
}

IgmCheatsMenu::~IgmCheatsMenu()
{
}

void ConfrimForActionMenuState::Update()
{
    MenuState::Update();
}

void OptionsMenu::Update()
{
    MenuState::Update();
}

void IgmRestartMenu::Update()
{
    MenuState::Update();
}

void IgmDebugMenu::Update()
{
    MenuState::Update();
}

void IgmCheatsMenu::Update()
{
    MenuState::Update();
}

void ConfrimForActionMenuState::FocusRightControl()
{
    MenuState::FocusLowerControl();
}

void ConfrimForActionMenuState::FocusLeftControl()
{
    MenuState::FocusUpperControl();
}

void ConfrimForActionMenuState::SetAddFriendName(const std::string &name)
{
    m_unk_C8 = name;
}

bool IgmCheatsMenu::Notify(const MenuWidget *menuWidget, int value)
{
    return 0;
}

bool IgmDebugMenu::Notify(const MenuWidget *widget, int value)
{
    return false;
}

bool IgmRestartMenu::Notify(const MenuWidget *menuWidget, int value)
{
    return 0;
}

bool OptionsMenu::Notify(const MenuWidget *, int)
{
    return false;
}

void ConfrimForActionMenuState::FocusLowerControl()
{
}

void ConfrimForActionMenuState::FocusUpperControl()
{
}

void ConfrimForActionMenuState::LevelsGained(int value, int value2, bool enabled)
{
    m_unk_D4 = value;
    m_unk_D8 = value2;
    m_unk_DC = enabled;
}

void ConfrimForActionMenuState::SetWantedCashPackageId(int value)
{
    m_unk_CC = -1;
    m_unk_D0 = value;
}

void ConfrimForActionMenuState::SetWantedItemId(int value)
{
    m_unk_CC = value;
    m_unk_D0 = -1;
}

bool ConfrimForActionMenuState::Notify(const MenuWidget *menuWidget, int value)
{
    return 0;
}

bool InGameMenuState::Notify(const MenuWidget *, int)
{
    return false;
}

void HudState::HandleMouseMoveEvent(const SEventInfo &)
{
}

void HudState::HandleKeyboardEvent(EvKeyboard *)
{
}

FlashEventableObject *HudState::GetButton(int id)
{
    return FindById(m_unk_5C, id);
}

void HudState::ForceHideCrosshair(bool hide)
{
    m_unk_B91 = hide;
}

HudRadar *HudState::GetRadar()
{
    return &m_hudRadar;
}

bool HudState::IsCrouching() const
{
    return m_isCrouching;
}

}
