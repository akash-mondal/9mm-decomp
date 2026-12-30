#include "Menus/OnlineInviteFriendsMenu.h"
#include "game/CGLLive.h"
#include "game/FlashEventManager.h"
#include "game/FlashEventableObject.h"
#include "game/FlashManager.h"
#include "game/GLXPlayerUserFriend.h"
#include "game/XPlayerManager.h"
#include "game/sInviteFieldData.h"
#include <cstdio>

extern FlashEventManager *fn_00179ea4();
extern void fn_00443bc4(int, char *, ...);

namespace Menus {

bool OnlineInviteFriendsMenu::Notify(const MenuWidget *, int)
{
    return true;
}

void OnlineInviteFriendsMenu::DeselectOne()
{
    if (m_unk_D0 != -1) {
        fn_00443bc4(8, const_cast<char *>("FRIEND %i DESELECTED! TO DO LOGIC!"), m_unk_D0 + 1);
        m_unk_D0 = -1;
    } else {
        fn_00443bc4(8, const_cast<char *>("NO FRIEND DESELECTED! TO DO LOGIC!"));
    }

    fn_00179ea4()->GetObject(0x1b2)->SetState(1);
}

void OnlineInviteFriendsMenu::DeterminePageCount()
{
    m_unk_D8 = 0;

    if (!XPlayerManager::Singleton) {
        std::printf("assert %s failed(%d) %s\n", "0 != Singleton", 0xc9,
                    "../../src/IO/Network/XPlayerManager/XPlayerManager.h");
    }

    int friendsCount = XPlayerManager::Singleton->m_cglLive->m_glxPlayerUserFriend->GetFriendsCount();
    if (friendsCount > 0) {
        m_unk_D8 = friendsCount / 6 + (friendsCount % 6 != 0);
    }

    if (m_unk_D8 > 1) {
        for (size_t i = 0; i < m_unk_5C.size(); ++i) {
            FlashEventableObject *object = m_unk_5C[i];
            if (object->m_unk_8 == 0x1b3 || object->m_unk_8 == 0x1b4) {
                object->SetState(1);
                m_unk_5C[i]->SetState(0);
            }
        }
    }
}

void OnlineInviteFriendsMenu::ClearScreen()
{
    FlashManager *flashManager = FlashManager::GetInstance();

    for (size_t i = 0; i < m_unk_C4.size(); ++i) {
        sInviteFieldData &field = m_unk_C4[i];
        flashManager->SetVisible(field.m_unk_0.c_str(), false, false);
        flashManager->SetVisible(field.m_unk_4.c_str(), false, false);
        flashManager->SetVisible(field.m_unk_8.c_str(), false, false);
        flashManager->SetVisible(field.m_unk_C.c_str(), false, false);
    }

    for (size_t i = 0; i < m_unk_5C.size(); ++i) {
        FlashEventableObject *object = m_unk_5C[i];
        if (object->m_unk_8 >= 0x1ac && object->m_unk_8 <= 0x1b1) {
            object->SetState(4);
        }
    }
}

std::string OnlineInviteFriendsMenu::IntToString(int value)
{
    char text[50];
    std::sprintf(text, "%d", value);
    return std::string(text);
}

void OnlineInviteFriendsMenu::Update()
{
    MenuState::Update();
}

void OnlineInviteFriendsMenu::FocusRightControl()
{
    if (static_cast<unsigned int>(m_unk_A4) < 6) {
        DoClickOnButton(fn_00179ea4()->GetObject(0x1b4));
        return;
    }

    int button = m_unk_B0;
    if (button != m_unk_A4 || m_unk_5C[6]->m_unk_4 != 0) {
        if (m_unk_A4 != 6) {
            return;
        }
    } else {
        button = 6;
    }

    if (button != m_unk_A4) {
        FocusButton(button);
    }
}

void OnlineInviteFriendsMenu::FocusLeftControl()
{
    if (static_cast<unsigned int>(m_unk_A4) < 6) {
        DoClickOnButton(fn_00179ea4()->GetObject(0x1b3));
        return;
    }

    int button = m_unk_B0;
    if (button != m_unk_A4 || m_unk_5C[6]->m_unk_4 != 0) {
        if (m_unk_A4 != 6) {
            return;
        }
    } else {
        button = 6;
    }

    if (button != m_unk_A4) {
        FocusButton(button);
    }
}

void OnlineInviteFriendsMenu::LostFocus()
{
    MenuState::LostFocus();
    FlashManager::GetInstance()->SetVisible("widgetIGM", false, false);
    fn_00179ea4()->RemoveAllObjects();
    fn_00179ea4()->SetHandler(0);
}

void OnlineInviteFriendsMenu::FocusLowerControl()
{
    int button = m_unk_A4;

    if (m_unk_A4 <= 5) {
        button = m_unk_A4 + 1;
        if (!XPlayerManager::Singleton) {
            std::printf("assert %s failed(%d) %s\n", "0 != Singleton", 0xc9,
                        "../../src/IO/Network/XPlayerManager/XPlayerManager.h");
        }

        int friendsCount = XPlayerManager::Singleton->m_cglLive->m_glxPlayerUserFriend->GetFriendsCount();
        if (button + m_unk_D4 * 6 >= friendsCount) {
            button = 6;
        }
    }

    if (button == 6 && m_unk_5C[6]->m_unk_4 != 0) {
        button = m_unk_B0;
    }

    if (m_unk_A4 != button) {
        FocusButton(button);
    }
}

void OnlineInviteFriendsMenu::FocusUpperControl()
{
    int button = m_unk_A4 - 1;
    if (button < 0) {
        button = 0;
    }

    if (m_unk_B0 == m_unk_A4 || m_unk_A4 == 6) {
        button = 5;
        if (m_unk_D8 == m_unk_D4 + 1) {
            if (!XPlayerManager::Singleton) {
                std::printf("assert %s failed(%d) %s\n", "0 != Singleton", 0xc9,
                            "../../src/IO/Network/XPlayerManager/XPlayerManager.h");
            }

            int friendsCount = XPlayerManager::Singleton->m_cglLive->m_glxPlayerUserFriend->GetFriendsCount();
            button = friendsCount - m_unk_D4 * 6 - 1;
        }
    }

    if (m_unk_A4 != button) {
        FocusButton(button);
    }
}

int OnlineInviteFriendsMenu::GetSelectedFriendIndex(int button)
{
    int slot;
    switch (button) {
    case 0x1ac:
        slot = 0;
        break;
    case 0x1ad:
        slot = 1;
        break;
    case 0x1ae:
        slot = 2;
        break;
    case 0x1af:
        slot = 3;
        break;
    case 0x1b0:
        slot = 4;
        break;
    case 0x1b1:
        slot = 5;
        break;
    default:
        return -1;
    }

    int index = slot + m_unk_D4 * 6;
    if (index < 0) {
        return -1;
    }

    if (!XPlayerManager::Singleton) {
        std::printf("assert %s failed(%d) %s\n", "0 != Singleton", 0xc9,
                    "../../src/IO/Network/XPlayerManager/XPlayerManager.h");
    }

    int friendsCount = XPlayerManager::Singleton->m_cglLive->m_glxPlayerUserFriend->GetFriendsCount();
    if (index >= friendsCount) {
        return -1;
    }

    return index;
}

OnlineInviteFriendsMenu::~OnlineInviteFriendsMenu()
{
}

}
