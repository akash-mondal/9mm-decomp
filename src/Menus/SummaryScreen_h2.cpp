// Menus/SummaryScreen_h2.cpp
#include "Menus/SummaryScreen.h"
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

extern FlashEventManager *fn_001ac7ab(); // GetFlashEventManager() of this screen
extern void GXCharToChar(char *dst, const char *src, bool flag);
extern void FormatNumber(char *dst, int value, int maxLength, bool flag);

namespace {

extern char percentStr[4];

// Indices into the array that CTrophyManager::GetLevelStatistics returns.
enum LevelStatistic
{
    STAT_FIRST = 0,
    STAT_SHOTS_HIT = 1,
    STAT_THIRD = 2,
    STAT_SHOTS_FIRED = 3,
    STAT_MULTIPLAYER = 4,
    STAT_FOURTH = 5,
    STAT_PLAY_TIME = 6,
    STAT_MONEY = 7
};

// The rows of the screen in the order in which their numbers are counted up.
enum SummaryRow
{
    ROW_FIRST,
    ROW_ACCURACY,
    ROW_THIRD,
    ROW_FOURTH,
    ROW_TIME,
    ROW_MONEY,
    ROW_COUNT
};

enum StringId
{
    STRING_FIRST_LEVEL_NAME = 23,
    STRING_MULTIPLAYER_LEVEL_1 = 37,
    STRING_MULTIPLAYER_LEVEL_0 = 38,
    STRING_MULTIPLAYER_LEVEL_2 = 39,
    STRING_MULTIPLAYER_LEVEL_3 = 40,
    STRING_TITLE_MULTIPLAYER = 557,
    STRING_TITLE_SINGLEPLAYER = 1146,
    STRING_ROW_FIRST = 1147,
    STRING_ROW_ACCURACY = 1148,
    STRING_ROW_THIRD = 1149,
    STRING_ROW_FOURTH = 1150,
    STRING_ROW_TIME = 1151,
    STRING_ACHIEVEMENTS = 1152,
    STRING_ROW_MONEY = 1265,
    STRING_ROW_MULTIPLAYER = 1287
};

const int MAX_NUMBER_LENGTH = 255;
const int ACHIEVEMENTS_PER_PAGE = 4;
const int LANGUAGE_SPACE_BEFORE_PERCENT = 1;
const int LANGUAGE_SPECIAL_TIME_LABEL = 9;

VoxSoundManager *GetSoundManager()
{
    if (!VoxSoundManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 61,
               "../../src/IO/Audio/VoxSoundManager.h");
    }
    return VoxSoundManager::Singleton;
}

CGameSettings *GetGameSettings()
{
    if (!CGameSettings::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 53, "../../src/GameSettings.h");
    }
    return CGameSettings::Singleton;
}

CGameProgress *GetGameProgress()
{
    if (!CGameProgress::Singleton[0]) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 27, "../../src/GameProgress.h");
    }
    return CGameProgress::Singleton[0];
}

void PlayMenuSound(const char *name)
{
    glitch::core::vector3df position = {0.0f, 0.0f, 0.0f};
    GetSoundManager()->Play(name, position, 0, false);
}

void LoadText(char *text, int stringId)
{
    const CStrings *strings = Application::GetInstance()->m_unk_44;
    GXCharToChar(text, strings->m_unk_0 + strings->m_unk_4[stringId], false);
}

void ShowText(FlashCharacter &field, const char *text)
{
    field.SetText(text, true);
    field.SetVisible(true);
}

void ShowString(FlashCharacter &field, char *text, int stringId)
{
    LoadText(text, stringId);
    ShowText(field, text);
}

void ShowNumber(FlashCharacter &field, char *text, int value)
{
    FormatNumber(text, value, MAX_NUMBER_LENGTH, true);
    ShowText(field, text);
}

void FormatTime(char *text, int totalSeconds)
{
    char secondsText[4];
    int seconds = totalSeconds % 60;
    FormatNumber(text, totalSeconds / 60, MAX_NUMBER_LENGTH, true);
    FormatNumber(secondsText, seconds, 3, true);
    strcat(text, ":");
    if (seconds < 10)
        strcat(text, "0");
    strcat(text, secondsText);
}

// Moves the currency symbol right behind the amount.
void PlaceBehindText(FlashCharacter &symbol, const FlashCharacter &amount)
{
    float scale = FlashManager::GetInstance()->m_unk_B4;
    const char *amountName = amount.GetName();
    int width = FlashManager::GetInstance()->GetTextWidth(amountName);

    int amountX = 0;
    int amountY = 0;
    amount.GetPosition(amountX, amountY);
    int symbolX = 0;
    int symbolY = 0;
    symbol.GetPosition(symbolX, symbolY);

    symbol.SetPosition(static_cast<int>(16.0f / scale) + amountX +
                           static_cast<int>(static_cast<float>(width * 2) / scale),
                       symbolY);
}

int GetMultiplayerLevelNameId(int level)
{
    switch (level) {
    case 0:
    case 4:
        return STRING_MULTIPLAYER_LEVEL_0;
    case 1:
        return STRING_MULTIPLAYER_LEVEL_1;
    case 2:
        return STRING_MULTIPLAYER_LEVEL_2;
    case 3:
        return STRING_MULTIPLAYER_LEVEL_3;
    default:
        return 0;
    }
}

}

namespace Menus {

void SummaryScreen::GotFocus()
{
    MenuState::GotFocus();

    FlashManager *flashManager = FlashManager::GetInstance();
    GetGameSettings()->m_unk_F = true;
    GetSoundManager()->StopAllSounds(100);
    PlayMenuSound("m_debriefing");

    flashManager->SetVisible("widgetIGM", false, false);
    FlashManager::GetInstance()->SetVisible("btn_resume", false, false);
    FlashManager::GetInstance()->SetVisible("btn_shop", false, false);
    FlashManager::GetInstance()->SetVisible("btn_options", false, false);
    FlashManager::GetInstance()->SetVisible("btn_igmback", false, false);

    m_unk_D8 = s_bIsSingleplayerGame ? 3000 : 1000;
    m_unk_D0 = ROW_FIRST;
    m_unk_D4 = 0;
    m_unk_DD = false;

    m_unk_E0 = GetGameProgress()->m_trophyManager.GetLevelStatistics();
    bool allZero = m_unk_E0[STAT_FIRST] == 0 && m_unk_E0[STAT_THIRD] == 0 &&
                   m_unk_E0[STAT_SHOTS_HIT] == 0 && m_unk_E0[STAT_MONEY] == 0 &&
                   m_unk_E0[STAT_FOURTH] == 0 &&
                   m_unk_E0[s_bIsSingleplayerGame ? STAT_PLAY_TIME : STAT_MULTIPLAYER] == 0;
    m_unk_DC = !allZero;

    m_unk_C8 = s_bIsSingleplayerGame ? 1000 : 0;
    glitch::video::SColorf black = {0.0f, 0.0f, 0.0f, 1.0f};
    CLevel::GetLevel()->StartAlphaFadeing(black, m_unk_C8);
    m_unk_C4 = 0;
    m_unk_CC = false;

    char text[256];
    ShowString(m_unk_E4, text, s_bIsSingleplayerGame ? STRING_TITLE_SINGLEPLAYER : STRING_TITLE_MULTIPLAYER);

    if (Application::GetInstance()->m_unk_88 == LANGUAGE_SPACE_BEFORE_PERCENT)
        strcpy(percentStr, " %");
    else
        strcpy(percentStr, "%");

    ShowString(m_unk_10C, text,
               s_bIsSingleplayerGame ? GetGameProgress()->m_unk_0 + STRING_FIRST_LEVEL_NAME
                                     : GetMultiplayerLevelNameId(s_nMultiplayerLevel));

    ShowString(m_unk_134, text, STRING_ROW_FIRST);
    ShowNumber(m_unk_15C, text, 0);

    ShowString(m_unk_184, text, STRING_ROW_ACCURACY);
    FormatNumber(text, 100, MAX_NUMBER_LENGTH, true);
    strcat(text, percentStr);
    ShowText(m_unk_1AC, text);

    ShowString(m_unk_1D4, text, STRING_ROW_THIRD);
    ShowNumber(m_unk_1FC, text, 0);

    ShowString(m_unk_224, text, STRING_ROW_FOURTH);
    ShowNumber(m_unk_24C, text, 0);

    if (s_bIsSingleplayerGame) {
        LoadText(text, STRING_ROW_TIME);
        m_unk_274.SetText(text, false, Application::GetInstance()->m_unk_88 == LANGUAGE_SPECIAL_TIME_LABEL);
        m_unk_274.SetVisible(true);
        FormatTime(text, 0);
        ShowText(m_unk_29C, text);
    } else {
        ShowString(m_unk_274, text, STRING_ROW_MULTIPLAYER);
        ShowNumber(m_unk_29C, text, 0);
    }

    ShowString(m_unk_2C4, text, STRING_ROW_MONEY);
    ShowNumber(m_unk_2EC, text, 0);
    PlaceBehindText(m_unk_314, m_unk_2EC);
    m_unk_314.SetVisible(true);

    ShowString(m_unk_33C, text, STRING_ACHIEVEMENTS);
    m_unk_3CC = GetGameProgress()->m_trophyManager.GetAchievementsThisLevel();

    m_unk_3C0 = 1;
    m_unk_3C4 = (static_cast<int>(m_unk_3CC.size()) - 1) / ACHIEVEMENTS_PER_PAGE + 1;
    bool hasSeveralPages = m_unk_3C4 > 1;
    m_unk_3B4->SetVisible(hasSeveralPages);
    m_unk_3B8->SetVisible(hasSeveralPages);
    m_unk_364.SetVisible(true);
    m_unk_38C.SetVisible(true);
    ShowAchievements();

    fn_001ac7ab()->SetMenuBehavior(FlashEventManager::MENU_BEHAVIOR_1);
    fn_001ac7ab()->SetHandler(this);

    m_unk_3F0.SetVisible(true);
    m_unk_3F0.SetAlpha(0.0f);
    m_flashEventableObject = 0;
    m_unk_B0 = -1;
    m_unk_41C = 0;
    m_unk_418 = 0;
    FocusAchievement(0);
    Application::GetInstance()->m_unk_99 = false;
}

}
