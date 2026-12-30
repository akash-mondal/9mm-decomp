// Menus/SummaryScreen_h1.cpp
#include "Menus/SummaryScreen.h"
#include "Menus/ConfrimForActionMenuState.h"
#include "Menus/HudState.h"
#include "game/Application.h"
#include "game/CGameSettings.h"
#include "game/CLevel.h"
#include "game/CStrings.h"
#include "game/FlashButton.h"
#include "game/FlashCharacter.h"
#include "game/FlashManager.h"
#include "game/VoxSoundManager.h"
#include "glitch/core/vector3d.h"

extern "C" bool MP_IsWLanEnabled();
extern void GXCharToChar(char *dst, const char *src, bool flag);
extern void fn_00443bc4(int level, char *format, ...); // FLASH_DBG, called through its linker stub

namespace {

struct AchievementData
{
    const char *m_buttonName;
    int m_titleStringId;
    int m_descriptionStringId;
};

const int ACHIEVEMENT_COUNT = 40;
const int ACHIEVEMENTS_PER_PAGE = 4;

extern const char *COUNTER_UP_SOUND;
extern AchievementData achievementsData[ACHIEVEMENT_COUNT];

const int EVENT_BUTTON_RELEASED = 2;

enum ButtonId
{
    BUTTON_PREVIOUS_PAGE = 362,
    BUTTON_NEXT_PAGE = 363,
    BUTTON_CONTINUE = 364,
    BUTTON_FIRST_ACHIEVEMENT = 366
};

const int CONFIRM_ACTION_REVIEW = 15;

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

void PlayMenuSound(const char *name)
{
    glitch::core::vector3df position = {0.0f, 0.0f, 0.0f};
    GetSoundManager()->Play(name, position, 0, false);
}

void ShowString(FlashCharacter &field, char *text, int stringId)
{
    const CStrings *strings = Application::GetInstance()->m_unk_44;
    GXCharToChar(text, strings->m_unk_0 + strings->m_unk_4[stringId], false);
    field.SetText(text, false);
}

}

namespace Menus {

void SummaryScreen::HandleEvent(const SEventInfo &event)
{
    if (m_eventInfo.m_unk_4 == 0 && event.m_unk_C == EVENT_BUTTON_RELEASED)
        m_eventInfo = event;
    m_eventInfo.m_unk_4 = 0;

    if (event.m_unk_C != EVENT_BUTTON_RELEASED)
        return;

    int buttonId = event.m_unk_20;
    if (buttonId == BUTTON_PREVIOUS_PAGE) {
        fn_00443bc4(8, "SUMMARY_LEFT");
        PlayMenuSound("sfx_dealer_int_wrong_answer");
        ChangePage(-1);
        if (m_unk_3C0 == m_unk_3C4) {
            unsigned int lastAchievement = m_unk_3CC.size() - 1;
            m_unk_41C = lastAchievement;
            m_unk_418 = lastAchievement % ACHIEVEMENTS_PER_PAGE;
        } else {
            m_unk_41C = m_unk_3C0 * ACHIEVEMENTS_PER_PAGE - 1;
            m_unk_418 = ACHIEVEMENTS_PER_PAGE - 1;
        }
        FocusAchievement(m_unk_41C);
        return;
    }

    if (buttonId == BUTTON_NEXT_PAGE) {
        fn_00443bc4(8, "SUMMARY_RIGHT");
        PlayMenuSound("sfx_dealer_int_wrong_answer");
        ChangePage(1);
        m_unk_41C = (m_unk_3C0 - 1) * ACHIEVEMENTS_PER_PAGE;
        m_unk_418 = 0;
        FocusAchievement(m_unk_41C);
        return;
    }

    if (buttonId >= BUTTON_FIRST_ACHIEVEMENT && buttonId < BUTTON_FIRST_ACHIEVEMENT + ACHIEVEMENT_COUNT) {
        int achievement = buttonId - BUTTON_FIRST_ACHIEVEMENT;
        fn_00443bc4(8, "SUMMARY_ACHIEVEMENT_%i", achievement);

        int x;
        int y;
        char text[128];
        ShowString(m_unk_364, text, achievementsData[achievement].m_titleStringId);
        ShowString(m_unk_38C, text, achievementsData[achievement].m_descriptionStringId);

        if (m_unk_3C8 != achievement)
            PlayMenuSound("sfx_tap_continue");
        m_unk_3C8 = achievement;

        int count = m_unk_3CC.size();
        for (int i = 0; i < count; ++i) {
            if (m_unk_3CC[i] == achievement) {
                m_unk_41C = i;
                break;
            }
        }
        m_unk_418 = m_unk_41C - (m_unk_3C0 - 1) * ACHIEVEMENTS_PER_PAGE;
        m_unk_3E4[m_unk_418]->GetPosition(x, y);
        m_unk_420->SetVisible(true);
        m_unk_420->SetPosition(x, y);
        return;
    }

    if (buttonId != BUTTON_CONTINUE)
        return;

    GetSoundManager()->Stop("m_debriefing", 3500);
    GetGameSettings()->m_unk_F = false;

    int minimumTime = s_bIsSingleplayerGame ? 1000 : 0;
    if (m_unk_C4 < minimumTime)
        return;

    if (GetSoundManager()->IsPlaying(COUNTER_UP_SOUND))
        GetSoundManager()->Stop(COUNTER_UP_SOUND, 0);
    fn_00443bc4(8, "SUMMARY_CONTINUE");
    PlayMenuSound("sfx_menu_confirm");

    bool online = MP_IsWLanEnabled();
    if (GetGameSettings()->ShouldShowReview() && online) {
        FlashManager::GetInstance()->PushMenu("ConfrimForActionMenuState", false);
        static_cast<HudState *>(FlashManager::GetInstance()->GetHud())->m_unk_D8 = true;
        FlashManager::GetInstance()->ConfrimForActionMenu()->SetConfirmActionType(CONFIRM_ACTION_REVIEW);
        FlashManager::GetInstance()->ConfrimForActionMenu()->ShowConfirmText();
    } else if (s_bIsSingleplayerGame) {
        CLevel::GetLevel()->StartNextLevel();
    } else {
        CLevel::GetLevel()->QuitToMainMenu(false);
    }
}

}
