#include "glitch/ps/PSConstants.h"

#include "Menus/LeaderBoardMenu.h"

#include "game/Application.h"
#include "game/COnline.h"
#include "game/CStrings.h"
#include "game/FlashButton.h"
#include "game/FlashCharacter.h"
#include "game/FlashEventManager.h"
#include "game/FlashManager.h"
#include "game/FlashMultiTextButton.h"
#include "game/FlashRankTable.h"
#include "game/MenuWidget.h"
#include "game/MpManager.h"
#include "game/VoxSoundManager.h"
#include "game/XPlayerLeaderBoard.h"
#include "game/XPlayerManager.h"
#include "glitch/core/vector3d.h"

#include <cstdio>
#include <string>

void FLASH_DBG(int, char *, ...);
void GXCharToChar(char *, const char *, bool);
extern "C" int XP_API_STRCMP(const char *, const char *);

enum
{
    ROW_COUNT = 10,
    COLUMN_COUNT = 8,

    EVENT_CLICK = 2,
    MENU_LEADER_BOARD = 11,
    BUTTON_BACK = 260,
    BUTTON_TABLE = 424,
    BUTTON_MY_STATS = 467,

    RANKING_TOP = 0,
    RANKING_AROUND_ME = 1,

    RANKING_TOP_RECEIVED = 7,
    RANKING_AROUND_RECEIVED = 9,

    COLUMN_POSITION = 0,
    COLUMN_NAME = 1,
    COLUMN_LEVEL = 2,
    COLUMN_KILLS = 3,
    COLUMN_DEATHS = 4,
    COLUMN_KILL_RATIO = 5,
    COLUMN_MATCHES = 6,
    COLUMN_XP = 7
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

// asks for the manager twice, as the original does wherever it reads this state
#define GetRankingState() (XPlayerManager::GetInstance(), XPlayerManager::GetInstance()->m_online->m_unk_4->getLeaderboardState())

namespace Menus {

void LeaderBoardMenu::Update()
{
    MenuState::Update();
    if (UpdateLobbyConnectionStatus())
        return;
    if (GetRankingState() == RANKING_TOP_RECEIVED || GetRankingState() == RANKING_AROUND_RECEIVED) {
        if (!m_unk_D8) {
            GetFlashEventManager()->GetObject(BUTTON_MY_STATS)->SetState(FlashEventableObject::E_STATE_0);
            m_unk_D8 = true;
        }

        int end = XPlayerManager::GetInstance()->m_online->m_unk_4->getLeaderboardSize();
        int current = 0;
        int first = 0;
        if (end > ROW_COUNT) {
            for (int i = 0; i < end; ++i) {
                if (XPlayerManager::GetInstance()->m_online->m_unk_4->getLeaderboardEntryPlayerPosition(i)
                    == XPlayerManager::GetInstance()->m_online->m_unk_4->getCurrentPlayerLeaderboardPosition())
                    current = i;
            }

            if (current < ROW_COUNT / 2) {
                end = ROW_COUNT;
            } else {
                first = current - ROW_COUNT / 2;
                if (end - first < ROW_COUNT)
                    first = end - ROW_COUNT;
                end = first + ROW_COUNT;
            }
        }

        int i = first;
        float xpCorrection = 1.0f;
        for (int row = 0; i < end; ++i, ++row) {
            char *name;
            int position;
            int xp;
            int matches;
            int kills;
            int deaths;
            XPlayerManager::GetInstance()->m_online->m_unk_4->getLeaderboardEntry(i, name, position, xp, matches, kills, deaths);

            int language = Application::GetInstance()->m_unk_88;
            if (language == 5) {
                m_flashRankTable->SetScaleRatio(0.74f);
                xpCorrection = -120.0f;
            } else if (language == 7) {
                m_flashRankTable->SetScaleRatio(0.85f);
                xpCorrection = -80.0f;
            } else if (language == 6) {
                m_flashRankTable->SetScaleRatio(0.9f);
                xpCorrection = -80.0f;
            } else {
                xpCorrection = 1.0f;
            }

            m_flashRankTable->FillInTableField(row, COLUMN_POSITION, m_flashRankTable->IntToString(position), 8, 1.0f);
            m_flashRankTable->FillInTableNameField(row, COLUMN_NAME, name, 8, 1.0f);
            m_flashRankTable->FillInTableField(row, COLUMN_LEVEL, m_flashRankTable->IntToString(MpManager::GetInstance()->MP_GetPlayerLevel(xp)), 8, 1.0f);
            m_flashRankTable->FillInTableField(row, COLUMN_KILLS, m_flashRankTable->IntToString(kills), 8, 1.0f);
            m_flashRankTable->FillInTableField(row, COLUMN_DEATHS, m_flashRankTable->IntToString(deaths), 8, 1.0f);

            int killRatio = 0;
            if (kills + deaths != 0)
                killRatio = kills * 100 / (kills + deaths);
            std::string killRatioText = m_flashRankTable->IntToString(killRatio) + "%";
            m_flashRankTable->FillInTableField(row, COLUMN_KILL_RATIO, killRatioText, 8, -70.0f);

            m_flashRankTable->FillInTableField(row, COLUMN_MATCHES, m_flashRankTable->IntToString(matches), 8, 1.0f);
            m_flashRankTable->FillInTableField(row, COLUMN_XP, m_flashRankTable->XPIntToString(xp), 8, xpCorrection);

            if (XPlayerManager::GetInstance()->m_online->m_unk_4->getCurrentPlayerLeaderboardPosition() == position
                || XP_API_STRCMP(XPlayerManager::GetInstance()->m_userName, name) == 0) {
                if (row < ROW_COUNT)
                    m_unk_C8[row].SetVisible(true);
            }
        }
    }
}

LeaderBoardMenu::LeaderBoardMenu()
    : MenuState("LeaderBoardMenu")
    , m_unk_C1(false)
    , m_unk_C4(RANKING_TOP)
{
    m_unk_90.push_back(MENU_LEADER_BOARD);
    m_unk_5C.push_back(new FlashButton("btn_back", BUTTON_BACK, "txt_back", 84, false, false));
    m_flashRankTable = new FlashRankTable("tlb", BUTTON_TABLE, ROW_COUNT, true);
    m_unk_5C.push_back(m_flashRankTable);

    std::vector<int> rankings;
    rankings.clear();
    rankings.push_back(1257);
    rankings.push_back(806);
    FlashMultiTextButton *rankingButton = new FlashMultiTextButton("btn_mystats", BUTTON_MY_STATS, "txt_mystats", rankings, m_unk_C4, true);
    m_unk_5C.push_back(rankingButton);

    for (int i = 0; i < ROW_COUNT; ++i) {
        std::string name = "mc_selection" + m_flashRankTable->IntToString(i + 1);
        m_unk_C8.push_back(FlashCharacter(name.c_str(), false));
    }
    for (int i = 0; i < m_unk_C8.size(); ++i)
        m_unk_C8[i].SetVisible(false);
}

void LeaderBoardMenu::HandleEvent(const SEventInfo &event)
{
    if (m_eventInfo.m_unk_4 == 0 && event.m_unk_C == EVENT_CLICK)
        m_eventInfo = event;

    m_eventInfo.m_unk_4 = 0;

    if (event.m_unk_C != EVENT_CLICK)
        return;

    switch (event.m_unk_20) {
    case BUTTON_MY_STATS: {
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);

        FlashMultiTextButton *button = static_cast<FlashMultiTextButton *>(
            GetFlashEventManager()->GetObject(event.m_unk_20));
        button->GoForward();
        button->SetState(FlashEventableObject::E_STATE_1);
        m_unk_D8 = false;
        m_unk_C4 = button->GetContentIndex();

        if (m_unk_C4 == RANKING_TOP) {
            XPlayerManager::GetInstance()->m_online->m_unk_4->SendGetRankingTop(ROW_COUNT, 0, 0);
        } else if (m_unk_C4 == RANKING_AROUND_ME) {
            XPlayerManager::GetInstance()->m_online->m_unk_4->SendGetRankingAround(9, 0);
        }

        m_flashRankTable->ClearTable(ROW_COUNT, COLUMN_COUNT);

        for (int i = 0; i < m_unk_C8.size(); ++i)
            m_unk_C8[i].SetVisible(false);

        FLASH_DBG(8, "MP_ONLINE_MYSTATS ");
        break;
    }
    case BUTTON_BACK: {
        VoxSoundManager::GetInstance()->Play("sfx_menu_back", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        FLASH_DBG(8, "BACK");
        FlashManager::GetInstance()->PopMenu(false);
        break;
    }
    }
}

void LeaderBoardMenu::GotFocus()
{
    MenuState::GotFocus();
    m_flashRankTable->ClearTable(ROW_COUNT, COLUMN_COUNT);

    for (int i = 0; i < static_cast<int>(m_unk_C8.size()); ++i)
        m_unk_C8[i].SetVisible(false);

    LocalizePage();
    m_unk_C1 = false;

    if (m_unk_C4 == RANKING_TOP) {
        XPlayerManager::GetInstance()->m_online->m_unk_4->SendGetRankingTop(ROW_COUNT, 0, 0);
    } else if (m_unk_C4 == RANKING_AROUND_ME) {
        XPlayerManager::GetInstance()->m_online->m_unk_4->SendGetRankingAround(9, 0);
    }

    FlashEventableObject *object = GetFlashEventManager()->GetObject(BUTTON_MY_STATS);
    object->SetState(FlashEventableObject::E_STATE_1);
    m_unk_D8 = false;

    for (int i = 0; i < m_unk_5C.size(); ++i) {
        if (m_unk_5C[i]->m_unk_C == 0xd)
            GetFlashEventManager()->Remove(m_unk_5C[i]);
        GetFlashEventManager()->Add(m_unk_5C[i]);
    }

    GetFlashEventManager()->SetHandler(this);
}

LeaderBoardMenu::~LeaderBoardMenu()
{
}

void LeaderBoardMenu::LostFocus()
{
    MenuState::LostFocus();
    GetFlashEventManager()->RemoveAllObjects();
    GetFlashEventManager()->SetHandler(NULL);
}

void LeaderBoardMenu::LocalizePage()
{
    char text[1024];
    float scale;
    if (Application::GetInstance()->m_unk_88 == 5 || Application::GetInstance()->m_unk_88 == 6)
        scale = 0.8f;
    else if (Application::GetInstance()->m_unk_88 == 9)
        scale = 0.7f;
    else if (Application::GetInstance()->m_unk_88 == 3)
        scale = 0.9f;
    else
        scale = 1.0f;

    GXCharToChar(text, GetString(609), false);
    FlashManager::GetInstance()->SetTextScaled("txt_leaderboard_title", text, false, scale);
    FlashManager::GetInstance()->SetVisible("title_leaderboard_title", true, false);

    GXCharToChar(text, GetString(754), false);
    FlashManager::GetInstance()->SetTextScaled("txt_title_pos", text, false, scale);
    FlashManager::GetInstance()->SetVisible("txt_title_pos", true, false);

    GXCharToChar(text, GetString(755), false);
    FlashManager::GetInstance()->SetTextScaled("txt_title_name", text, false, scale);
    FlashManager::GetInstance()->SetVisible("txt_title_name", true, false);

    float correction = 1.0f;
    if (Application::GetInstance()->m_unk_88 == 3) {
        GXCharToChar(text, GetString(758), false);
        correction = -20.0f;
    } else {
        GXCharToChar(text, GetString(758), false);
    }
    FlashManager::GetInstance()->SetTextWithCorrection("txt_title_level", text, false, correction, scale);
    FlashManager::GetInstance()->SetVisible("txt_title_level", true, false);

    GXCharToChar(text, GetString(759), false);
    FlashManager::GetInstance()->SetTextScaled("txt_title_kills", text, false, scale);
    FlashManager::GetInstance()->SetVisible("txt_title_kills", true, false);

    GXCharToChar(text, GetString(760), false);
    FlashManager::GetInstance()->SetTextScaled("txt_title_deaths", text, false, scale);
    FlashManager::GetInstance()->SetVisible("txt_title_deaths", true, false);

    GXCharToChar(text, GetString(607), false);
    FlashManager::GetInstance()->SetTextScaled("txt_title_kd", text, false, scale);
    FlashManager::GetInstance()->SetVisible("txt_title_kd", true, false);

    GXCharToChar(text, GetString(809), false);
    FlashManager::GetInstance()->SetTextScaled("txt_title_matches", text, false, scale);
    FlashManager::GetInstance()->SetVisible("txt_title_matches", true, false);

    GXCharToChar(text, GetString(761), false);
    FlashManager::GetInstance()->SetTextScaled("txt_title_xp", text, false, scale);
    FlashManager::GetInstance()->SetVisible("txt_title_xp", true, false);
}

bool LeaderBoardMenu::Notify(const MenuWidget *, int)
{
    return true;
}

}
