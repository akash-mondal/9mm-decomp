#include "glitch/ps/PSConstants.h"
// Menus/SummaryScreen.cpp
// The screen after a mission or a multiplayer match: statistics that count up, and the new achievements.
#include "Menus/SummaryScreen.h"
#include "Menus/ConfrimForActionMenuState.h"
#include "Menus/HudState.h"
#include "game/Application.h"
#include "game/CGameProgress.h"
#include "game/CGameSettings.h"
#include "game/CLevel.h"
#include "game/CStrings.h"
#include "game/FlashButton.h"
#include "game/FlashCharacter.h"
#include "game/FlashEventManager.h"
#include "game/FlashManager.h"
#include "game/VoxSoundManager.h"
#include "glitch/core/vector3d.h"
#include "glitch/video/SColorf.h"
#include <cstdio>
#include <cstring>

extern "C" bool MP_IsWLanEnabled();
void FLASH_DBG(int, char *, ...);
void FormatNumber(char *, int, int, bool);
void GXCharToChar(char *, const char *, bool);

namespace {

struct SummaryItem
{
    const char *name;
    int titleId;
    int descriptionId;
};

SummaryItem achievementsData[] = {
    {"achievement_usehead_sum", 1070, 1071},
    {"achievement_headhunter_sum", 1072, 1073},
    {"achievement_sharpshooter_sum", 1074, 1075},
    {"achievement_lead_sum", 1076, 1077},
    {"achievement_quickdeath_sum", 1078, 1079},
    {"achievement_sonic_sum", 1080, 1081},
    {"achievement_vandalism_sum", 1082, 1083},
    {"achievement_akimbo_sum", 1084, 1085},
    {"achievement_turf_sum", 1086, 1087},
    {"achievement_survivor_sum", 1088, 1089},
    {"achievement_tough_sum", 1090, 1091},
    {"achievement_badcop_sum", 1092, 1093},
    {"achievement_locknload_sum", 1094, 1095},
    {"achievement_bling_sum", 1096, 1097},
    {"achievement_mailman_sum", 1098, 1099},
    {"achievement_loco_sum", 1100, 1101},
    {"achievement_noescape_sum", 1102, 1103},
    {"achievement_vigelante_sum", 1104, 1105},
    {"achievement_familyguy_sum", 1106, 1107},
    {"achievement_hardtarget_sum", 1108, 1109},
    {"achievement_devil_sum", 1110, 1111},
    {"achievement_recruit_sum", 1112, 1113},
    {"achievement_trigger_sum", 1114, 1115},
    {"achievement_serialkiller_sum", 1116, 1117},
    {"achievement_gangwars_sum", 1118, 1119},
    {"achievement_urbanchaos_sum", 1120, 1121},
    {"achievement_streetblood_sum", 1122, 1123},
    {"achievement_relentless_sum", 1124, 1125},
    {"achievement_lucky_sum", 1126, 1127},
    {"achievement_curious_sum", 1128, 1129},
    {"achievement_excited_sum", 1130, 1131},
    {"achievement_persistent_sum", 1132, 1133},
    {"achievement_addict_sum", 1134, 1135},
    {"achievement_taste_sum", 1136, 1137},
    {"achievement_underdog_sum", 1138, 1139},
    {"achievement_topdog_sum", 1140, 1141},
    {"achievement_lord_sum", 1142, 1143},
    {"achievement_marksman_sum", 1144, 1145},
    {NULL, 0, 0},
    {NULL, 0, 0},
};

SummaryItem achievementAnchors[] = {
    {"anchor1", 0, 0},
    {"anchor2", 0, 0},
    {"anchor3", 0, 0},
    {"anchor4", 0, 0},
};

const char *COUNTER_UP_SOUND = "sfx_debrief_counter_up";
const char *STAT_CONFIRM_SOUND = "sfx_debrief_stat_confirm";

char percentStr[4];

enum
{
    ACHIEVEMENT_COUNT = 38,
    ANCHOR_COUNT = 4,
    ACHIEVEMENTS_PER_PAGE = 4,

    EVENT_NONE = 0,
    EVENT_CLICK = 2,

    BUTTON_LEFT = 362,
    BUTTON_RIGHT = 363,
    BUTTON_CONTINUE = 364,
    BUTTON_FIRST_ACHIEVEMENT = 366,

    LANGUAGE_FRENCH = 1,
    LANGUAGE_SMALL_LABEL = 9,

    SHUFFLE_TIME = 1000,
    MULTIPLAYER_TIME = 10000,
    MAX_NUMBER = 255
};

// Indices into the statistics of a level.
enum
{
    STAT_KILLS,
    STAT_HITS,
    STAT_BULLETS,
    STAT_SHOTS,
    STAT_DEATHS,
    STAT_HEADSHOTS,
    STAT_BULLET_TIME,
    STAT_COINS
};

// The rows, in the order in which they count up.
enum
{
    ROW_KILLS,
    ROW_ACCURACY,
    ROW_BULLETS,
    ROW_HEADSHOTS,
    ROW_BULLET_TIME,
    ROW_COINS,
    ROW_COUNT
};

const char *GetString(int id)
{
    CStrings *strings = Application::GetInstance()->m_unk_44;
    return strings->m_unk_0 + strings->m_unk_4[id];
}

}

static FlashEventManager *GetFlashEventManager()
{
    return FlashManager::GetInstance()->GetEvManager();
}

namespace Menus {

bool SummaryScreen::s_bIsSingleplayerGame;
bool SummaryScreen::s_bIsOnlineGame[3];
int SummaryScreen::s_nMultiplayerLevel;

void MakeMultiplayerSummary(int level, bool online)
{
    SummaryScreen::s_bIsSingleplayerGame = false;
    SummaryScreen::s_bIsOnlineGame[0] = online;
    SummaryScreen::s_nMultiplayerLevel = level;
}

void MakeSingleplayerSummary()
{
    SummaryScreen::s_bIsSingleplayerGame = true;
}

SummaryScreen::SummaryScreen()
    : MenuState("IgmSummaryScreen")
    , m_unk_D0(0)
    , m_unk_D4(0)
    , m_unk_DD(false)
    , m_unk_E0(NULL)
    , m_unk_E4("txt_levelcompleted", false)
    , m_unk_10C("txt_summary_levelname", false)
    , m_unk_134("txt_summary_kills", false)
    , m_unk_15C("txt_summary_kills_num", false)
    , m_unk_184("txt_summary_accuracy", false)
    , m_unk_1AC("txt_summary_accuracy_num", false)
    , m_unk_1D4("txt_summary_bullets", false)
    , m_unk_1FC("txt_summary_bullets_num", false)
    , m_unk_224("txt_summary_headshots", false)
    , m_unk_24C("txt_summary_headshots_num", false)
    , m_unk_274("txt_summary_bullettime", false)
    , m_unk_29C("txt_summary_bullettime_num", false)
    , m_unk_2C4("txt_summary_coinsearned", false)
    , m_unk_2EC("txt_summary_coinsearned_num", false)
    , m_unk_314("coins_summary", false)
    , m_unk_33C("txt_summary_achievements", false)
    , m_unk_364("txt_achievement_name_summary", false)
    , m_unk_38C("txt_achievement_description_summary", false)
    , m_unk_3C0(1)
    , m_unk_3C4(1)
    , m_unk_3C8(-1)
{
    s_bIsSingleplayerGame = true;
    m_unk_90.push_back(30);

    m_unk_3B4 = new FlashButton("btn_arrow_summary_l", BUTTON_LEFT, NULL, -1, false, false);
    m_unk_3B8 = new FlashButton("btn_arrow_summary_r", BUTTON_RIGHT, NULL, -1, false, false);
    m_unk_3BC = new FlashButton("btn_continue_summary", BUTTON_CONTINUE, "txt_continue_summary_igm", 796, true, false);
    m_unk_5C.push_back(m_unk_3BC);
    m_unk_5C.push_back(m_unk_3B4);
    m_unk_5C.push_back(m_unk_3B8);

    for (int i = 0; i < ACHIEVEMENT_COUNT; ++i)
    {
        FlashButton *button = new FlashButton(achievementsData[i].name, BUTTON_FIRST_ACHIEVEMENT + i, NULL, -1, false, false);
        m_unk_3D8.push_back(button);
        m_unk_5C.push_back(button);
    }

    for (int i = 0; i < ANCHOR_COUNT; ++i)
    {
        FlashCharacter *anchor = new FlashCharacter(achievementAnchors[i].name, false);
        m_unk_3E4.push_back(anchor);
    }

    m_unk_3F0 = FlashCharacter("loadings_bgs", false);
    m_unk_420 = new FlashCharacter("achievement_glow", false);
}

SummaryScreen::~SummaryScreen()
{
    for (int i = 0; i < ANCHOR_COUNT; ++i)
    {
        if (m_unk_3E4[i] != NULL)
            delete m_unk_3E4[i];
    }
}

void SummaryScreen::GotFocus()
{
    MenuState::GotFocus();
    FlashManager *flash = FlashManager::GetInstance();
    CGameSettings::GetInstance()->m_unk_F = true;
    VoxSoundManager::GetInstance()->StopAllSounds(100);
    VoxSoundManager::GetInstance()->Play("m_debriefing", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);

    flash->SetVisible("widgetIGM", false, false);
    FlashManager::GetInstance()->SetVisible("btn_resume", false, false);
    FlashManager::GetInstance()->SetVisible("btn_shop", false, false);
    FlashManager::GetInstance()->SetVisible("btn_options", false, false);
    FlashManager::GetInstance()->SetVisible("btn_igmback", false, false);

    m_unk_D8 = s_bIsSingleplayerGame ? 3000 : 1000;
    m_unk_D0 = 0;
    m_unk_D4 = 0;
    m_unk_DD = false;
    m_unk_E0 = CGameProgress::GetInstance()->m_trophyManager.GetLevelStatistics();

    m_unk_DC = m_unk_E0[STAT_KILLS] == 0 && m_unk_E0[STAT_BULLETS] == 0 && m_unk_E0[STAT_HITS] == 0
        && m_unk_E0[STAT_COINS] == 0 && m_unk_E0[STAT_HEADSHOTS] == 0;
    if (s_bIsSingleplayerGame)
        m_unk_DC = m_unk_DC && m_unk_E0[STAT_BULLET_TIME] == 0;
    else
        m_unk_DC = m_unk_DC && m_unk_E0[STAT_DEATHS] == 0;
    m_unk_DC = !m_unk_DC;

    m_unk_C8 = s_bIsSingleplayerGame ? 1000 : 0;
    glitch::video::SColorf black;
    black.set(1.0f, 0.0f, 0.0f, 0.0f);
    CLevel::GetLevel()->StartAlphaFadeing(black, m_unk_C8);
    m_unk_C4 = 0;
    m_unk_CC = false;

    char text[256];
    if (s_bIsSingleplayerGame)
        GXCharToChar(text, GetString(1146), false);
    else
        GXCharToChar(text, GetString(557), false);
    m_unk_E4.SetText(text, true);
    m_unk_E4.SetVisible(true);

    if (Application::GetInstance()->m_unk_88 == LANGUAGE_FRENCH)
        strcpy(percentStr, " %");
    else
        strcpy(percentStr, "%");

    if (s_bIsSingleplayerGame)
    {
        GXCharToChar(text, GetString(CGameProgress::GetInstance()->m_unk_0 + 23), false);
    }
    else
    {
        int levelName = 0;
        switch (s_nMultiplayerLevel)
        {
        case 0:
            levelName = 38;
            break;
        case 1:
            levelName = 37;
            break;
        case 2:
            levelName = 39;
            break;
        case 3:
            levelName = 40;
            break;
        case 4:
            levelName = 38;
            break;
        }
        GXCharToChar(text, GetString(levelName), false);
    }
    m_unk_10C.SetText(text, true);
    m_unk_10C.SetVisible(true);

    GXCharToChar(text, GetString(1147), false);
    m_unk_134.SetText(text, true);
    m_unk_134.SetVisible(true);
    FormatNumber(text, 0, MAX_NUMBER, true);
    m_unk_15C.SetText(text, true);
    m_unk_15C.SetVisible(true);

    GXCharToChar(text, GetString(1148), false);
    m_unk_184.SetText(text, true);
    m_unk_184.SetVisible(true);
    FormatNumber(text, 100, MAX_NUMBER, true);
    strcat(text, percentStr);
    m_unk_1AC.SetText(text, true);
    m_unk_1AC.SetVisible(true);

    GXCharToChar(text, GetString(1149), false);
    m_unk_1D4.SetText(text, true);
    m_unk_1D4.SetVisible(true);
    FormatNumber(text, 0, MAX_NUMBER, true);
    m_unk_1FC.SetText(text, true);
    m_unk_1FC.SetVisible(true);

    GXCharToChar(text, GetString(1150), false);
    m_unk_224.SetText(text, true);
    m_unk_224.SetVisible(true);
    FormatNumber(text, 0, MAX_NUMBER, true);
    m_unk_24C.SetText(text, true);
    m_unk_24C.SetVisible(true);

    if (s_bIsSingleplayerGame)
    {
        GXCharToChar(text, GetString(1151), false);
        m_unk_274.SetText(text, false, Application::GetInstance()->m_unk_88 == LANGUAGE_SMALL_LABEL);
        m_unk_274.SetVisible(true);

        char seconds[4];
        FormatNumber(text, 0, MAX_NUMBER, true);
        FormatNumber(seconds, 0, 3, true);
        strcat(text, ":");
        strcat(text, "0");
        strcat(text, seconds);
        m_unk_29C.SetText(text, true);
        m_unk_29C.SetVisible(true);
    }
    else
    {
        GXCharToChar(text, GetString(1287), false);
        m_unk_274.SetText(text, true);
        m_unk_274.SetVisible(true);
        FormatNumber(text, 0, MAX_NUMBER, true);
        m_unk_29C.SetText(text, true);
        m_unk_29C.SetVisible(true);
    }

    GXCharToChar(text, GetString(1265), false);
    m_unk_2C4.SetText(text, true);
    m_unk_2C4.SetVisible(true);
    FormatNumber(text, 0, MAX_NUMBER, true);
    m_unk_2EC.SetText(text, true);
    m_unk_2EC.SetVisible(true);

    int width;
    float scale = FlashManager::GetInstance()->m_unk_B4;
    width = FlashManager::GetInstance()->GetTextWidth(m_unk_2EC.GetName());
    int x = 0;
    int y = 0;
    m_unk_2EC.GetPosition(x, y);
    int iconX = 0;
    int iconY = 0;
    m_unk_314.GetPosition(iconX, iconY);
    m_unk_314.SetPosition(x + (int)(16.0f / scale) + (int)(width * 2 / scale), iconY);
    m_unk_314.SetVisible(true);

    GXCharToChar(text, GetString(1152), false);
    m_unk_33C.SetText(text, true);
    m_unk_33C.SetVisible(true);

    m_unk_3CC = CGameProgress::GetInstance()->m_trophyManager.GetAchievementsThisLevel();
    int count = m_unk_3CC.size();
    m_unk_3C0 = 1;
    m_unk_3C4 = (count - 1) / ACHIEVEMENTS_PER_PAGE + 1;
    if (m_unk_3C4 > 1)
    {
        m_unk_3B4->SetVisible(true);
        m_unk_3B8->SetVisible(true);
    }
    else
    {
        m_unk_3B4->SetVisible(false);
        m_unk_3B8->SetVisible(false);
    }
    m_unk_364.SetVisible(true);
    m_unk_38C.SetVisible(true);
    ShowAchievements();

    GetFlashEventManager()->SetMenuBehavior(static_cast<FlashEventManager::MenuBehavior>(1));
    GetFlashEventManager()->SetHandler(this);
    m_unk_3F0.SetVisible(true);
    m_unk_3F0.SetAlpha(0.0f);

    m_flashEventableObject = NULL;
    m_unk_B0 = -1;
    m_unk_41C = 0;
    m_unk_418 = 0;
    FocusAchievement(0);
    Application::GetInstance()->m_unk_99 = false;
}

void SummaryScreen::LostFocus()
{
    MenuState::LostFocus();
    GetFlashEventManager()->RemoveAllObjects();
    GetFlashEventManager()->SetHandler(NULL);
    m_unk_3F0.SetVisible(false);
    CGameSettings::GetInstance()->m_unk_F = false;
    Application::GetInstance()->m_unk_99 = true;
}

void SummaryScreen::Update()
{
    MenuState::Update();
    int elapsed = Application::GetInstance()->m_unk_74;
    m_unk_C4 += elapsed;

    if (!m_unk_CC && m_unk_C4 > m_unk_C8)
    {
        FlashManager::GetInstance()->SetVisible("widgetIGM", true, false);
        m_unk_CC = true;
    }
    if (m_unk_C4 > m_unk_C8 && m_unk_C4 < m_unk_D8)
        m_unk_3F0.SetAlpha((float)(m_unk_C4 - m_unk_C8) / (float)(m_unk_D8 - m_unk_C8));

    if (m_unk_CC && m_unk_C4 > m_unk_D8 && m_unk_D0 < ROW_COUNT)
    {
        if (m_unk_DC && !VoxSoundManager::GetInstance()->IsPlaying(COUNTER_UP_SOUND))
        {
            VoxSoundManager::GetInstance()->Play(COUNTER_UP_SOUND, glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
            m_unk_DD = true;
        }

        FLASH_DBG(8, "currentShuffleTime=%i,    dt=%i", m_unk_D4, elapsed);
        m_unk_D4 += elapsed;
        int width;
        bool rowDone = false;
        if (m_unk_D4 >= SHUFFLE_TIME)
        {
            m_unk_D4 = SHUFFLE_TIME;
            VoxSoundManager::GetInstance()->Play(STAT_CONFIRM_SOUND, glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
            rowDone = true;
        }

        float progress = m_unk_D4 / 1000.0f;
        char text[256];
        switch (m_unk_D0)
        {
        case ROW_KILLS:
            if (m_unk_E0[STAT_KILLS] == 0)
            {
                rowDone = true;
                break;
            }
            FormatNumber(text, (int)(m_unk_E0[STAT_KILLS] * progress), MAX_NUMBER, true);
            m_unk_15C.SetText(text, true);
            m_unk_15C.SetVisible(true);
            break;

        case ROW_ACCURACY:
        {
            int accuracy = m_unk_E0[STAT_SHOTS] == 0 ? 0
                : (int)((float)m_unk_E0[STAT_HITS] / (float)m_unk_E0[STAT_SHOTS] * 100.0f);
            FormatNumber(text, (int)(100.0f - (100 - accuracy) * progress), MAX_NUMBER, true);
            strcat(text, percentStr);
            m_unk_1AC.SetText(text, true);
            m_unk_1AC.SetVisible(true);
            break;
        }

        case ROW_BULLETS:
            if (m_unk_E0[STAT_BULLETS] == 0)
            {
                rowDone = true;
                break;
            }
            FormatNumber(text, (int)(m_unk_E0[STAT_BULLETS] * progress), MAX_NUMBER, true);
            m_unk_1FC.SetText(text, true);
            m_unk_1FC.SetVisible(true);
            break;

        case ROW_HEADSHOTS:
            if (m_unk_E0[STAT_HEADSHOTS] == 0)
            {
                rowDone = true;
                break;
            }
            FormatNumber(text, (int)(m_unk_E0[STAT_HEADSHOTS] * progress), MAX_NUMBER, true);
            m_unk_24C.SetText(text, true);
            m_unk_24C.SetVisible(true);
            break;

        case ROW_BULLET_TIME:
            if (s_bIsSingleplayerGame)
            {
                if (m_unk_E0[STAT_BULLET_TIME] == 0)
                {
                    rowDone = true;
                    break;
                }
                int total = (int)(m_unk_E0[STAT_BULLET_TIME] * progress / 1000.0f);
                int minutes = total / 60;
                int seconds = total % 60;
                char secondsText[4];
                FormatNumber(text, minutes, MAX_NUMBER, true);
                FormatNumber(secondsText, seconds, 3, true);
                strcat(text, ":");
                if (seconds < 10)
                    strcat(text, "0");
                strcat(text, secondsText);
                m_unk_29C.SetText(text, true);
                m_unk_29C.SetVisible(true);
            }
            else
            {
                if (m_unk_E0[STAT_DEATHS] == 0)
                {
                    rowDone = true;
                    break;
                }
                FormatNumber(text, (int)(m_unk_E0[STAT_DEATHS] * progress), MAX_NUMBER, true);
                m_unk_29C.SetText(text, true);
                m_unk_29C.SetVisible(true);
            }
            break;

        case ROW_COINS:
        {
            if (m_unk_E0[STAT_COINS] == 0)
            {
                rowDone = true;
                break;
            }
            FormatNumber(text, (int)(m_unk_E0[STAT_COINS] * progress), MAX_NUMBER, true);
            m_unk_2EC.SetText(text, true);
            m_unk_2EC.SetVisible(true);

            float scale = FlashManager::GetInstance()->m_unk_B4;
            width = FlashManager::GetInstance()->GetTextWidth(m_unk_2EC.GetName());
            int x = 0;
            int y = 0;
            m_unk_2EC.GetPosition(x, y);
            int iconX = 0;
            int iconY = 0;
            m_unk_314.GetPosition(iconX, iconY);
            m_unk_314.SetPosition(x + (int)(16.0f / scale) + (int)(width * 2 / scale), iconY);
            break;
        }
        }

        if (rowDone)
        {
            ++m_unk_D0;
            m_unk_D4 = 0;
        }
    }

    if (m_unk_D0 >= ROW_COUNT)
        VoxSoundManager::GetInstance()->Stop(COUNTER_UP_SOUND, 0);

    if (m_unk_C4 > MULTIPLAYER_TIME && !s_bIsSingleplayerGame && s_bIsOnlineGame[0])
        CLevel::GetLevel()->QuitToMainMenu(false);
}

void SummaryScreen::HandleEvent(const SEventInfo &event)
{
    if (m_eventInfo.m_unk_4 == 0 && event.m_unk_C == EVENT_CLICK)
        m_eventInfo = event;
    m_eventInfo.m_unk_4 = 0;

    if (event.m_unk_C == EVENT_NONE)
        return;
    if (event.m_unk_C != EVENT_CLICK)
        return;

    if (event.m_unk_20 == BUTTON_LEFT)
    {
        FLASH_DBG(8, "SUMMARY_LEFT");
        VoxSoundManager::GetInstance()->Play("sfx_dealer_int_wrong_answer", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        ChangePage(-1);
        if (m_unk_3C0 == m_unk_3C4)
        {
            m_unk_41C = m_unk_3CC.size() - 1;
            m_unk_418 = m_unk_41C & 3;
        }
        else
        {
            m_unk_41C = m_unk_3C0 * ACHIEVEMENTS_PER_PAGE - 1;
            m_unk_418 = 3;
        }
        FocusAchievement(m_unk_41C);
    }
    else if (event.m_unk_20 == BUTTON_RIGHT)
    {
        FLASH_DBG(8, "SUMMARY_RIGHT");
        VoxSoundManager::GetInstance()->Play("sfx_dealer_int_wrong_answer", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        ChangePage(1);
        m_unk_41C = (m_unk_3C0 - 1) * ACHIEVEMENTS_PER_PAGE;
        m_unk_418 = 0;
        FocusAchievement(m_unk_41C);
    }
    else if (event.m_unk_20 >= BUTTON_FIRST_ACHIEVEMENT && event.m_unk_20 < BUTTON_FIRST_ACHIEVEMENT + 40)
    {
        int achievement = event.m_unk_20 - BUTTON_FIRST_ACHIEVEMENT;
        FLASH_DBG(8, "SUMMARY_ACHIEVEMENT_%i", achievement);

        char text[128];
        GXCharToChar(text, GetString(achievementsData[achievement].titleId), false);
        m_unk_364.SetText(text, false);
        GXCharToChar(text, GetString(achievementsData[achievement].descriptionId), false);
        m_unk_38C.SetText(text, false);
        if (m_unk_3C8 != achievement)
            VoxSoundManager::GetInstance()->Play("sfx_tap_continue", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        m_unk_3C8 = achievement;

        for (int i = 0; i < (int)m_unk_3CC.size(); ++i)
        {
            if (m_unk_3CC[i] == achievement)
            {
                m_unk_41C = i;
                break;
            }
        }
        m_unk_418 = m_unk_41C - (m_unk_3C0 - 1) * ACHIEVEMENTS_PER_PAGE;

        int x;
        int y;
        m_unk_3E4[m_unk_418]->GetPosition(x, y);
        m_unk_420->SetVisible(true);
        m_unk_420->SetPosition(x, y);
    }
    else if (event.m_unk_20 == BUTTON_CONTINUE)
    {
        VoxSoundManager::GetInstance()->Stop("m_debriefing", 3500);
        CGameSettings::GetInstance()->m_unk_F = false;
        if (m_unk_C4 >= (s_bIsSingleplayerGame ? 1000 : 0))
        {
            if (VoxSoundManager::GetInstance()->IsPlaying(COUNTER_UP_SOUND))
                VoxSoundManager::GetInstance()->Stop(COUNTER_UP_SOUND, 0);
            FLASH_DBG(8, "SUMMARY_CONTINUE");
            VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);

            bool online = MP_IsWLanEnabled();
            if (CGameSettings::GetInstance()->ShouldShowReview() && online)
            {
                FlashManager::GetInstance()->PushMenu("ConfrimForActionMenuState", false);
                static_cast<HudState *>(FlashManager::GetInstance()->GetHud())->m_unk_D8 = true;
                FlashManager::GetInstance()->ConfrimForActionMenu()->SetConfirmActionType(15);
                FlashManager::GetInstance()->ConfrimForActionMenu()->ShowConfirmText();
            }
            else if (s_bIsSingleplayerGame)
            {
                CLevel::GetLevel()->StartNextLevel();
            }
            else
            {
                CLevel::GetLevel()->QuitToMainMenu(false);
            }
        }
    }
}

bool SummaryScreen::Notify(const MenuWidget *, int)
{
    return true;
}

void SummaryScreen::ChangePage(int direction)
{
    if (direction == 1)
    {
        ++m_unk_3C0;
        if (m_unk_3C0 > m_unk_3C4)
            m_unk_3C0 = 1;
    }
    else if (direction == -1)
    {
        --m_unk_3C0;
        if (m_unk_3C0 <= 0)
            m_unk_3C0 = m_unk_3C4;
    }
    ShowAchievements();
}

void SummaryScreen::ShowAchievements()
{
    int first = (m_unk_3C0 - 1) * ACHIEVEMENTS_PER_PAGE;
    int last = first + ACHIEVEMENTS_PER_PAGE - 1;
    if (last >= m_unk_3CC.size())
        last = m_unk_3CC.size() - 1;

    for (int i = 0; i < ACHIEVEMENT_COUNT; ++i)
    {
        m_unk_3D8[i]->SetVisible(false);
        m_unk_3D8[i]->SetEnable(false);
        m_unk_3D8[i]->SetPos(-1000, -1000);
    }

    int anchor = 0;
    for (int i = first; i <= last; ++i)
    {
        int x = 0;
        int y = 0;
        m_unk_3E4[anchor]->GetPosition(x, y);
        m_unk_3D8[m_unk_3CC[i]]->SetPos(x, y, true);
        m_unk_3D8[m_unk_3CC[i]]->SetVisible(true);
        m_unk_3D8[m_unk_3CC[i]]->SetEnable(true);
        ++anchor;
    }

    m_unk_364.SetText("", true);
    if (m_unk_3CC.size() > 0)
    {
        char text[128];
        GXCharToChar(text, GetString(1303), false);
        m_unk_38C.SetText(text, true);
    }
    else
    {
        m_unk_38C.SetText("", true);
    }
}

void SummaryScreen::FocusUpperControl()
{
}

void SummaryScreen::FocusLowerControl()
{
}

void SummaryScreen::FocusRightControl()
{
    ++m_unk_418;
    ++m_unk_41C;
    if (m_unk_41C >= (int)m_unk_3CC.size())
    {
        m_unk_41C = 0;
        m_unk_418 = 0;
        m_unk_3C0 = 1;
        ShowAchievements();
    }
    else if (m_unk_418 == ACHIEVEMENTS_PER_PAGE)
    {
        m_unk_418 = 0;
        ChangePage(1);
        m_unk_41C = (m_unk_3C0 - 1) * ACHIEVEMENTS_PER_PAGE;
    }
    FocusAchievement(m_unk_41C);
}

void SummaryScreen::FocusLeftControl()
{
    --m_unk_418;
    --m_unk_41C;
    if (m_unk_41C < 0)
    {
        m_unk_41C = m_unk_3CC.size() - 1;
        m_unk_418 = m_unk_41C & 3;
        m_unk_3C0 = m_unk_3C4;
        ShowAchievements();
    }
    else if (m_unk_418 == -1)
    {
        m_unk_418 = 3;
        ChangePage(-1);
        m_unk_41C = m_unk_3C0 * ACHIEVEMENTS_PER_PAGE - 1;
    }
    FocusAchievement(m_unk_41C);
}

void SummaryScreen::FocusAchievement(int index)
{
    if (index >= (int)m_unk_3CC.size() || index < 0)
        return;

    int achievement = m_unk_3CC[index];
    char text[128];
    GXCharToChar(text, GetString(achievementsData[achievement].titleId), false);
    m_unk_364.SetText(text, false);
    GXCharToChar(text, GetString(achievementsData[achievement].descriptionId), false);
    m_unk_38C.SetText(text, false);
    if (m_unk_3C8 != achievement)
        VoxSoundManager::GetInstance()->Play("sfx_tap_continue", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
    m_unk_3C8 = achievement;

    int x;
    int y;
    m_unk_3E4[m_unk_418]->GetPosition(x, y);
    m_unk_420->SetVisible(true);
    m_unk_420->SetPosition(x, y);
}

void SummaryScreen::HandleMouseMoveEvent(const SEventInfo &)
{
}

}
