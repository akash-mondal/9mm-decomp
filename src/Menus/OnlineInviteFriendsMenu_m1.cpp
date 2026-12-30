#include "Menus/OnlineInviteFriendsMenu.h"
#include "Menus/ConfrimForActionMenuState.h"
#include "game/Application.h"
#include "game/CGLLive.h"
#include "game/COnline.h"
#include "game/CStrings.h"
#include "game/FlashEventManager.h"
#include "game/FlashEventableObject.h"
#include "game/FlashManager.h"
#include "game/GLXPlayerMessage.h"
#include "game/GLXPlayerUserFriend.h"
#include "game/SEventInfo.h"
#include "game/VoxSoundManager.h"
#include "game/XPlayerManager.h"
#include "game/sInviteFieldData.h"
#include "glitch/core/vector3d.h"
#include <cstdio>
#include <cstring>

extern FlashEventManager *fn_00179ea4(); // file-local GetFlashEventManager()
extern void fn_00443bc4(int level, char *fmt, ...); // FLASH_DBG thunk
#define GetFlashEventManager fn_00179ea4
#define FLASH_DBG fn_00443bc4
extern void GXCharToChar(char *dst, const char *src, bool flag);
extern "C" void XP_API_MEMSET(void *ptr, int val, unsigned int size);

namespace Menus {

void OnlineInviteFriendsMenu::SelectOne(int id)
{
    int index = GetSelectedFriendIndex(id);
    if (index == -1) {
        return;
    }

    int slot = index % 6;
    if (index == m_unk_D0) {
        FLASH_DBG(8, const_cast<char *>("FRIEND %i DESELECTED! TO DO LOGIC!"), index + 1);
        FlashManager::GetInstance()->SetVisible(m_unk_C4[slot].m_unk_4.c_str(), false, false);
        m_unk_D0 = -1;
        GetFlashEventManager()->GetObject(0x1b2)->SetState(1);
        return;
    }

    if (m_unk_D0 == -1) {
        FLASH_DBG(8, const_cast<char *>("FRIEND %i SELECTED! TO DO LOGIC!"), index + 1);
        FlashManager::GetInstance()->SetVisible(m_unk_C4[slot].m_unk_4.c_str(), true, false);
        m_unk_D0 = index;
    } else {
        FLASH_DBG(8, const_cast<char *>("FRIEND %i DESELECTED! TO DO LOGIC!"), m_unk_D0 + 1);
        FLASH_DBG(8, const_cast<char *>("FRIEND %i SELECTED! TO DO LOGIC!"), index + 1);
        FlashManager::GetInstance()->SetVisible(m_unk_C4[slot].m_unk_4.c_str(), true, false);
        FlashManager::GetInstance()->SetVisible(m_unk_C4[m_unk_D0 % 6].m_unk_4.c_str(), false, false);
        m_unk_D0 = index;
    }

    GetFlashEventManager()->GetObject(0x1b2)->SetState(0);
}

void OnlineInviteFriendsMenu::HandleEvent(const SEventInfo &ev)
{
    if (!m_eventInfo.m_unk_4 && ev.m_unk_C == 2) {
        m_eventInfo = ev;
    }
    m_eventInfo.m_unk_4 = 0;

    if (ev.m_unk_C != 2) {
        return;
    }

    switch (ev.m_unk_20) {
    case 0x14: {
        ClearScreen();
        m_unk_D4 = 0;
        glitch::core::vector3df zero(0.0f, 0.0f, 0.0f);
        if (!VoxSoundManager::Singleton) {
            std::printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x3d, "../../src/IO/Audio/VoxSoundManager.h");
        }
        VoxSoundManager::Singleton->Play("sfx_dealer_int_wrong_answer", zero, 0, false);
        FLASH_DBG(8, const_cast<char *>("BACK"));
        FlashManager::GetInstance()->PopMenu(false);
        break;
    }
    case 0x1ac:
        FLASH_DBG(8, const_cast<char *>("MP_ONLINE_INV_FR_SEL1"));
        SelectOne(ev.m_unk_20);
        break;
    case 0x1ad:
        FLASH_DBG(8, const_cast<char *>("MP_ONLINE_INV_FR_SEL2"));
        SelectOne(ev.m_unk_20);
        break;
    case 0x1ae:
        FLASH_DBG(8, const_cast<char *>("MP_ONLINE_INV_FR_SEL3"));
        SelectOne(ev.m_unk_20);
        break;
    case 0x1af:
        FLASH_DBG(8, const_cast<char *>("MP_ONLINE_INV_FR_SEL4"));
        SelectOne(ev.m_unk_20);
        break;
    case 0x1b0:
        FLASH_DBG(8, const_cast<char *>("MP_ONLINE_INV_FR_SEL5"));
        SelectOne(ev.m_unk_20);
        break;
    case 0x1b1:
        FLASH_DBG(8, const_cast<char *>("MP_ONLINE_INV_FR_SEL6"));
        SelectOne(ev.m_unk_20);
        break;
    case 0x1b2: {
        FLASH_DBG(8, const_cast<char *>("MP_ONLINE_INV_SCREEN_INVITE"));
        char msg[256];
        std::memset(msg, 0, sizeof(msg));
        XP_API_MEMSET(msg, 0, sizeof(msg));
        if (!XPlayerManager::Singleton) {
            std::printf("assert %s failed(%d) %s\n", "0 != Singleton", 0xc9, "../../src/IO/Network/XPlayerManager/XPlayerManager.h");
        }
        std::sprintf(msg, "%s invite you to play game.", XPlayerManager::Singleton->pad_12);
        int selected = m_unk_D0;
        if (!XPlayerManager::Singleton) {
            std::printf("assert %s failed(%d) %s\n", "0 != Singleton", 0xc9, "../../src/IO/Network/XPlayerManager/XPlayerManager.h");
        }
        wchar_t *friendName = XPlayerManager::Singleton->m_cglLive->m_glxPlayerUserFriend->GetName(selected);
        if (!XPlayerManager::Singleton) {
            std::printf("assert %s failed(%d) %s\n", "0 != Singleton", 0xc9, "../../src/IO/Network/XPlayerManager/XPlayerManager.h");
        }
        static_cast<GLXPlayerMessage *>(XPlayerManager::Singleton->m_online->m_unk_8)->SendOnlineMessage(
            reinterpret_cast<char *>(friendName), 8, const_cast<char *>("Invite to play game"), msg, -1, false);
        FlashManager::GetInstance()->PushMenu("ConfrimForActionMenuState", false);
        FlashManager::GetInstance()->ConfrimForActionMenu()->SetConfirmActionType(0x14);
        FlashManager::GetInstance()->ConfrimForActionMenu()->ShowConfirmText();
        break;
    }
    case 0x1b3:
        FLASH_DBG(8, const_cast<char *>("MP_ONLINE_INV_FR_ARROW_LEFT"));
        --m_unk_D4;
        ShowFriendsPage();
        GetFlashEventManager()->GetObject(ev.m_unk_20)->SetState(0);
        DeselectOne();
        break;
    case 0x1b4:
        FLASH_DBG(8, const_cast<char *>("MP_ONLINE_INV_FR_ARROW_RIGHT"));
        ++m_unk_D4;
        ShowFriendsPage();
        GetFlashEventManager()->GetObject(ev.m_unk_20)->SetState(0);
        DeselectOne();
        break;
    default:
        break;
    }
}

void OnlineInviteFriendsMenu::GotFocus()
{
    MenuState::GotFocus();
    FlashManager::GetInstance()->SetVisible("widgetIGM", true, false);
    FlashManager::GetInstance()->SetVisible("mc_tigmfriends", true, false);
    FlashManager::GetInstance()->SetVisible("txt_pages_igmfiends", true, false);
    FlashManager::GetInstance()->SetVisible("txt_pages_invitedfiends", true, false);

    CStrings *strings = Application::GetInstance()->m_unk_44;
    char title[1024];
    GXCharToChar(title, strings->m_unk_0 + strings->m_unk_4[0x100], false);
    bool isLang9 = (Application::GetInstance()->m_unk_88 == 9);
    FlashManager::GetInstance()->SetText("txt_igm_invite_title", title, false, isLang9);
    FlashManager::GetInstance()->SetVisible("txt_igm_invite_title", true, false);

    if (!XPlayerManager::Singleton) {
        std::printf("assert %s failed(%d) %s\n", "0 != Singleton", 0xc9, "../../src/IO/Network/XPlayerManager/XPlayerManager.h");
    }
    XPlayerManager::Singleton->m_cglLive->m_glxPlayerUserFriend->GetFriendsCount();

    for (unsigned int i = 0; i < m_unk_5C.size(); ++i) {
        FlashEventableObject *obj = m_unk_5C[i];
        int objId = obj->m_unk_8;
        if (objId == 0x1b3 || objId == 0x1b4) {
            obj->SetState(4);
        } else if (objId == 0x1b2) {
            obj->SetState(1);
        }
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

}
