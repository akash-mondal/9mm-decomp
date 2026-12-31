#include "glitch/ps/PSConstants.h"
#include "game/CGameProgress.h"
// Menus/IgmHelp.cpp
// The help pages of the in-game menu.
#include "Menus/IgmHelp.h"
#include "game/Application.h"
#include "game/CGameSettings.h"
#include "game/CStrings.h"
#include "game/FlashButton.h"
#include "game/FlashCharacter.h"
#include "game/FlashEventManager.h"
#include "game/FlashManager.h"
#include "game/VoxSoundManager.h"
#include "gameswf/edit_text_character.h"
#include "glitch/core/vector3d.h"
#include <cstdio>
#include <cstring>
#include <string>

void FLASH_DBG(int, char *, ...);
void GXCharToChar(char *, const char *, bool);
void GetStringForKeycode(char *, int);

enum
{
    EVENT_CLICK = 2,

    BUTTON_RIGHT = 102,
    BUTTON_LEFT = 101,
    BUTTON_BACK = 20,

    LANGUAGE_RUSSIAN = 7,
    LANGUAGE_SMALL_TITLE = 9,

    // Titles of the pages that name keys, and their lines with placeholders.
    TEXT_WEAPONS = 1188,
    TEXT_WEAPONS_RELOAD = 1189,
    TEXT_WEAPONS_SWITCH = 1191,
    TEXT_MOVEMENT = 1196,
    TEXT_MOVEMENT_KEYS = 1197,
    TEXT_BULLET_TIME = 1216,
    TEXT_BULLET_TIME_KEY = 1217,
    TEXT_PAUSE = 1253,
    TEXT_PAUSE_KEY = 1254,

    KEY_ESCAPE = 27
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

namespace Menus {

IgmHelp::IgmHelp()
    : MenuState("IgmHelp")
    , m_unk_C4("txt_helpscreen_smalltitle", false)
    , m_unk_EC("txt_helpscreen_content", true)
    , m_unk_114(0)
{
    m_unk_90.push_back(31);
    m_unk_5C.push_back(new FlashButton("btn_arrow_helpscreen_r", BUTTON_RIGHT, NULL, -1, false, false));
    m_unk_5C.push_back(new FlashButton("btn_arrow_helpscreen_l", BUTTON_LEFT, NULL, -1, false, false));
    m_unk_5C.push_back(new FlashButton("btn_igmback", BUTTON_BACK, "txt_back", 84, false, false));
    InitHelpMessages();
}

void IgmHelp::InitHelpMessages()
{
    std::vector<int> page;
    page.clear();
    page.push_back(1188);
    page.push_back(1189);
    page.push_back(1191);
    m_unk_118.push_back(page);

    page.clear();
    page.push_back(1192);
    page.push_back(1193);
    m_unk_118.push_back(page);

    page.clear();
    page.push_back(1196);
    page.push_back(1197);
    m_unk_118.push_back(page);

    page.clear();
    page.push_back(1198);
    page.push_back(1199);
    page.push_back(1200);
    page.push_back(1201);
    m_unk_118.push_back(page);

    page.clear();
    page.push_back(1202);
    page.push_back(1203);
    page.push_back(1204);
    m_unk_118.push_back(page);

    page.clear();
    page.push_back(1205);
    page.push_back(1206);
    page.push_back(1207);
    page.push_back(1208);
    m_unk_118.push_back(page);

    page.clear();
    page.push_back(1209);
    page.push_back(1210);
    page.push_back(1211);
    m_unk_118.push_back(page);

    page.clear();
    page.push_back(1212);
    page.push_back(1213);
    m_unk_118.push_back(page);

    page.clear();
    page.push_back(1214);
    page.push_back(1215);
    m_unk_118.push_back(page);

    page.clear();
    page.push_back(1216);
    page.push_back(1217);
    m_unk_118.push_back(page);

    page.clear();
    page.push_back(1218);
    page.push_back(1219);
    m_unk_118.push_back(page);

    page.clear();
    page.push_back(1222);
    page.push_back(1223);
    page.push_back(1224);
    page.push_back(1225);
    page.push_back(1226);
    m_unk_118.push_back(page);

    page.clear();
    page.push_back(1227);
    page.push_back(1228);
    page.push_back(1229);
    m_unk_118.push_back(page);

    page.clear();
    page.push_back(1230);
    page.push_back(1231);
    page.push_back(1232);
    m_unk_118.push_back(page);

    page.clear();
    page.push_back(1230);
    page.push_back(1233);
    m_unk_118.push_back(page);

    page.clear();
    page.push_back(1234);
    page.push_back(1235);
    page.push_back(1236);
    page.push_back(1237);
    m_unk_118.push_back(page);

    page.clear();
    page.push_back(1238);
    page.push_back(1239);
    page.push_back(1240);
    page.push_back(1241);
    m_unk_118.push_back(page);

    page.clear();
    page.push_back(1242);
    page.push_back(1243);
    m_unk_118.push_back(page);

    page.clear();
    page.push_back(1244);
    page.push_back(1245);
    m_unk_118.push_back(page);

    page.clear();
    page.push_back(1246);
    page.push_back(1247);
    page.push_back(1248);
    page.push_back(1249);
    page.push_back(1250);
    page.push_back(1251);
    page.push_back(1252);
    m_unk_118.push_back(page);

    page.clear();
    page.push_back(1253);
    page.push_back(1254);
    page.push_back(1255);
    page.push_back(1256);
    m_unk_118.push_back(page);
}

void IgmHelp::GotFocus()
{
    MenuState::GotFocus();
    FlashManager::GetInstance()->SetVisible("widgetIGM", true, false);
    m_unk_C4.SetVisible(true);
    m_unk_EC.SetVisible(true);
    DisplayHelpMessage(m_unk_114);
    m_unk_5C[2]->SetState(1);
    m_unk_5C[2]->SetState(0);

    FlashManager *flash = FlashManager::GetInstance();
    flash->SetVisible("mc_lines", false, false);
    flash->SetVisible("mc_eagle", false, false);
    flash->SetVisible("mc_circle", false, false);
    flash->SetText("txt_helpscreen_title", "TO DO", false);
    GetFlashEventManager()->SetHandler(this);
}

void IgmHelp::HandleEvent(const SEventInfo &event)
{
    if (m_eventInfo.m_unk_4 == 0 && event.m_unk_C == EVENT_CLICK)
        m_eventInfo = event;
    m_eventInfo.m_unk_4 = 0;

    if (event.m_unk_C != EVENT_CLICK)
        return;

    switch (event.m_unk_20)
    {
    case BUTTON_LEFT:
        GoBackward();
        FLASH_DBG(8, "IGM_HELP_LEFT, SCREEN %d", m_unk_114);
        VoxSoundManager::GetInstance()->Play("sfx_tap_continue", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        break;
    case BUTTON_RIGHT:
        GoForward();
        FLASH_DBG(8, "IGM_HELP_RIGHT, SCREEN %d", m_unk_114);
        VoxSoundManager::GetInstance()->Play("sfx_tap_continue", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        break;
    case BUTTON_BACK:
        FLASH_DBG(8, "BACK");
        VoxSoundManager::GetInstance()->Play("sfx_dealer_int_wrong_answer", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        FlashManager::GetInstance()->PopMenu(false);
        break;
    }
}

void IgmHelp::FocusRightControl()
{
    GoForward();
    FLASH_DBG(8, "IGM_HELP_RIGHT, SCREEN %d", m_unk_114);
    VoxSoundManager::GetInstance()->Play("sfx_tap_continue", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
    FocusButton(0);
}

void IgmHelp::GoForward()
{
    if (m_unk_118.empty())
        return;

    if (m_unk_114 == (int)m_unk_118.size() - 1)
        m_unk_114 = 0;
    else
        ++m_unk_114;
    DisplayHelpMessage(m_unk_114);
}

void IgmHelp::FocusLeftControl()
{
    GoBackward();
    FLASH_DBG(8, "IGM_HELP_LEFT, SCREEN %d", m_unk_114);
    VoxSoundManager::GetInstance()->Play("sfx_tap_continue", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
    FocusButton(1);
}

void IgmHelp::GoBackward()
{
    if (m_unk_118.empty())
        return;

    if (m_unk_114 == 0)
        m_unk_114 = m_unk_118.size() - 1;
    else
        --m_unk_114;
    DisplayHelpMessage(m_unk_114);
}

void IgmHelp::DisplayHelpMessage(int page)
{
    if (m_unk_118.empty())
    {
        m_unk_C4.SetVisible(false);
        m_unk_EC.SetVisible(false);
    }

    std::string message("");
    char text[1024];
    for (int i = 0; i < m_unk_118[page].size(); ++i)
    {
        if (i == 0)
        {
            GXCharToChar(text, GetString(m_unk_118[page][i]), false);
            m_unk_C4.SetText(text, false, Application::GetInstance()->m_unk_88 == LANGUAGE_SMALL_TITLE);
        }
        else
        {
            GXCharToChar(text, GetString(m_unk_118[page][i]), false);
            FormatHelpString(text, page, i);
            message.append(text);
            message.append("\n");
        }
    }

    if (Application::GetInstance()->m_unk_88 == LANGUAGE_RUSSIAN)
    {
        gameswf::edit_text_character *content = FlashManager::GetInstance()->FindEditTextChar(m_unk_EC.GetName());
        if (content != NULL)
        {
            static float textHeight = content->m_unk_194;
            if (page == 5 || page == 20)
                content->m_unk_194 = textHeight * 0.9f;
            else
                content->m_unk_194 = textHeight;
        }
    }
    bool isSmall = Application::GetInstance()->m_unk_88 == LANGUAGE_SMALL_TITLE;
    FlashManager::GetInstance()->SetText(m_unk_EC.GetName(), message.c_str(), false, isSmall);
}

void IgmHelp::FormatHelpString(char *text, int page, int line)
{
    char format[1024];
    int lineId = m_unk_118[page][line];
    strcpy(format, text);

    switch (m_unk_118[page][0])
    {
    case TEXT_WEAPONS:
        if (lineId == TEXT_WEAPONS_RELOAD)
        {
            char key[32];
            GetStringForKeycode(key, CGameSettings::GetInstance()->m_unk_4F0);
            sprintf(text, format, key);
        }
        else if (lineId == TEXT_WEAPONS_SWITCH)
        {
            char key1[32];
            char key2[32];
            char key3[128];
            char key4[32];
            GetStringForKeycode(key1, CGameSettings::GetInstance()->m_unk_504);
            GetStringForKeycode(key2, CGameSettings::GetInstance()->m_unk_4F4);
            GetStringForKeycode(key3, CGameSettings::GetInstance()->m_unk_510);
            GetStringForKeycode(key4, CGameSettings::GetInstance()->m_unk_514);
            glitch::core::stringc keys(key3);
            keys.append(",");
            keys.append(key4);
            sprintf(text, format, key1, key2, keys.c_str());
        }
        break;

    case TEXT_MOVEMENT:
        if (lineId == TEXT_MOVEMENT_KEYS)
        {
            char actionKey[32];
            char rightKey[128];
            char downKey[32];
            char leftKey[32];
            char upKey[128];
            GetStringForKeycode(actionKey, CGameSettings::GetInstance()->m_unk_4FC);
            GetStringForKeycode(upKey, CGameSettings::GetInstance()->m_unk_518);
            GetStringForKeycode(downKey, CGameSettings::GetInstance()->m_unk_520);
            GetStringForKeycode(leftKey, CGameSettings::GetInstance()->m_unk_51C);
            GetStringForKeycode(rightKey, CGameSettings::GetInstance()->m_unk_524);
            glitch::core::stringc keys(upKey);
            keys.append(",");
            keys.append(downKey);
            keys.append(",");
            keys.append(leftKey);
            keys.append(",");
            keys.append(rightKey);
            sprintf(text, format, actionKey, actionKey, keys.c_str());
        }
        break;

    case TEXT_BULLET_TIME:
        if (lineId == TEXT_BULLET_TIME_KEY)
        {
            char key[128];
            GetStringForKeycode(key, CGameSettings::GetInstance()->m_unk_500);
            sprintf(text, format, key);
        }
        break;

    case TEXT_PAUSE:
        if (lineId == TEXT_PAUSE_KEY)
        {
            char key[128];
            GetStringForKeycode(key, KEY_ESCAPE);
            sprintf(text, format, key);
        }
        break;
    }
}

void IgmHelp::LostFocus()
{
    MenuState::LostFocus();
    FlashManager::GetInstance()->SetVisible("widgetIGM", false, false);
    m_unk_5C[2]->SetState(4);
    GetFlashEventManager()->RemoveAllObjects();
    GetFlashEventManager()->SetHandler(NULL);
}

IgmHelp::~IgmHelp()
{
}

void IgmHelp::Update()
{
    MenuState::Update();
}

void IgmHelp::FocusUpperControl()
{
    MenuState::FocusRightControl();
}

void IgmHelp::FocusLowerControl()
{
    MenuState::FocusLeftControl();
}

bool IgmHelp::Notify(const MenuWidget *, int)
{
    return true;
}

}
