#include "glitch/ps/PSConstants.h"
// FlashDeathMatchTable.cpp
// The table with the results of a multiplayer game: everyone for himself or cops against gangs.
#include "game/FlashDeathMatchTable.h"
#include "game/Application.h"
#include "game/CGameSettings.h"
#include "game/CStrings.h"
#include "game/FlashManager.h"
#include "game/MpManager.h"
#include "game/MpPlayer.h"
#include <algorithm>
#include <cstdio>

void FLASH_DBG(int, char *, ...);
void GXCharToChar(char *, const char *, bool);
int S_GetTime();

struct SortData
{
    std::string m_name;
    int m_playerIndex;
    int m_kills;
    int m_deaths;
    int m_level;
    int m_xp;
};
bool compare(const SortData &, const SortData &);

enum
{
    MODE_DEATHMATCH = 1,
    MODE_TEAM_DEATHMATCH = 2,

    TEAM_COPS = 1,
    TEAM_GANGS = 2,

    MAX_PLAYERS = 12,
    MAX_TEAM_PLAYERS = 6,
    COLUMN_COUNT = 6,

    COLUMN_POSITION = 0,
    COLUMN_NAME = 1,
    COLUMN_LEVEL = 2,
    COLUMN_KILLS = 3,
    COLUMN_DEATHS = 4,
    COLUMN_XP = 5,

    MAX_NAME_LENGTH = 8,
    LANGUAGE_5 = 5,
    LANGUAGE_6 = 6,
    LANGUAGE_9 = 9
};

static const char *GetString(int id)
{
    CStrings *strings = Application::GetInstance()->m_unk_44;
    return strings->m_unk_0 + strings->m_unk_4[id];
}

FlashDeathMatchTable::FlashDeathMatchTable(const char *name, int id, int rows, bool init)
    : FlashRankTable(name, id, rows, true), m_mode(-1), m_unk_38(0, 0, 0, 0), m_unk_48(false), m_unk_4C(0),
      m_unk_50(""), m_unk_70(-1), m_unk_C4(0), m_unk_C8(false)
{
    m_unk_10 = name;
    m_unk_8 = id;
    m_unk_14.resize(rows);
    if (init)
        InitTable(name);
    m_unk_C = 0xf;
    FlashManager::GetInstance()->GetBounds(m_unk_38, "mc_tdm");
    m_unk_74 = FlashCharacter("cops_icon", false);
    m_unk_9C = FlashCharacter("gangstas_icon", false);
}

void FlashDeathMatchTable::InitTable(std::string name)
{
    glitch::core::recti bounds(0, 0, 0, 0);

    for (int row = 0; row < m_unk_14.size(); ++row)
        m_unk_14[row].resize(COLUMN_COUNT);

    for (int row = 0; row < m_unk_14.size(); ++row) {
        for (int column = 0; column < m_unk_14[row].size(); ++column) {
            std::string rowText = IntToString(row + 1);
            std::string columnText = IntToString(column + 1);
            m_unk_14[row][column] = "txt_" + name + "_r" + rowText + "f" + columnText;
            if (column == COLUMN_NAME) {
                std::string frame = "mc_" + name + "_selection" + IntToString(row + 1) + "_fr";
                FlashManager::GetInstance()->GetBounds(bounds, frame.c_str());
                m_unk_58.push_back(bounds);
            }
        }
        std::string selection;
        selection = "mc_" + m_unk_10 + "_selection" + IntToString(row + 1);
        m_unk_24.push_back(selection);
    }
}

void FlashDeathMatchTable::FillInTableRows()
{
    m_unk_64.clear();
    m_unk_64.resize(MAX_PLAYERS, "");

    int language = Application::GetInstance()->m_unk_88;
    float nameScale = language == LANGUAGE_5 || language == LANGUAGE_6 ? -30.0f : 1.0f;

    if (m_mode == MODE_DEATHMATCH) {
        m_unk_74.SetVisible(false);
        m_unk_9C.SetVisible(false);
        std::vector<SortData> players;
        SortData data;
        ShowSelector(false);
        SetVisible(false);

        for (int i = 0; i < MAX_PLAYERS; ++i) {
            MpPlayerInfo info = MpManager::GetInstance()->m_playerInfos[i];
            if (info.m_unk_0 && static_cast<signed char>(info.m_unk_15) != -1) {
                data.m_name = reinterpret_cast<const char *>(info.m_name);
                int index = static_cast<signed char>(info.m_unk_17);
                data.m_playerIndex = index;
                MpPlayer *player = MpManager::GetInstance()->m_unk_4510[index];
                data.m_level = player->GetPlayerLevel();
                data.m_kills = player->m_unk_38;
                data.m_deaths = player->m_unk_3C;
                data.m_xp = player->m_unk_34;
                players.push_back(data);
            }
        }
        std::sort(players.begin(), players.end(), compare);

        int ownIndex = MpManager::GetInstance()->m_unk_4;
        for (int row = 0; row < players.size(); ++row) {
            if (row == MAX_PLAYERS)
                break;
            FillTableField(row, COLUMN_LEVEL, IntToString(players[row].m_level), 1.0f);
            FillTableField(row, COLUMN_KILLS, IntToString(players[row].m_kills), 1.0f);
            FillTableField(row, COLUMN_DEATHS, IntToString(players[row].m_deaths), 1.0f);
            FillTableField(row, COLUMN_XP, XPIntToString(players[row].m_xp), -20.0f);
            FillTableField(row, COLUMN_POSITION, IntToString(row + 1), 1.0f);
            FillInTableNameField(row, COLUMN_NAME, players[row].m_name, MAX_NAME_LENGTH, nameScale);
            m_unk_64[row] = players[row].m_name;
            if (players[row].m_playerIndex == ownIndex) {
                m_unk_34 = row;
                ShowSelector(true);
            }
        }
    } else if (m_mode == MODE_TEAM_DEATHMATCH) {
        m_unk_74.SetVisible(true);
        m_unk_9C.SetVisible(true);
        std::vector<SortData> cops;
        std::vector<SortData> gangs;
        SortData data;
        ShowSelector(false);
        SetVisible(false);

        for (int i = 0; i < MAX_PLAYERS; ++i) {
            MpPlayerInfo info = MpManager::GetInstance()->m_playerInfos[i];
            if (info.m_unk_0 && static_cast<signed char>(info.m_unk_15) != -1) {
                data.m_name = reinterpret_cast<const char *>(info.m_name);
                int index = static_cast<signed char>(info.m_unk_17);
                data.m_playerIndex = index;
                MpPlayer *player = MpManager::GetInstance()->m_unk_4510[index];
                data.m_level = player->GetPlayerLevel();
                data.m_kills = player->m_unk_38;
                data.m_deaths = player->m_unk_3C;
                data.m_xp = player->m_unk_34;
                if (player->m_unk_18 == TEAM_COPS)
                    cops.push_back(data);
                else if (player->m_unk_18 == TEAM_GANGS)
                    gangs.push_back(data);
            }
        }
        std::sort(cops.begin(), cops.end(), compare);
        std::sort(gangs.begin(), gangs.end(), compare);

        int ownIndex = MpManager::GetInstance()->m_unk_4;
        for (int row = 0; row < cops.size(); ++row) {
            if (row == MAX_PLAYERS)
                break;
            FillTableField(row, COLUMN_LEVEL, IntToString(cops[row].m_level), 1.0f);
            FillTableField(row, COLUMN_KILLS, IntToString(cops[row].m_kills), 1.0f);
            FillTableField(row, COLUMN_DEATHS, IntToString(cops[row].m_deaths), 1.0f);
            FillTableField(row, COLUMN_XP, XPIntToString(cops[row].m_xp), -20.0f);
            FillTableField(row, COLUMN_POSITION, IntToString(row + 1), 1.0f);
            FillInTableNameField(row, COLUMN_NAME, cops[row].m_name, MAX_NAME_LENGTH, nameScale);
            m_unk_64[row] = cops[row].m_name;
            if (cops[row].m_playerIndex == ownIndex) {
                m_unk_34 = row;
                ShowSelector(true);
            }
        }
        size_t position = 0;
        for (int row = MAX_TEAM_PLAYERS; position < gangs.size(); ++row) {
            if (position == MAX_TEAM_PLAYERS)
                break;
            FillTableField(row, COLUMN_LEVEL, IntToString(gangs[row - MAX_TEAM_PLAYERS].m_level), 1.0f);
            FillTableField(row, COLUMN_KILLS, IntToString(gangs[row - MAX_TEAM_PLAYERS].m_kills), 1.0f);
            FillTableField(row, COLUMN_DEATHS, IntToString(gangs[row - MAX_TEAM_PLAYERS].m_deaths), 1.0f);
            FillTableField(row, COLUMN_XP, XPIntToString(gangs[row - MAX_TEAM_PLAYERS].m_xp), -20.0f);
            ++position;
            FillTableField(row, COLUMN_POSITION, IntToString(position), 1.0f);
            FillInTableNameField(row, COLUMN_NAME, gangs[row - MAX_TEAM_PLAYERS].m_name, MAX_NAME_LENGTH, nameScale);
            m_unk_64[row] = gangs[row - MAX_TEAM_PLAYERS].m_name;
            if (gangs[row - MAX_TEAM_PLAYERS].m_playerIndex == ownIndex) {
                m_unk_34 = row;
                ShowSelector(true);
            }
        }
        ShowTDMScore();
    }
}

FlashDeathMatchTable::~FlashDeathMatchTable()
{
}

void FlashDeathMatchTable::UpdateTimeLeft()
{
    bool unlimited = CGameSettings::GetInstance()->m_unk_E;
    FlashManager *flash = FlashManager::GetInstance();
    MpManager *manager = MpManager::GetInstance();

    if (manager->m_unk_10 > 0 && !unlimited) {
        int startTime = manager->m_unk_4C;
        int timeLimit = manager->m_unk_10 * 60000;
        int offset = manager->m_unk_4D4;
        int now = S_GetTime();
        int timeLeft = timeLimit;
        bool started = MpManager::GetInstance()->m_unk_4D4 > 0;
        if (started)
            timeLeft = offset + startTime + timeLimit - now;

        if (!started || timeLeft > 0) {
            int seconds = timeLeft / 1000 % 60;
            std::string text = IntToString(timeLeft / 60000);
            if (seconds < 10)
                text += ":0";
            else
                text += ":";
            text += IntToString(seconds);
            if (m_mode == MODE_DEATHMATCH) {
                flash->SetText("txt_title_dmtime", text.c_str(), false);
                flash->SetVisible("txt_title_dmtime", true, false);
            } else if (m_mode == MODE_TEAM_DEATHMATCH) {
                flash->SetText("txt_title_tdmtime", text.c_str(), false);
                flash->SetVisible("txt_title_tdmtime", true, false);
            }
        } else if (m_mode == MODE_DEATHMATCH) {
            flash->SetText("txt_title_dmtime", "00:00", false);
            flash->SetVisible("txt_title_dmtime", true, false);
        } else if (m_mode == MODE_TEAM_DEATHMATCH) {
            flash->SetText("txt_title_tdmtime", "00:00", false);
            flash->SetVisible("txt_title_tdmtime", true, false);
        }
    } else {
        if (m_mode == MODE_DEATHMATCH) {
            flash->SetVisible("txt_title_dmtimelimit", true, false);
            flash->SetText("txt_title_dmtime", "00:00", false);
            flash->SetVisible("txt_title_dmtime", true, false);
        } else if (m_mode == MODE_TEAM_DEATHMATCH) {
            flash->SetVisible("txt_title_tdmtimelimit", true, false);
            flash->SetText("txt_title_tdmtime", "00:00", false);
            flash->SetVisible("txt_title_tdmtime", true, false);
        }
    }
}

void FlashDeathMatchTable::SetMode(int mode)
{
    m_mode = mode;
    std::string name = mode == MODE_DEATHMATCH ? m_unk_10 : "t" + m_unk_10;
    InitTable(name);
    m_unk_C4 = 1;
}

void FlashDeathMatchTable::DetectSelection(int x, int y, bool click)
{
    int row = -1;
    for (unsigned int i = 0; i < m_unk_58.size(); ++i) {
        if (m_unk_58[i].isPointInside(glitch::core::position2d<int>(x, y))) {
            row = static_cast<int>(i);
            FLASH_DBG(8, "SELECTED ROW %d", row);
            break;
        }
    }

    if (row >= 0) {
        if (static_cast<unsigned int>(row) >= m_unk_64.size())
            return;
        if (click) {
            if (m_unk_70 != m_unk_34 && m_unk_54 != "") {
                m_unk_4C = 0;
                m_unk_48 = true;
            }
        } else {
            bool empty = m_unk_64[row] == "";
            m_unk_54 = m_unk_64[row];
            ShowSelectorForAddFriend(row, empty);
        }
    } else if (row == -1) {
        if (m_unk_50 != "") {
            FlashManager::GetInstance()->SetVisible(m_unk_50.c_str(), false, false);
            m_unk_70 = -1;
        }
    }
}

void FlashDeathMatchTable::ShowSelectorForAddFriend(int row, bool hide)
{
    if (m_unk_70 == row)
        return;
    if (m_unk_50 != "")
        FlashManager::GetInstance()->SetVisible(m_unk_50.c_str(), false, false);
    m_unk_70 = row;
    if (m_unk_34 != row && !hide) {
        if (m_mode == MODE_DEATHMATCH)
            m_unk_50 = "mc_" + m_unk_10 + "_selection" + IntToString(row + 1) + "_fr";
        else if (m_mode == MODE_TEAM_DEATHMATCH)
            m_unk_50 = "mc_t" + m_unk_10 + "_selection" + IntToString(row + 1) + "_fr";
        FlashManager::GetInstance()->SetVisible(m_unk_50.c_str(), true, false);
    }
}

void FlashDeathMatchTable::ShowSelector(bool show)
{
    if (m_unk_34 < 0)
        return;
    std::string name;
    if (m_mode == MODE_DEATHMATCH)
        name = "mc_" + m_unk_10 + "_selection" + IntToString(m_unk_34 + 1);
    else if (m_mode == MODE_TEAM_DEATHMATCH)
        name = "mc_t" + m_unk_10 + "_selection" + IntToString(m_unk_34 + 1);
    FlashManager::GetInstance()->SetVisible(name.c_str(), show, false);
    if (!show)
        m_unk_34 = -1;
}

void FlashDeathMatchTable::ShowTDMScore()
{
    if (m_mode != MODE_TEAM_DEATHMATCH)
        return;
    std::string cops = IntToString(MpManager::GetInstance()->m_unk_2C[0]);
    std::string gangs = IntToString(MpManager::GetInstance()->m_unk_2C[1]);
    FlashManager *flash = FlashManager::GetInstance();
    flash->SetText("txt_title_tdmscore_cops", cops.c_str(), false);
    flash->SetText("txt_title_tdmscore_gangs", gangs.c_str(), false);
    flash->SetVisible("txt_title_tdmscore_cops", true, false);
    flash->SetVisible("txt_title_tdmscore_gangs", true, false);
}

void FlashDeathMatchTable::SetTableTitleFields()
{
    FlashManager *flash = FlashManager::GetInstance();
    char text[1024];
    int language = Application::GetInstance()->m_unk_88;

    GXCharToChar(text, GetString(0x2f2), false);
    flash->SetText("txt_title_dmpos", text, false, true);
    flash->SetVisible("txt_title_dmpos", true, false);
    GXCharToChar(text, GetString(0xae), false);
    flash->SetText("txt_title_dmname", text, false, true);
    flash->SetVisible("txt_title_dmname", true, false);
    GXCharToChar(text, GetString(0x2f6), false);
    flash->SetText("txt_title_dmlevel", text, false, true);
    flash->SetVisible("txt_title_dmlevel", true, false);
    GXCharToChar(text, GetString(0x2f7), false);
    if (language == LANGUAGE_9) {
        flash->SetTextWithCorrection("txt_title_dmkills", text, false, -50.0f, 0.7f);
        flash->SetVisible("txt_title_dmkills", true, false);
        GXCharToChar(text, GetString(0x2f8), false);
        flash->SetTextWithCorrection("txt_title_dmdeaths", text, false, -50.0f, 0.65f);
        flash->SetVisible("txt_title_dmdeaths", true, false);
    } else {
        flash->SetTextWithCorrection("txt_title_dmkills", text, false, -50.0f, 1.0f);
        flash->SetVisible("txt_title_dmkills", true, false);
        GXCharToChar(text, GetString(0x2f8), false);
        flash->SetTextWithCorrection("txt_title_dmdeaths", text, false, -50.0f, 1.0f);
        flash->SetVisible("txt_title_dmdeaths", true, false);
    }
    GXCharToChar(text, GetString(0x2f9), false);
    flash->SetText("txt_title_dmxp", text, false, true);
    flash->SetVisible("txt_title_dmxp", true, false);

    int scoreText;
    switch (MpManager::GetInstance()->m_unk_14) {
    case 10:
        scoreText = 0x125;
        break;
    case 15:
        scoreText = 0x126;
        break;
    case 30:
        scoreText = 0x129;
        break;
    case 50:
        scoreText = 0x12d;
        break;
    default:
        scoreText = 0x123;
        break;
    }

    if (m_mode == MODE_DEATHMATCH) {
        GXCharToChar(text, GetString(scoreText), false);
        flash->SetText("txt_title_dmscore", text, false, true);
        flash->SetVisible("txt_title_dmscore", true, false);
        GXCharToChar(text, GetString(0x2e2), false);
        flash->SetText("txt_title_dmtimelimit", text, false, true);
        flash->SetVisible("txt_title_dmtimelimit", true, false);
        flash->SetVisible("txt_title_tdmscore", false, false);
        flash->SetVisible("tdm_score_bg", false, false);
    } else if (m_mode == MODE_TEAM_DEATHMATCH) {
        GXCharToChar(text, GetString(scoreText), false);
        flash->SetText("txt_title_tdmscore", text, false, true);
        flash->SetVisible("txt_title_tdmscore", true, false);
        flash->SetVisible("tdm_score_bg", true, false);
        GXCharToChar(text, GetString(0x2e2), false);
        flash->SetText("txt_title_tdmtimelimit", text, false, true);
        flash->SetVisible("txt_title_tdmtimelimit", true, false);
    }
}

void FlashDeathMatchTable::Update()
{
    if (!m_unk_48)
        return;

    m_unk_4C += Application::GetInstance()->m_unk_74;
    if (m_unk_4C > 199) {
        FlashManager::GetInstance()->SetVisible(m_unk_50.c_str(), false, false);
        m_unk_48 = false;
        m_unk_4C = 0;
        m_unk_C8 = true;
        m_unk_70 = -1;
    }
}

std::string FlashDeathMatchTable::GetAddFriendName()
{
    if (m_unk_54 != "")
        return m_unk_54;
    return "Error";
}

void FlashDeathMatchTable::FillTableField(int row, int column, std::string text, float scale)
{
    FlashManager *flash = FlashManager::GetInstance();
    if (scale < 0.0f)
        flash->SetTextWithCorrection(m_unk_14[row][column].c_str(), text.c_str(), false, scale, m_scaleRatio);
    else
        flash->SetTextScaled(m_unk_14[row][column].c_str(), text.c_str(), false, m_scaleRatio);
    flash->SetVisible(m_unk_14[row][column].c_str(), true, false);
}

bool FlashDeathMatchTable::IsPointIn(int x, int y) const
{
    return m_unk_38.isPointInside(glitch::core::position2d<int>(x, y));
}

int FlashDeathMatchTable::GetMode()
{
    return m_mode;
}

bool compare(const SortData &a, const SortData &b)
{
    if (a.m_kills > b.m_kills)
        return true;
    if (a.m_kills < b.m_kills)
        return false;
    if (a.m_deaths < b.m_deaths)
        return true;
    if (a.m_deaths > b.m_deaths)
        return false;
    if (a.m_level > b.m_level)
        return true;
    if (a.m_level < b.m_level)
        return false;
    return a.m_xp > b.m_xp;
}
