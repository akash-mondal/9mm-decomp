#include "Menus/MpInGameMenu.h"
#include "Menus/ConfrimForActionMenuState.h"
#include "game/Application.h"
#include "game/CStrings.h"
#include "game/FlashButton.h"
#include "game/FlashDeathMatchTable.h"
#include "game/FlashEventManager.h"
#include "game/FlashManager.h"
#include "game/GS_EndMultiplayer.h"
#include "game/MpManager.h"

void GXCharToChar(char *dst, const char *src, bool flag);

namespace Menus {
void MakeMultiplayerSummary(int level, bool online);
}

static __attribute__((noinline)) FlashEventManager *GetFlashEventManager()
{
    return FlashManager::GetInstance()->GetEvManager();
}

static __attribute__((always_inline)) inline bool CheckAlreadyFriend(const std::string &name)
{
    return FlashManager::GetInstance()->ConfrimForActionMenu()->AlreadyFriend(name.c_str());
}

static __attribute__((always_inline)) inline void SetFriendName(const std::string &name)
{
    FlashManager::GetInstance()->ConfrimForActionMenu()->SetAddFriendName(name);
}

namespace Menus {

__attribute__((optnone))
MpInGameMenu::MpInGameMenu()
    : MenuState("MpInGameMenu"),
      m_unk_CC(false),
      m_flashCharacter("txt_addfriend_textbox", false)
{
    m_unk_90.push_back(7);
    m_unk_90.push_back(0x14);
    m_unk_5C.push_back(new FlashButton("btn_resume", 0xfa, "txt_resume", 0x306, true, false));

    if (!MpManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 110,
               "../../src/MultiplayerManager/MpManager.h");
    }
    if (MpManager::Singleton->IsOnline()) {
        m_unk_5C.push_back(new FlashButton(
            "btn_invitefriends", 0xf7, "txt_invitefriends", 0x1c8, true, false));
        m_unk_C8 = static_cast<int>(m_unk_5C.size()) - 1;
    }

    m_unk_5C.push_back(new FlashButton("btn_shop", 0x67, "txt_shop", 0x386, true, false));
    m_unk_5C.push_back(new FlashButton("btn_options", 0x18, "txt_options", 0x30a, false, false));
    m_unk_5C.push_back(new FlashButton("btn_armory", 0xf6, "txt_armory", 0x309, false, false));
    m_unk_5C.push_back(new FlashButton(
        "btn_maimmenu_igm", 0x62, "txt_mainmenu_igm", 0x535, true, false));

    m_flashDeathMatchTable = new FlashDeathMatchTable("tdm", 0xf9, 0xc, false);
    m_unk_5C.push_back(m_flashDeathMatchTable);
}

__attribute__((optnone)) void MpInGameMenu::Update()
{
    MenuState::Update();
    m_flashDeathMatchTable->UpdateTimeLeft();

    const int endMultiplayerStateKind = 0xc;
    if (Application::GetInstance()->m_gxStateStack.CurrentState()->isKindOf(endMultiplayerStateKind) &&
        !m_unk_CC) {
        m_unk_CC = true;
        if (!MpManager::Singleton) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 110,
                   "../../src/MultiplayerManager/MpManager.h");
        }

        if (MpManager::Singleton->IsOnline()) {
            for (unsigned int i = 0; i < m_unk_5C.size(); ++i) {
                m_unk_5C[i]->SetEnable(false);
                m_flashCharacter.SetVisible(false);
                FlashManager::GetInstance()->SetVisible("txt_syncing_please_wait", true, false);

                char buffer[1024];
                CStrings *strings = Application::GetInstance()->m_unk_44;
                GXCharToChar(buffer, strings->m_unk_0 + strings->m_unk_4[0x1514 / 4], false);
                FlashManager::GetInstance()->SetText("txt_syncing_please_wait", buffer, false);
            }
        } else {
            for (unsigned int i = 0; i < m_unk_5C.size(); ++i) {
                m_unk_5C[i]->SetEnable(false);
            }
        }
    } else if (Application::GetInstance()->m_gxStateStack.CurrentState()->isKindOf(endMultiplayerStateKind) &&
               m_unk_CC) {
        GS_EndMultiplayer *state = static_cast<GS_EndMultiplayer *>(
            Application::GetInstance()->m_gxStateStack.CurrentState());
        if (state->GetTimer() <= 0) {
            if (!MpManager::Singleton) {
                printf("assert %s failed(%d) %s\n", "0 != Singleton", 110,
                       "../../src/MultiplayerManager/MpManager.h");
            }
            MpManager::Singleton->MP_EndCommunication();
            if (!MpManager::Singleton) {
                printf("assert %s failed(%d) %s\n", "0 != Singleton", 110,
                       "../../src/MultiplayerManager/MpManager.h");
            }
            MakeMultiplayerSummary(MpManager::Singleton->m_unk_8, true);
            FlashManager::GetInstance()->PushMenu("IgmSummaryScreen", false);
        }
    }

    if (m_flashDeathMatchTable && m_flashDeathMatchTable->m_unk_C8) {
        m_flashDeathMatchTable->m_unk_C8 = false;
        FlashManager::GetInstance()->PushMenu("ConfrimForActionMenuState", false);

        std::string friendName = m_flashDeathMatchTable->GetAddFriendName();
        bool alreadyFriend = CheckAlreadyFriend(friendName);

        if (alreadyFriend) {
            FlashManager::GetInstance()->ConfrimForActionMenu()->SetConfirmActionType(0x12);
        } else {
            FlashManager::GetInstance()->ConfrimForActionMenu()->SetConfirmActionType(0x13);
        }

        std::string addFriendName = m_flashDeathMatchTable->GetAddFriendName();
        SetFriendName(addFriendName);

        FlashManager::GetInstance()->ConfrimForActionMenu()->ShowConfirmText();
    }

    if (m_unk_CC) {
        m_unk_5C[0]->SetEnable(false);
    }
}

__attribute__((optnone)) void MpInGameMenu::GotFocus()
{
    MenuState::GotFocus();
    FlashManager *flashManager = FlashManager::GetInstance();
    m_unk_CD = true;

    flashManager->SetVisible("widgetIGM", true, false);
    flashManager->SetVisible("mc_objectivesbg", false, false);
    flashManager->SetVisible("mc_tdm", true, false);
    flashManager->SetVisible("btn_resume", true, false);
    flashManager->SetVisible("btn_shop", true, false);
    flashManager->SetVisible("btn_options", true, false);

    if (!MpManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 110,
               "../../src/MultiplayerManager/MpManager.h");
    }
    if (MpManager::Singleton->IsOnline()) {
        m_unk_5C[m_unk_C8]->SetState(0);
    }

    if (!MpManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 110,
               "../../src/MultiplayerManager/MpManager.h");
    }
    int mode = MpManager::Singleton->m_unk_C;
    if (!m_flashDeathMatchTable->m_unk_C4 || m_flashDeathMatchTable->GetMode() != mode) {
        m_flashDeathMatchTable->SetMode(mode);
    }

    int screen = Application::GetInstance()->m_unk_88;
    if (screen == 5 || screen == 6 || screen == 9) {
        m_flashDeathMatchTable->SetScaleRatio(0.7f);
    }

    m_flashDeathMatchTable->SetTableTitleFields();
    m_flashDeathMatchTable->FillInTableRows();

    flashManager->SetVisible("btn_restart", false, false);
    flashManager->SetVisible("btn_igmback", false, false);
    flashManager->SetVisible("btn_score", false, false);
    m_unk_CC = false;

    GetFlashEventManager()->SetHandler(this);
    m_flashEventableObject = GetFlashEventManager()->GetObject(0xfa);
    GetFlashEventManager()->SetMenuBehavior(FlashEventManager::MENU_BEHAVIOR_1);

    if (!MpManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 110,
               "../../src/MultiplayerManager/MpManager.h");
    }
    if (MpManager::Singleton && MpManager::Singleton->m_unk_0 != 1) {
        GetFlashEventManager()->Remove(m_flashDeathMatchTable);
    }

    if (!MpManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 110,
               "../../src/MultiplayerManager/MpManager.h");
    }
    if (MpManager::Singleton->IsOnline()) {
        char buffer[1024];
        CStrings *strings = Application::GetInstance()->m_unk_44;
        GXCharToChar(buffer, strings->m_unk_0 + strings->m_unk_4[0x14dc / 4], false);
        m_flashCharacter.SetText(buffer, true);
        m_flashCharacter.SetVisible(true);
    } else {
        m_flashCharacter.SetVisible(false);
    }
}

}
