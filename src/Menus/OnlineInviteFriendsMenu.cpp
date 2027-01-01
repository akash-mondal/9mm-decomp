#include "glitch/ps/PSConstants.h"
// Menus/OnlineInviteFriendsMenu.cpp
// The page of the in-game menu that invites friends into the running online game.
#include "Menus/OnlineInviteFriendsMenu.h"
#include "Menus/ConfrimForActionMenuState.h"
#include "game/Application.h"
#include "game/CGLLive.h"
#include "game/COnline.h"
#include "game/CStrings.h"
#include "game/FlashButton.h"
#include "game/FlashEventManager.h"
#include "game/FlashManager.h"
#include "game/GLXPlayerMessage.h"
#include "game/GLXPlayerUserFriend.h"
#include "game/MenuWidget.h"
#include "game/VoxSoundManager.h"
#include "game/XPlayerManager.h"
#include "game/sInviteFieldData.h"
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

    BUTTON_FRIEND_1 = 428,
    BUTTON_FRIEND_2 = 429,
    BUTTON_FRIEND_3 = 430,
    BUTTON_FRIEND_4 = 431,
    BUTTON_FRIEND_5 = 432,
    BUTTON_FRIEND_6 = 433,
    BUTTON_ACTION = 434,
    BUTTON_PAGE_LEFT = 435,
    BUTTON_PAGE_RIGHT = 436,
    BUTTON_BACK = 20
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

OnlineInviteFriendsMenu::OnlineInviteFriendsMenu()
    : MenuState("OnlineInviteFriendsMenu")
    , m_unk_D4(0)
    , m_unk_D8(0)
{
    m_unk_90.push_back(18);

    m_unk_5C.push_back(new FlashButton("btn_tigmfriends_sel1", BUTTON_FRIEND_1, NULL, -1, false, false));
    m_unk_5C.push_back(new FlashButton("btn_tigmfriends_sel2", BUTTON_FRIEND_2, NULL, -1, false, false));
    m_unk_5C.push_back(new FlashButton("btn_tigmfriends_sel3", BUTTON_FRIEND_3, NULL, -1, false, false));
    m_unk_5C.push_back(new FlashButton("btn_tigmfriends_sel4", BUTTON_FRIEND_4, NULL, -1, false, false));
    m_unk_5C.push_back(new FlashButton("btn_tigmfriends_sel5", BUTTON_FRIEND_5, NULL, -1, false, false));
    m_unk_5C.push_back(new FlashButton("btn_tigmfriends_sel6", BUTTON_FRIEND_6, NULL, -1, false, false));
    m_unk_5C.push_back(new FlashButton("btn_igm_invite", BUTTON_ACTION, "txt_igm_invite", 256, false, false));
    m_unk_5C.push_back(new FlashButton("btn_arrow_igmfriends_l", BUTTON_PAGE_LEFT, NULL, -1, false, false));
    m_unk_5C.push_back(new FlashButton("btn_arrow_igmfriends_r", BUTTON_PAGE_RIGHT, NULL, -1, false, false));
    m_unk_5C.push_back(new FlashButton("btn_igmback", BUTTON_BACK, "txt_back", 764, false, false));

    sInviteFieldData field;
    for (int i = 0; i < FRIENDS_PER_PAGE; ++i)
    {
        field.m_unk_0 = "txt_tigmfriends_r";
        field.m_unk_0 += IntToString(i + 1);
        field.m_unk_0 += "f1";
        field.m_unk_4 = "mc_tigmfriends_sel" + IntToString(i + 1);
        field.m_unk_8 = "mc_tigmfriends_ok" + IntToString(i + 1);
        field.m_unk_C = "mc_tigmfriends_no" + IntToString(i + 1);
        field.m_unk_10 = "mc_tigmfriends_un" + IntToString(i + 1);
        m_unk_C4.push_back(field);
    }
}

OnlineInviteFriendsMenu::~OnlineInviteFriendsMenu()
{
}

void OnlineInviteFriendsMenu::GotFocus()
{
    MenuState::GotFocus();
    FlashManager::GetInstance()->SetVisible("widgetIGM", true, false);
    FlashManager::GetInstance()->SetVisible("mc_tigmfriends", true, false);
    FlashManager::GetInstance()->SetVisible("txt_pages_igmfiends", true, false);
    FlashManager::GetInstance()->SetVisible("txt_pages_invitedfiends", true, false);

    char title[1024];
    GXCharToChar(title, GetString(256), false);
    const bool isLanguage9 = Application::GetInstance()->m_unk_88 == 9;
    FlashManager::GetInstance()->SetText("txt_igm_invite_title", title, false, isLanguage9);
    FlashManager::GetInstance()->SetVisible("txt_igm_invite_title", true, false);

    XPlayerManager::GetInstance()->m_cglLive->m_glxPlayerUserFriend->GetFriendsCount();

    for (int i = 0; i < m_unk_5C.size(); ++i)
    {
        if (m_unk_5C[i]->m_unk_8 == BUTTON_PAGE_LEFT || m_unk_5C[i]->m_unk_8 == BUTTON_PAGE_RIGHT)
            m_unk_5C[i]->SetState(4);
        else if (m_unk_5C[i]->m_unk_8 == BUTTON_ACTION)
            m_unk_5C[i]->SetState(1);
    }

    m_unk_D0 = -1;
    DeterminePageCount();
    FlashManager::GetInstance()->SetVisible("btn_shop", false, false);
    FlashManager::GetInstance()->SetVisible("btn_maimmenu_igm", false, false);
    FlashManager::GetInstance()->SetVisible("btn_options", false, false);
    FlashManager::GetInstance()->SetVisible("btn_resume", false, false);
    GetFlashEventManager()->SetHandler(this);
    ShowFriendsPage();
}

void OnlineInviteFriendsMenu::HandleEvent(const SEventInfo &event)
{
    if (m_eventInfo.m_unk_4 == 0 && event.m_unk_C == EVENT_CLICK)
        m_eventInfo = event;
    m_eventInfo.m_unk_4 = 0;

    if (event.m_unk_C != EVENT_CLICK)
        return;

    switch (event.m_unk_20)
    {
    case BUTTON_FRIEND_1:
        FLASH_DBG(8, "MP_ONLINE_INV_FR_SEL1");
        SelectOne(event.m_unk_20);
        break;
    case BUTTON_FRIEND_2:
        FLASH_DBG(8, "MP_ONLINE_INV_FR_SEL2");
        SelectOne(event.m_unk_20);
        break;
    case BUTTON_FRIEND_3:
        FLASH_DBG(8, "MP_ONLINE_INV_FR_SEL3");
        SelectOne(event.m_unk_20);
        break;
    case BUTTON_FRIEND_4:
        FLASH_DBG(8, "MP_ONLINE_INV_FR_SEL4");
        SelectOne(event.m_unk_20);
        break;
    case BUTTON_FRIEND_5:
        FLASH_DBG(8, "MP_ONLINE_INV_FR_SEL5");
        SelectOne(event.m_unk_20);
        break;
    case BUTTON_FRIEND_6:
        FLASH_DBG(8, "MP_ONLINE_INV_FR_SEL6");
        SelectOne(event.m_unk_20);
        break;
    case BUTTON_PAGE_LEFT:
        FLASH_DBG(8, "MP_ONLINE_INV_FR_ARROW_LEFT");
        --m_unk_D4;
        ShowFriendsPage();
        GetFlashEventManager()->GetObject(event.m_unk_20)->SetState(0);
        DeselectOne();
        break;
    case BUTTON_PAGE_RIGHT:
        FLASH_DBG(8, "MP_ONLINE_INV_FR_ARROW_RIGHT");
        ++m_unk_D4;
        ShowFriendsPage();
        GetFlashEventManager()->GetObject(event.m_unk_20)->SetState(0);
        DeselectOne();
        break;
    case BUTTON_ACTION:
    {
        FLASH_DBG(8, "MP_ONLINE_INV_SCREEN_INVITE");
        char message[256];
        memset(message, 0, sizeof(message));
        XP_API_MEMSET(message, 0, sizeof(message));
        sprintf(message, "%s invite you to play game.", XPlayerManager::GetInstance()->pad_12);
        char *friendName = reinterpret_cast<char *>(XPlayerManager::GetInstance()->m_cglLive->m_glxPlayerUserFriend->GetName(m_unk_D0));
        XPlayerManager::GetInstance()->m_online->m_unk_8->SendOnlineMessage(friendName, 8, "Invite to play game", message, -1, false);
        FlashManager::GetInstance()->PushMenu("ConfrimForActionMenuState", false);
        FlashManager::GetInstance()->ConfrimForActionMenu()->SetConfirmActionType(20);
        FlashManager::GetInstance()->ConfrimForActionMenu()->ShowConfirmText();
        break;
    }
    case BUTTON_BACK:
        ClearScreen();
        m_unk_D4 = 0;
        VoxSoundManager::GetInstance()->Play("sfx_dealer_int_wrong_answer", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        FLASH_DBG(8, "BACK");
        FlashManager::GetInstance()->PopMenu(false);
        break;
    }
}

void OnlineInviteFriendsMenu::ShowFriendsPage()
{
    if (m_unk_D8 <= 0)
    {
        ClearScreen();
        FlashManager::GetInstance()->SetVisible("txt_pages_igmfiends", false, false);
        return;
    }

    if (m_unk_D4 >= m_unk_D8)
        m_unk_D4 = 0;
    else if (m_unk_D4 < 0)
        m_unk_D4 = m_unk_D8 - 1;

    ClearScreen();

    int first = m_unk_D4 * FRIENDS_PER_PAGE;
    if (first < XPlayerManager::GetInstance()->m_cglLive->m_glxPlayerUserFriend->GetFriendsCount())
    {
        FlashManager *flash = FlashManager::GetInstance();
        for (int i = first; i < first + FRIENDS_PER_PAGE; ++i)
        {
            if (i >= XPlayerManager::GetInstance()->m_cglLive->m_glxPlayerUserFriend->GetFriendsCount())
                break;

            int row = i % FRIENDS_PER_PAGE;
            m_unk_5C[row]->SetState(0);
            flash->SetText(m_unk_C4[row].m_unk_0.c_str(), reinterpret_cast<const char *>(XPlayerManager::GetInstance()->m_cglLive->m_glxPlayerUserFriend->GetName(i)), false);
            flash->SetVisible(m_unk_C4[row].m_unk_0.c_str(), true, false);
            flash->SetVisible(m_unk_C4[row].m_unk_8.c_str(), false, false);
            flash->SetVisible(m_unk_C4[row].m_unk_10.c_str(), false, false);
            flash->SetVisible(m_unk_C4[row].m_unk_C.c_str(), false, false);
            if (XPlayerManager::GetInstance()->m_cglLive->m_glxPlayerUserFriend->GetState(i) == 2)
                flash->SetVisible(m_unk_C4[row].m_unk_8.c_str(), true, false);
            else if (XPlayerManager::GetInstance()->m_cglLive->m_glxPlayerUserFriend->GetState(i) == 3)
                flash->SetVisible(m_unk_C4[row].m_unk_10.c_str(), true, false);
            else
                flash->SetVisible(m_unk_C4[row].m_unk_C.c_str(), true, false);

            char pageText[128];
            GXCharToChar(pageText, GetString(1039), false);
            char ofText[128];
            GXCharToChar(ofText, GetString(1038), false);
            if (m_unk_D8 != 0)
            {
                std::string text(pageText);
                text += " ";
                text += IntToString(m_unk_D4 + 1);
                text += " ";
                text += ofText;
                text += " ";
                text += IntToString(m_unk_D8);
                FlashManager::GetInstance()->SetText("txt_pages_igmfiends", text.c_str(), false);
                FlashManager::GetInstance()->SetVisible("txt_pages_igmfiends", true, false);
            }
            else
            {
                FlashManager::GetInstance()->SetVisible("txt_pages_igmfiends", false, false);
            }
        }
    }

    SelectOne(BUTTON_FRIEND_1);
    FocusButton(0);
    DoClickOnButton(m_unk_5C[0]);
}

void OnlineInviteFriendsMenu::SelectOne(int button)
{
    int index = GetSelectedFriendIndex(button);
    if (index == -1)
        return;

    int row = index % FRIENDS_PER_PAGE;
    if (index == m_unk_D0)
    {
        FLASH_DBG(8, "FRIEND %i DESELECTED! TO DO LOGIC!", index + 1);
        FlashManager::GetInstance()->SetVisible(m_unk_C4[row].m_unk_4.c_str(), false, false);
        m_unk_D0 = -1;
        GetFlashEventManager()->GetObject(BUTTON_ACTION)->SetState(1);
    }
    else
    {
        if (m_unk_D0 == -1)
        {
            FLASH_DBG(8, "FRIEND %i SELECTED! TO DO LOGIC!", index + 1);
            FlashManager::GetInstance()->SetVisible(m_unk_C4[row].m_unk_4.c_str(), true, false);
            m_unk_D0 = index;
        }
        else
        {
            int previousRow = m_unk_D0 % FRIENDS_PER_PAGE;
            FLASH_DBG(8, "FRIEND %i DESELECTED! TO DO LOGIC!", m_unk_D0 + 1);
            FLASH_DBG(8, "FRIEND %i SELECTED! TO DO LOGIC!", index + 1);
            FlashManager::GetInstance()->SetVisible(m_unk_C4[row].m_unk_4.c_str(), true, false);
            FlashManager::GetInstance()->SetVisible(m_unk_C4[previousRow].m_unk_4.c_str(), false, false);
            m_unk_D0 = index;
        }
        GetFlashEventManager()->GetObject(BUTTON_ACTION)->SetState(0);
    }
}

int OnlineInviteFriendsMenu::GetSelectedFriendIndex(int button)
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
        int index = row + m_unk_D4 * FRIENDS_PER_PAGE;
        if (index > -1 && index < XPlayerManager::GetInstance()->m_cglLive->m_glxPlayerUserFriend->GetFriendsCount())
            return index;
    }
    return -1;
}

void OnlineInviteFriendsMenu::FocusUpperControl()
{
    int next;
    if (m_unk_B0 == m_unk_A4 || m_unk_A4 == ACTION_INDEX)
    {
        int page = m_unk_D4;
        next = FRIENDS_PER_PAGE - 1;
        if (m_unk_D8 == page + 1)
            next = XPlayerManager::GetInstance()->m_cglLive->m_glxPlayerUserFriend->GetFriendsCount() - page * FRIENDS_PER_PAGE - 1;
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

void OnlineInviteFriendsMenu::FocusLowerControl()
{
    int next = m_unk_A4;
    if (next < FRIENDS_PER_PAGE)
    {
        ++next;
        if (next + m_unk_D4 * FRIENDS_PER_PAGE >= XPlayerManager::GetInstance()->m_cglLive->m_glxPlayerUserFriend->GetFriendsCount())
            next = ACTION_INDEX;
    }
    if (next == ACTION_INDEX && m_unk_5C[ACTION_INDEX]->m_unk_4 != 0)
        next = m_unk_B0;

    if (m_unk_A4 != next)
        FocusButton(next);
}

void OnlineInviteFriendsMenu::LostFocus()
{
    MenuState::LostFocus();
    FlashManager::GetInstance()->SetVisible("widgetIGM", false, false);
    GetFlashEventManager()->RemoveAllObjects();
    GetFlashEventManager()->SetHandler(NULL);
}

void OnlineInviteFriendsMenu::FocusLeftControl()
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

void OnlineInviteFriendsMenu::FocusRightControl()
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

void OnlineInviteFriendsMenu::Update()
{
    MenuState::Update();
}

std::string OnlineInviteFriendsMenu::IntToString(int value)
{
    char text[50];
    sprintf(text, "%d", value);
    return std::string(text);
}

template<typename T, typename U> inline bool hIsLess(T a, U b) { return a < b; }

void OnlineInviteFriendsMenu::ClearScreen()
{
    FlashManager *flash = FlashManager::GetInstance();
    for (int i = 0; hIsLess(i, m_unk_C4.size()); ++i)
    {
        const char *const spot = m_unk_C4[i].m_unk_0.c_str();
        flash->SetVisible(spot, false, false);
        flash->SetVisible(m_unk_C4[i].m_unk_4.c_str(), false, false);
        flash->SetVisible(m_unk_C4[i].m_unk_8.c_str(), false, false);
        flash->SetVisible(m_unk_C4[i].m_unk_C.c_str(), false, false);
    }

    for (int i = 0; i < m_unk_5C.size(); ++i)
    {
        if (m_unk_5C[i]->m_unk_8 >= BUTTON_FRIEND_1 && m_unk_5C[i]->m_unk_8 <= BUTTON_FRIEND_6)
            m_unk_5C[i]->SetState(4);
    }
}

void OnlineInviteFriendsMenu::DeterminePageCount()
{
    m_unk_D8 = 0;
    int friendCount = XPlayerManager::GetInstance()->m_cglLive->m_glxPlayerUserFriend->GetFriendsCount();
    if (friendCount > 0)
    {
        int pages = friendCount / FRIENDS_PER_PAGE;
        if (friendCount % FRIENDS_PER_PAGE != 0)
            ++pages;
        m_unk_D8 = pages;
    }

    if (m_unk_D8 > 1)
    {
        for (int i = 0; i < m_unk_5C.size(); ++i)
        {
            if (m_unk_5C[i]->m_unk_8 == BUTTON_PAGE_LEFT || m_unk_5C[i]->m_unk_8 == BUTTON_PAGE_RIGHT)
            {
                m_unk_5C[i]->SetState(1);
                m_unk_5C[i]->SetState(0);
            }
        }
    }
}

void OnlineInviteFriendsMenu::DeselectOne()
{
    if (m_unk_D0 != -1)
    {
        FLASH_DBG(8, "FRIEND %i DESELECTED! TO DO LOGIC!", m_unk_D0 + 1);
        m_unk_D0 = -1;
    }
    else
    {
        FLASH_DBG(8, "NO FRIEND DESELECTED! TO DO LOGIC!");
    }
    GetFlashEventManager()->GetObject(BUTTON_ACTION)->SetState(1);
}

bool OnlineInviteFriendsMenu::Notify(const MenuWidget *, int)
{
    return true;
}

}
