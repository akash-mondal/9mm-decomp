#include "glitch/ps/PSConstants.h"
// Menus/OnlineJoinFriendsMenu.cpp
// The page of the main menu that joins the online game of a friend.
#include "Menus/OnlineJoinFriendsMenu.h"
#include "game/Application.h"
#include "game/CGLLive.h"
#include "game/CLobbyParameterAndQuery.h"
#include "game/CLobbySkin.h"
#include "game/COnline.h"
#include "game/CStrings.h"
#include "game/FlashButton.h"
#include "game/FlashEventManager.h"
#include "game/FlashManager.h"
#include "game/GLXPlayerUserFriend.h"
#include "game/MenuWidget.h"
#include "game/MpManager.h"
#include "game/VoxSoundManager.h"
#include "game/XPlayerLeaderBoard.h"
#include "game/XPlayerManager.h"
#include "game/_ROOM_INFO.h"
#include "game/sFieldData.h"
#include "game/sFriendData.h"
#include "glitch/core/vector3d.h"
#include <cstdio>
#include <cstring>

void FLASH_DBG(int, char *, ...);
void GXCharToChar(char *, const char *, bool);
extern "C" void XP_API_MEMSET(void *, int, unsigned int);
extern "C" int XP_API_STRCMP(const char *, const char *);

enum
{
    FRIENDS_PER_PAGE = 6,
    ACTION_INDEX = 6,

    EVENT_CLICK = 2,

    BUTTON_FRIEND_1 = 439,
    BUTTON_FRIEND_2 = 440,
    BUTTON_FRIEND_3 = 441,
    BUTTON_FRIEND_4 = 442,
    BUTTON_FRIEND_5 = 443,
    BUTTON_FRIEND_6 = 444,
    BUTTON_ACTION = 445,
    BUTTON_PAGE_LEFT = 446,
    BUTTON_PAGE_RIGHT = 447,
    BUTTON_BACK = 260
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

void OnlineJoinFriendsMenu::GotFocus()
{
    MenuState::GotFocus();
    GetFlashEventManager()->SetHandler(this);
    FlashManager::GetInstance()->SetVisible("txt_pages_fiends", true, false);

    char title[512];
    GXCharToChar(title, GetString(1292), false);
    const bool isLanguage9 = Application::GetInstance()->m_unk_88 == 9;
    FlashManager::GetInstance()->SetText("txt_title_invite", title, false, isLanguage9);

    if (XPlayerManager::GetInstance()->m_unk_4->m_roomFilter.m_lobbyParameterAndQuery)
    {
        delete XPlayerManager::GetInstance()->m_unk_4->m_roomFilter.m_lobbyParameterAndQuery;
        XPlayerManager::GetInstance()->m_unk_4->m_roomFilter.m_lobbyParameterAndQuery = NULL;
    }
    XPlayerManager::GetInstance()->m_unk_4->m_roomFilter.m_lobbyParameterAndQuery = new CLobbyParameterAndQuery();
    XPlayerManager::GetInstance()->m_unk_4->SetOnlineState(LOBBY_STATE_7, LOBBY_STATE_3);
    XPlayerManager::GetInstance()->m_unk_4->IsHandleEventFilterRoom_Friend(1);

    m_unk_C4.clear();
    sFriendData friendData;
    for (int i = 0; i < XPlayerManager::GetInstance()->m_cglLive->m_glxPlayerUserFriend->GetFriendsCount(); ++i)
    {
        friendData.m_unk_0 = reinterpret_cast<const char *>(XPlayerManager::GetInstance()->m_cglLive->m_glxPlayerUserFriend->GetName(i));
        friendData.m_unk_5 = false;
        friendData.m_unk_4 = false;
        friendData.m_unk_8 = i % FRIENDS_PER_PAGE;
        friendData.m_unk_C = -1;
        m_unk_C4.push_back(friendData);
    }
    m_unk_F4 = false;

    for (unsigned int i = 0; i < m_unk_5C.size(); ++i)
    {
        FlashEventableObject *object = m_unk_5C[i];
        if (m_unk_5C[i]->m_unk_8 == BUTTON_PAGE_LEFT || m_unk_5C[i]->m_unk_8 == BUTTON_PAGE_RIGHT)
            m_unk_5C[i]->SetState(4);
    }

    m_unk_E8 = -1;
    GetFlashEventManager()->GetObject(BUTTON_ACTION)->SetState(1);
    DeterminePageCount();
    ShowFriendsPage();
}

OnlineJoinFriendsMenu::OnlineJoinFriendsMenu()
    : MenuState("OnlineJoinFriendsMenu")
{
    m_unk_90.push_back(18);

    m_unk_5C.push_back(new FlashButton("btn_tfriends_selection1", BUTTON_FRIEND_1, NULL, -1, false, false));
    m_unk_5C.push_back(new FlashButton("btn_tfriends_selection2", BUTTON_FRIEND_2, NULL, -1, false, false));
    m_unk_5C.push_back(new FlashButton("btn_tfriends_selection3", BUTTON_FRIEND_3, NULL, -1, false, false));
    m_unk_5C.push_back(new FlashButton("btn_tfriends_selection4", BUTTON_FRIEND_4, NULL, -1, false, false));
    m_unk_5C.push_back(new FlashButton("btn_tfriends_selection5", BUTTON_FRIEND_5, NULL, -1, false, false));
    m_unk_5C.push_back(new FlashButton("btn_tfriends_selection6", BUTTON_FRIEND_6, NULL, -1, false, false));
    m_unk_5C.push_back(new FlashButton("btn_join_friends", BUTTON_ACTION, "txt_join3", 270, false, false));
    m_unk_5C.push_back(new FlashButton("btn_arrow_join_left", BUTTON_PAGE_LEFT, NULL, -1, false, false));
    m_unk_5C.push_back(new FlashButton("btn_arrow_join_right", BUTTON_PAGE_RIGHT, NULL, -1, false, false));
    m_unk_5C.push_back(new FlashButton("btn_back", BUTTON_BACK, "txt_back", 84, false, false));

    sFieldData field;
    for (int i = 0; i < FRIENDS_PER_PAGE; ++i)
    {
        field.m_unk_0 = "txt_tfriends_r";
        field.m_unk_0 += IntToString(i + 1);
        field.m_unk_0 += "f1";
        field.m_unk_4 = "mc_tfriends_selection" + IntToString(i + 1);
        field.m_unk_8 = "mc_tfriends_ok" + IntToString(i + 1);
        field.m_unk_C = "mc_tfriends_no" + IntToString(i + 1);
        m_unk_D0.push_back(field);
    }
}

OnlineJoinFriendsMenu::~OnlineJoinFriendsMenu()
{
}

void OnlineJoinFriendsMenu::Update()
{
    MenuState::Update();
    if (UpdateLobbyConnectionStatus())
        return;
    if (m_unk_F4)
        return;

    if (XPlayerManager::GetInstance()->m_unk_4->m_unk_158 > 0)
    {
        for (int i = 0; i < XPlayerManager::GetInstance()->m_cglLive->m_glxPlayerUserFriend->GetFriendsCount(); ++i)
        {
            const char *name = reinterpret_cast<const char *>(XPlayerManager::GetInstance()->m_cglLive->m_glxPlayerUserFriend->GetName(i));
            for (int room = 0; room < XPlayerManager::GetInstance()->m_unk_4->m_unk_158; ++room)
            {
                if (XP_API_STRCMP(name, XPlayerManager::GetInstance()->m_unk_4->m_unk_150[room]->m_unk_4) == 0)
                {
                    m_unk_C4[i].m_unk_5 = true;
                    m_unk_C4[i].m_unk_C = room;
                    break;
                }
            }
        }
        ShowFriendsPage();
        m_unk_F4 = true;
    }
}

void OnlineJoinFriendsMenu::HandleEvent(const SEventInfo &event)
{
    if (m_eventInfo.m_unk_4 == 0 && event.m_unk_C == EVENT_CLICK)
        m_eventInfo = event;
    m_eventInfo.m_unk_4 = 0;

    if (event.m_unk_C != EVENT_CLICK)
        return;

    switch (event.m_unk_20)
    {
    case BUTTON_FRIEND_1:
        FLASH_DBG(8, "MP_ONLINE_JOIN_FR_ONLINE1");
        SelectOne(event.m_unk_20);
        break;
    case BUTTON_FRIEND_2:
        FLASH_DBG(8, "MP_ONLINE_JOIN_FR_ONLINE2");
        SelectOne(event.m_unk_20);
        break;
    case BUTTON_FRIEND_3:
        FLASH_DBG(8, "MP_ONLINE_JOIN_FR_ONLINE3");
        SelectOne(event.m_unk_20);
        break;
    case BUTTON_FRIEND_4:
        FLASH_DBG(8, "MP_ONLINE_JOIN_FR_ONLINE4");
        SelectOne(event.m_unk_20);
        break;
    case BUTTON_FRIEND_5:
        FLASH_DBG(8, "MP_ONLINE_JOIN_FR_ONLINE5");
        SelectOne(event.m_unk_20);
        break;
    case BUTTON_FRIEND_6:
        FLASH_DBG(8, "MP_ONLINE_JOIN_FR_ONLINE6");
        SelectOne(event.m_unk_20);
        break;
    case BUTTON_PAGE_LEFT:
        FLASH_DBG(8, "MP_ONLINE_JOIN_FR_ARROW_LEFT");
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        --m_unk_EC;
        ShowFriendsPage();
        GetFlashEventManager()->GetObject(event.m_unk_20)->SetState(0);
        DeselectOne();
        break;
    case BUTTON_PAGE_RIGHT:
        FLASH_DBG(8, "MP_ONLINE_JOIN_FR_ARROW_RIGHT");
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        ++m_unk_EC;
        ShowFriendsPage();
        GetFlashEventManager()->GetObject(event.m_unk_20)->SetState(0);
        DeselectOne();
        break;
    case BUTTON_ACTION:
    {
        FLASH_DBG(8, "MP_ONLINE_JOIN_SCREEN_INVITE");
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm_level", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        if (m_unk_E8 != -1 && m_unk_C4[m_unk_E8].m_unk_C != -1)
        {
            int experience = XPlayerManager::GetInstance()->m_online->m_unk_4->getCurrentPlayerLeaderboardXP();
            char playerInfo[20] = {0};
            XP_API_MEMSET(playerInfo, 0, sizeof(playerInfo));
            sprintf(playerInfo, "%d|%d|%d", 0, 0, experience);
            XPlayerManager::GetInstance()->m_unk_4->SetOnlineState(LOBBY_STATE_12, LOBBY_STATE_3);
            XPlayerManager::GetInstance()->m_unk_4->IsHandleEventJoinRoom(m_unk_C4[m_unk_E8].m_unk_C, 3, playerInfo);
            MpManager::GetInstance()->m_unk_4DA = false;
            FlashManager::GetInstance()->PushMenu("OnlineConnectToServer", false);
        }
        break;
    }
    case BUTTON_BACK:
        LeaveScreen();
        VoxSoundManager::GetInstance()->Play("sfx_menu_back", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        FLASH_DBG(8, "BACK");
        FlashManager::GetInstance()->PopMenu(false);
        break;
    }
}

void OnlineJoinFriendsMenu::ShowFriendsPage()
{
    if (m_unk_F0 <= 0)
    {
        ClearScreen();
        FlashManager::GetInstance()->SetVisible("txt_pages_fiends", false, false);
        return;
    }

    if (m_unk_EC >= m_unk_F0)
        m_unk_EC = 0;
    else if (m_unk_EC < 0)
        m_unk_EC = m_unk_F0 - 1;

    ClearScreen();

    int first = m_unk_EC * FRIENDS_PER_PAGE;
    if (first < m_unk_C4.size())
    {
        FlashManager *flash = FlashManager::GetInstance();
        for (int i = first; i < first + FRIENDS_PER_PAGE; ++i)
        {
            if (i >= m_unk_C4.size())
                break;

            int row = m_unk_C4[i].m_unk_8;
            m_unk_5C[row]->SetState(0);
            flash->SetText(m_unk_D0[row].m_unk_0.c_str(), m_unk_C4[i].m_unk_0.c_str(), false);
            flash->SetVisible(m_unk_D0[row].m_unk_0.c_str(), true, false);
            if (m_unk_C4[i].m_unk_4)
                flash->SetVisible(m_unk_D0[row].m_unk_4.c_str(), true, false);
            if (m_unk_C4[i].m_unk_5)
                flash->SetVisible(m_unk_D0[row].m_unk_8.c_str(), true, false);
            else
                flash->SetVisible(m_unk_D0[row].m_unk_C.c_str(), true, false);

            char pageText[128];
            GXCharToChar(pageText, GetString(1039), false);
            char ofText[128];
            GXCharToChar(ofText, GetString(1038), false);
            if (m_unk_F0 > 0)
            {
                std::string text(pageText);
                text += " ";
                text += IntToString(m_unk_EC + 1);
                text += " ";
                text += ofText;
                text += " ";
                text += IntToString(m_unk_F0);
                FlashManager::GetInstance()->SetText("txt_pages_fiends", text.c_str(), false);
                FlashManager::GetInstance()->SetVisible("txt_pages_fiends", true, false);
            }
            else
            {
                FlashManager::GetInstance()->SetVisible("txt_pages_fiends", false, false);
            }
        }
    }

    SelectOne(BUTTON_FRIEND_1);
    FocusButton(0);
    DoClickOnButton(m_unk_5C[0]);
}

void OnlineJoinFriendsMenu::ProcessSelection(int button)
{
    int index = GetSelectedFriendIndex(button);
    if (index == -1)
        return;

    int row = m_unk_C4[index].m_unk_8;
    if (!m_unk_C4[index].m_unk_4)
    {
        FlashManager::GetInstance()->SetVisible(m_unk_D0[row].m_unk_4.c_str(), true, false);
        m_unk_DC.push_back(index);
        m_unk_C4[index].m_unk_4 = true;
    }
    else
    {
        FlashManager::GetInstance()->SetVisible(m_unk_D0[row].m_unk_4.c_str(), false, false);
        m_unk_C4[index].m_unk_4 = false;
    }
}

void OnlineJoinFriendsMenu::SelectOne(int button)
{
    int index = GetSelectedFriendIndex(button);
    if (index == -1)
        return;

    int row = m_unk_C4[index].m_unk_8;
    if (index == m_unk_E8)
    {
        FLASH_DBG(8, "FRIEND %i DESELECTED! TO DO LOGIC!", index + 1);
        FlashManager::GetInstance()->SetVisible(m_unk_D0[row].m_unk_4.c_str(), false, false);
        m_unk_E8 = -1;
    }
    else
    {
        if (m_unk_E8 == -1)
        {
            FLASH_DBG(8, "FRIEND %i SELECTED! TO DO LOGIC!", index + 1);
            FlashManager::GetInstance()->SetVisible(m_unk_D0[row].m_unk_4.c_str(), true, false);
            m_unk_E8 = index;
        }
        else
        {
            int previousRow = m_unk_C4[m_unk_E8].m_unk_8;
            FLASH_DBG(8, "FRIEND %i DESELECTED! TO DO LOGIC!", m_unk_E8 + 1);
            FLASH_DBG(8, "FRIEND %i SELECTED! TO DO LOGIC!", index + 1);
            FlashManager::GetInstance()->SetVisible(m_unk_D0[row].m_unk_4.c_str(), true, false);
            FlashManager::GetInstance()->SetVisible(m_unk_D0[previousRow].m_unk_4.c_str(), false, false);
            m_unk_E8 = index;
        }
    }

    int room = -1;
    if (m_unk_E8 != -1)
        room = m_unk_C4[m_unk_E8].m_unk_C;
    if (room == -1)
        GetFlashEventManager()->GetObject(BUTTON_ACTION)->SetState(1);
    else
        GetFlashEventManager()->GetObject(BUTTON_ACTION)->SetState(0);
}

void OnlineJoinFriendsMenu::FocusUpperControl()
{
    int next;
    if (m_unk_B0 == m_unk_A4 || m_unk_A4 == ACTION_INDEX)
    {
        int page = m_unk_EC;
        next = FRIENDS_PER_PAGE - 1;
        if (m_unk_F0 == page + 1)
            next = (int)m_unk_C4.size() - page * FRIENDS_PER_PAGE - 1;
    }
    else
    {
        next = m_unk_A4 - 1;
        if (next < 0)
            next = 0;
    }

    if (m_unk_A4 != next)
        FocusButton(next);
}

void OnlineJoinFriendsMenu::FocusLeftControl()
{
    const int current = m_unk_A4;
    if (current >= 0 && current < FRIENDS_PER_PAGE)
    {
        FlashEventableObject *arrow = GetFlashEventManager()->GetObject(BUTTON_PAGE_LEFT);
        DoClickOnButton(arrow);
        return;
    }

    int next = m_unk_B0;
    if (next == current && m_unk_5C[ACTION_INDEX]->m_unk_4 == 0)
        next = ACTION_INDEX;
    else if (m_unk_A4 != ACTION_INDEX)
        next = m_unk_A4;

    if (m_unk_A4 != next)
        FocusButton(next);
}

void OnlineJoinFriendsMenu::FocusRightControl()
{
    const int current = m_unk_A4;
    if (current >= 0 && current < FRIENDS_PER_PAGE)
    {
        FlashEventableObject *arrow = GetFlashEventManager()->GetObject(BUTTON_PAGE_RIGHT);
        DoClickOnButton(arrow);
        return;
    }

    int next = m_unk_B0;
    if (next == current && m_unk_5C[ACTION_INDEX]->m_unk_4 == 0)
        next = ACTION_INDEX;
    else if (m_unk_A4 != ACTION_INDEX)
        next = m_unk_A4;

    if (m_unk_A4 != next)
        FocusButton(next);
}

void OnlineJoinFriendsMenu::FocusLowerControl()
{
    int next = m_unk_A4;
    if (next < FRIENDS_PER_PAGE)
    {
        ++next;
        if (next + m_unk_EC * FRIENDS_PER_PAGE >= (int)m_unk_C4.size())
            next = ACTION_INDEX;
    }
    if (next == ACTION_INDEX && m_unk_5C[ACTION_INDEX]->m_unk_4 != 0)
        next = m_unk_B0;

    if (m_unk_A4 != next)
        FocusButton(next);
}

void OnlineJoinFriendsMenu::LostFocus()
{
    MenuState::LostFocus();
    GetFlashEventManager()->RemoveAllObjects();
    GetFlashEventManager()->SetHandler(NULL);
}

std::string OnlineJoinFriendsMenu::IntToString(int value)
{
    char text[50];
    sprintf(text, "%d", value);
    return std::string(text);
}

void OnlineJoinFriendsMenu::LeaveScreen()
{
    for (int i = 0; i < m_unk_C4.size(); ++i)
        m_unk_C4[i].m_unk_4 = false;
    ClearScreen();
    m_unk_EC = 0;
    m_unk_DC.clear();
}

void OnlineJoinFriendsMenu::ClearScreen()
{
    FlashManager *flash = FlashManager::GetInstance();
    for (int i = 0; i < m_unk_D0.size(); ++i)
    {
        const char *a = m_unk_D0[i].m_unk_0.c_str();
        flash->SetVisible(a, false, false);
        const char *b = m_unk_D0[i].m_unk_4.c_str();
        flash->SetVisible(b, false, false);
        const char *c = m_unk_D0[i].m_unk_8.c_str();
        flash->SetVisible(c, false, false);
        const char *d = m_unk_D0[i].m_unk_C.c_str();
        flash->SetVisible(d, false, false);
    }

    for (int i = 0; i < m_unk_5C.size(); ++i)
    {
        if (m_unk_5C[i]->m_unk_8 >= BUTTON_FRIEND_1 && m_unk_5C[i]->m_unk_8 <= BUTTON_FRIEND_6)
            m_unk_5C[i]->SetState(4);
    }
}

void OnlineJoinFriendsMenu::DeselectOne()
{
    if (m_unk_E8 != -1)
    {
        FLASH_DBG(8, "FRIEND %i DESELECTED! TO DO LOGIC!", m_unk_E8 + 1);
        m_unk_E8 = -1;
        GetFlashEventManager()->GetObject(BUTTON_ACTION)->SetState(1);
    }
    else
    {
        FLASH_DBG(8, "NO FRIEND DESELECTED! TO DO LOGIC!");
    }
}

int OnlineJoinFriendsMenu::GetSelectedFriendIndex(int button)
{
    int row = -1;
    switch (button)
    {
    case BUTTON_FRIEND_1:
        row = 0;
        break;
    case BUTTON_FRIEND_2:
        row = 1;
        break;
    case BUTTON_FRIEND_3:
        row = 2;
        break;
    case BUTTON_FRIEND_4:
        row = 3;
        break;
    case BUTTON_FRIEND_5:
        row = 4;
        break;
    case BUTTON_FRIEND_6:
        row = 5;
        break;
    }

    if (row != -1)
    {
        int index = row + m_unk_EC * FRIENDS_PER_PAGE;
        if (index > -1 && index < m_unk_C4.size())
            return index;
    }
    return -1;
}

void OnlineJoinFriendsMenu::DeterminePageCount()
{
    m_unk_F0 = 0;
    int friendCount = (int)m_unk_C4.size();
    if (friendCount > 0)
    {
        int pages = friendCount / FRIENDS_PER_PAGE;
        if (friendCount % FRIENDS_PER_PAGE != 0)
            ++pages;
        m_unk_F0 = pages;
    }

    if (m_unk_F0 > 1)
    {
        for (unsigned int i = 0; i < m_unk_5C.size(); ++i)
        {
            FlashEventableObject *object = m_unk_5C[i];
            if (m_unk_5C[i]->m_unk_8 == BUTTON_PAGE_LEFT || m_unk_5C[i]->m_unk_8 == BUTTON_PAGE_RIGHT)
            {
                m_unk_5C[i]->SetState(1);
                m_unk_5C[i]->SetState(0);
            }
        }
    }
}

bool OnlineJoinFriendsMenu::Notify(const MenuWidget *, int)
{
    return true;
}

}
