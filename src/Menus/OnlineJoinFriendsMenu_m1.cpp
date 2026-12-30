#include "Menus/OnlineJoinFriendsMenu.h"
#include "game/Application.h"
#include "game/CGLLive.h"
#include "game/CLobbyParameterAndQuery.h"
#include "game/CLobbySkin.h"
#include "game/CStrings.h"
#include "game/FlashEventManager.h"
#include "game/FlashEventableObject.h"
#include "game/FlashManager.h"
#include "game/GLXPlayerUserFriend.h"
#include "game/XPlayerManager.h"
#include "game/_ROOM_INFO.h"
#include "game/sFieldData.h"
#include "game/sFriendData.h"

extern "C" int XP_API_STRCMP(const char *, const char *);
extern void GXCharToChar(char *, const char *, bool);
void FLASH_DBG(int, char *, ...);

static FlashEventManager *GetFlashEventManager()
{
    return FlashManager::GetInstance()->GetEvManager();
}

namespace Menus {

void OnlineJoinFriendsMenu::SelectOne(int id)
{
    int slot;
    switch (id) {
    case 0x1b7: slot = 0; break;
    case 0x1b8: slot = 1; break;
    case 0x1b9: slot = 2; break;
    case 0x1ba: slot = 3; break;
    case 0x1bb: slot = 4; break;
    case 0x1bc: slot = 5; break;
    default:
        return;
    }

    unsigned int wrappedSelected =
        static_cast<unsigned int>(m_unk_EC) * 6u +
        static_cast<unsigned int>(slot);
    if (wrappedSelected >= 0x80000000u)
        return;
    unsigned int friendCount =
        static_cast<unsigned int>(m_unk_C4.end() - m_unk_C4.begin());
    if (wrappedSelected >= friendCount)
        return;
    int selectedIndex = static_cast<int>(wrappedSelected);
    int selectedNumber = static_cast<int>(wrappedSelected + 1u);

    int selectedFieldIndex = m_unk_C4[selectedIndex].m_unk_8;
    if (selectedIndex == m_unk_E8) {
        FLASH_DBG(8, "FRIEND %i DESELECTED! TO DO LOGIC!", selectedNumber);
        if (static_cast<unsigned int>(selectedFieldIndex) >= m_unk_D0.size())
            return;
        FlashManager::GetInstance()->SetVisible(
            m_unk_D0[selectedFieldIndex].m_unk_4.c_str(), false, false);
        m_unk_E8 = -1;
        GetFlashEventManager()->GetObject(0x1bd)->SetState(1);
        return;
    }

    if (m_unk_E8 == -1) {
        FLASH_DBG(8, "FRIEND %i SELECTED! TO DO LOGIC!", selectedNumber);
        if (static_cast<unsigned int>(selectedFieldIndex) >= m_unk_D0.size())
            return;
        FlashManager::GetInstance()->SetVisible(
            m_unk_D0[selectedFieldIndex].m_unk_4.c_str(), true, false);
        m_unk_E8 = selectedIndex;
    } else {
        int previous = m_unk_E8;
        int previousNumber = static_cast<int>(static_cast<unsigned int>(previous) + 1u);
        int previousFieldIndex = m_unk_C4[previous].m_unk_8;
        FLASH_DBG(8, "FRIEND %i DESELECTED! TO DO LOGIC!", previousNumber);
        FLASH_DBG(8, "FRIEND %i SELECTED! TO DO LOGIC!", selectedNumber);
        if (static_cast<unsigned int>(selectedFieldIndex) >= m_unk_D0.size())
            return;
        FlashManager::GetInstance()->SetVisible(
            m_unk_D0[selectedFieldIndex].m_unk_4.c_str(), true, false);
        FlashManager::GetInstance()->SetVisible(
            m_unk_D0[previousFieldIndex].m_unk_4.c_str(), false, false);
        m_unk_E8 = selectedIndex;
    }

    if (m_unk_C4[m_unk_E8].m_unk_C != -1)
        GetFlashEventManager()->GetObject(0x1bd)->SetState(0);
    else
        GetFlashEventManager()->GetObject(0x1bd)->SetState(1);
}

int OnlineJoinFriendsMenu::ShowFriendsPage()
{
    if (m_unk_F0 <= 0) {
        ClearScreen();
        FlashManager::GetInstance()->SetVisible("txt_pages_fiends", false, false);
        return 0;
    }

    if (m_unk_EC >= m_unk_F0)
        m_unk_EC = 0;
    else if (m_unk_EC < 0)
        m_unk_EC = m_unk_F0 - 1;

    ClearScreen();

    int firstIndex = m_unk_EC * 6;
    if (firstIndex < static_cast<int>(m_unk_C4.size())) {
        FlashManager *flash = FlashManager::GetInstance();
        int endIndex = firstIndex + 6;
        for (int index = firstIndex; index != endIndex; ++index) {
            if (index >= static_cast<int>(m_unk_C4.size()))
                break;

            int fieldIndex = m_unk_C4[index].m_unk_8;
            m_unk_5C[fieldIndex]->SetState(0);
            flash->SetText(m_unk_D0[fieldIndex].m_unk_0.c_str(),
                           m_unk_C4[index].m_unk_0.c_str(), false);
            flash->SetVisible(m_unk_D0[fieldIndex].m_unk_0.c_str(), true, false);
            if (m_unk_C4[index].m_unk_4)
                flash->SetVisible(m_unk_D0[fieldIndex].m_unk_4.c_str(), true, false);
            if (m_unk_C4[index].m_unk_5[0])
                flash->SetVisible(m_unk_D0[fieldIndex].m_unk_8.c_str(), true, false);
            else
                flash->SetVisible(m_unk_D0[fieldIndex].m_unk_C.c_str(), true, false);

            CStrings *strings = Application::GetInstance()->m_unk_44;
            char pageText[128];
            GXCharToChar(pageText, strings->m_unk_0 + strings->m_unk_4[0x103c / 4], false);
            strings = Application::GetInstance()->m_unk_44;
            char ofText[128];
            GXCharToChar(ofText, strings->m_unk_0 + strings->m_unk_4[0x1038 / 4], false);

            if (m_unk_F0 > 0) {
                std::string text(pageText);
                text.append(" ");
                text.append(IntToString(m_unk_EC + 1));
                text.append(" ");
                text.append(ofText);
                text.append(" ");
                text.append(IntToString(m_unk_F0));
                FlashManager::GetInstance()->SetText("txt_pages_fiends", text.c_str(), false);
                FlashManager::GetInstance()->SetVisible("txt_pages_fiends", true, false);
            } else {
                FlashManager::GetInstance()->SetVisible("txt_pages_fiends", false, false);
            }
        }
    }

    SelectOne(0x1b7);
    FocusButton(0);
    DoClickOnButton(m_unk_5C[0]);
    return 0;
}

void OnlineJoinFriendsMenu::Update()
{
    MenuState::Update();
    if (MenuState::UpdateLobbyConnectionStatus() || m_unk_F4)
        return;

    if (!XPlayerManager::Singleton)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0xc9,
               "../../src/IO/Network/XPlayerManager/XPlayerManager.h");
    if (XPlayerManager::Singleton->m_unk_4->m_unk_158 <= 0)
        return;

    for (int i = 0;; ++i) {
        if (!XPlayerManager::Singleton)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0xc9,
                   "../../src/IO/Network/XPlayerManager/XPlayerManager.h");
        if (XPlayerManager::Singleton->m_cglLive->m_glxPlayerUserFriend->GetFriendsCount() <= i)
            break;

        if (!XPlayerManager::Singleton)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0xc9,
                   "../../src/IO/Network/XPlayerManager/XPlayerManager.h");
        const char *name = reinterpret_cast<const char *>(
            XPlayerManager::Singleton->m_cglLive->m_glxPlayerUserFriend->GetName(i));
        for (int j = 0;; ++j) {
            if (!XPlayerManager::Singleton)
                printf("assert %s failed(%d) %s\n", "0 != Singleton", 0xc9,
                       "../../src/IO/Network/XPlayerManager/XPlayerManager.h");
            if (j >= XPlayerManager::Singleton->m_unk_4->m_unk_158)
                break;
            if (XP_API_STRCMP(
                    name, XPlayerManager::Singleton->m_unk_4->m_unk_150[j]->m_unk_4) == 0) {
                m_unk_C4[i].m_unk_5[0] = true;
                m_unk_C4[i].m_unk_C = j;
                break;
            }
        }
    }

    ShowFriendsPage();
    m_unk_F4 = true;
}

void OnlineJoinFriendsMenu::GotFocus()
{
    MenuState::GotFocus();
    GetFlashEventManager()->SetHandler(this);
    FlashManager::GetInstance()->SetVisible("txt_pages_fiends", true, false);

    CStrings *strings = Application::GetInstance()->m_unk_44;
    char title[512];
    GXCharToChar(title, strings->m_unk_0 + strings->m_unk_4[0x1430 / 4], false);
    bool isLang9 = Application::GetInstance()->m_unk_88 == 9;
    FlashManager::GetInstance()->SetText("txt_title_invite", title, false, isLang9);

    if (!XPlayerManager::Singleton)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0xc9,
               "../../src/IO/Network/XPlayerManager/XPlayerManager.h");
    if (XPlayerManager::Singleton->m_unk_4->m_lobbyParameterAndQuery) {
        delete XPlayerManager::Singleton->m_unk_4->m_lobbyParameterAndQuery;
        if (!XPlayerManager::Singleton)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0xc9,
                   "../../src/IO/Network/XPlayerManager/XPlayerManager.h");
        XPlayerManager::Singleton->m_unk_4->m_lobbyParameterAndQuery = 0;
    }

    if (!XPlayerManager::Singleton)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0xc9,
               "../../src/IO/Network/XPlayerManager/XPlayerManager.h");
    CLobbySkin *lobbySkin = XPlayerManager::Singleton->m_unk_4;
    lobbySkin->m_lobbyParameterAndQuery = new CLobbyParameterAndQuery();

    if (!XPlayerManager::Singleton)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0xc9,
               "../../src/IO/Network/XPlayerManager/XPlayerManager.h");
    XPlayerManager::Singleton->m_unk_4->SetOnlineState(LOBBY_STATE_7, LOBBY_STATE_3);

    if (!XPlayerManager::Singleton)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0xc9,
               "../../src/IO/Network/XPlayerManager/XPlayerManager.h");
    XPlayerManager::Singleton->m_unk_4->IsHandleEventFilterRoom_Friend(1);

    m_unk_C4.clear();
    for (int i = 0;; ++i) {
        if (!XPlayerManager::Singleton)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0xc9,
                   "../../src/IO/Network/XPlayerManager/XPlayerManager.h");
        if (XPlayerManager::Singleton->m_cglLive->m_glxPlayerUserFriend->GetFriendsCount() <= i)
            break;

        if (!XPlayerManager::Singleton)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0xc9,
                   "../../src/IO/Network/XPlayerManager/XPlayerManager.h");
        sFriendData friendData;
        friendData.m_unk_0 = reinterpret_cast<const char *>(
            XPlayerManager::Singleton->m_cglLive->m_glxPlayerUserFriend->GetName(i));
        friendData.m_unk_4 = false;
        friendData.m_unk_5[0] = false;
        friendData.m_unk_8 = i % 6;
        friendData.m_unk_C = -1;
        m_unk_C4.push_back(friendData);
    }

    m_unk_F4 = false;

    for (unsigned int i = 0; i < m_unk_5C.size(); ++i) {
        FlashEventableObject *object = m_unk_5C[i];
        if (object->m_unk_8 == 0x1be || object->m_unk_8 == 0x1bf)
            object->SetState(4);
    }

    m_unk_E8 = -1;
    GetFlashEventManager()->GetObject(0x1bd)->SetState(1);
    DeterminePageCount();
    ShowFriendsPage();
}

}
