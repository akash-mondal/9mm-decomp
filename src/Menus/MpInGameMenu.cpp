#include "glitch/ps/PSConstants.h"

#include "Menus/MpInGameMenu.h"

#include "Menus/ConfrimForActionMenuState.h"
#include "Menus/HudState.h"
#include "game/Application.h"
#include "game/CGameProgress.h"
#include "game/CGameSettings.h"
#include "game/CStrings.h"
#include "game/FlashButton.h"
#include "game/FlashDeathMatchTable.h"
#include "game/FlashEventManager.h"
#include "game/FlashManager.h"
#include "game/GS_EndMultiplayer.h"
#include "game/MenuWidget.h"
#include "game/MpManager.h"
#include "game/MpPlayer.h"
#include "game/VoxSoundManager.h"
#include "game/WeaponSwitcher.h"
#include "game/gxStateStack.h"
#include "glitch/core/vector3d.h"

void FLASH_DBG(int, char *, ...);
void GXCharToChar(char *, const char *, bool);

enum
{
    EVENT_PRESS = 0,
    EVENT_CLICK = 2,

    BUTTON_OPTIONS = 24,
    BUTTON_MAIN_MENU = 98,
    BUTTON_SHOP = 103,
    BUTTON_ARMORY = 246,
    BUTTON_INVITE_FRIENDS = 247,
    TABLE_SCORES = 249,
    BUTTON_RESUME = 250,

    CONFIRM_QUIT = 3,
    CONFIRM_LEVELS_GAINED = 16,
    CONFIRM_ALREADY_FRIEND = 18,
    CONFIRM_ADD_FRIEND = 19,

    LANGUAGE_JAPANESE = 5,
    LANGUAGE_KOREAN = 6,
    LANGUAGE_RUSSIAN = 9,

    GAME_ONLINE = 1
};

static FlashEventManager *GetFlashEventManager()
{
    return FlashManager::GetInstance()->GetEvManager();
}

static inline int GetLanguage(const Application *application)
{
    return application->m_unk_88;
}

static inline bool CheckAlreadyFriend(const std::string &name)
{
    return FlashManager::GetInstance()->ConfrimForActionMenu()->AlreadyFriend(name.c_str());
}

static inline void SetFriendName(const std::string &name)
{
    FlashManager::GetInstance()->ConfrimForActionMenu()->SetAddFriendName(name);
}

namespace Menus {

void MakeMultiplayerSummary(int level, bool online);

bool MpInGameMenu::Notify(const MenuWidget *, int)
{
    return true;
}

MpInGameMenu::~MpInGameMenu()
{
}

void MpInGameMenu::LostFocus()
{
    MenuState::LostFocus();
    FlashManager::GetInstance()->SetVisible("widgetIGM", false, false);
    FlashManager::GetInstance()->SetVisible("mc_objectivesbg", false, false);
    FlashManager::GetInstance()->SetVisible("mc_tdm", false, false);
    FlashManager::GetInstance()->SetVisible("btn_resume", false, false);
    FlashManager::GetInstance()->SetVisible("btn_shop", false, false);
    FlashManager::GetInstance()->SetVisible("btn_options", false, false);
    FlashManager::GetInstance()->SetVisible("btn_maimmenu_igm", false, false);
    GetFlashEventManager()->RemoveAllObjects();
    GetFlashEventManager()->SetHandler(NULL);
    static_cast<WeaponSwitcher *>(static_cast<HudState *>(FlashManager::GetInstance()->GetHud())->GetWeaponSwitcher())->UpdateInstantly();
}

MpInGameMenu::MpInGameMenu()
    : MenuState("MpInGameMenu"),
      m_unk_CC(false),
      m_flashCharacter("txt_addfriend_textbox", false)
{
    m_unk_90.push_back(7);
    m_unk_90.push_back(0x14);
    m_unk_5C.push_back(new FlashButton("btn_resume", BUTTON_RESUME, "txt_resume", 0x306, true, false));

    if (MpManager::GetInstance()->IsOnline()) {
        m_unk_5C.push_back(new FlashButton(
            "btn_invitefriends", BUTTON_INVITE_FRIENDS, "txt_invitefriends", 0x1c8, true, false));
        m_unk_C8 = static_cast<int>(m_unk_5C.size()) - 1;
    }

    m_unk_5C.push_back(new FlashButton("btn_shop", BUTTON_SHOP, "txt_shop", 0x386, true, false));
    m_unk_5C.push_back(new FlashButton("btn_options", BUTTON_OPTIONS, "txt_options", 0x30a, false, false));
    m_unk_5C.push_back(new FlashButton("btn_armory", BUTTON_ARMORY, "txt_armory", 0x309, false, false));
    m_unk_5C.push_back(new FlashButton(
        "btn_maimmenu_igm", BUTTON_MAIN_MENU, "txt_mainmenu_igm", 0x535, true, false));

    m_flashDeathMatchTable = new FlashDeathMatchTable("tdm", TABLE_SCORES, 0xc, false);
    m_unk_5C.push_back(m_flashDeathMatchTable);
}

void MpInGameMenu::HandleEvent(const SEventInfo &event)
{
    if (m_eventInfo.m_unk_4 == 0 && event.m_unk_C == EVENT_CLICK)
        m_eventInfo = event;
    m_eventInfo.m_unk_4 = 0;

    if (event.m_unk_C == EVENT_PRESS) {
        if (event.m_unk_20 == TABLE_SCORES)
            m_flashDeathMatchTable->DetectSelection(event.m_unk_18, event.m_unk_1C, false);
        return;
    }
    if (event.m_unk_C != EVENT_CLICK)
        return;

    switch (event.m_unk_20) {
    case BUTTON_RESUME:
        FLASH_DBG(8, "MP_IGM_RESUME");
        CGameSettings::GetInstance()->m_unk_D = true;
        MpManager::GetInstance()->MP_ResumeMusic();
        CGameSettings::GetInstance()->Save();
        Application::GetInstance()->m_gxStateStack.PopState();
        break;
    case BUTTON_OPTIONS:
        FLASH_DBG(8, "IGM_OPTIONS");
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        FlashManager::GetInstance()->PushMenu("IgmOptions", false);
        break;
    case BUTTON_SHOP:
        FLASH_DBG(8, "IGM_SHOP");
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        FlashManager::GetInstance()->PushMenu("IgmShopMenu", false);
        break;
    case BUTTON_INVITE_FRIENDS:
        FLASH_DBG(8, "IGM_INVITE_FRIEND");
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        FlashManager::GetInstance()->PushMenu("OnlineInviteFriendsMenu", false);
        break;
    case BUTTON_ARMORY:
        FLASH_DBG(8, "IGM_ARMORY");
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        FlashManager::GetInstance()->PushMenu("IGMWeaponSelectMenu", false);
        break;
    case BUTTON_MAIN_MENU:
        if (!m_unk_CC) {
            FlashManager::GetInstance()->PushMenu("ConfrimForActionMenuState", false);
            FlashManager::GetInstance()->ConfrimForActionMenu()->SetConfirmActionType(CONFIRM_QUIT);
            FlashManager::GetInstance()->ConfrimForActionMenu()->ShowConfirmText();
        } else {
            MpManager::GetInstance()->MP_EndCommunication();
            MakeMultiplayerSummary(MpManager::GetInstance()->m_unk_8, MpManager::GetInstance()->IsOnline());
            FlashManager::GetInstance()->PushMenu("IgmSummaryScreen", false);

            MpManager *manager = MpManager::GetInstance();
            int experience = manager->m_unk_4510[manager->m_unk_4]->m_unk_34;
            int gained = CGameProgress::GetInstance()->m_trophyManager.GetLevelStatistics()[4];
            int level = MpManager::GetInstance()->MP_GetPlayerLevel(experience);
            int firstNewLevel = MpManager::GetInstance()->MP_GetPlayerLevel(experience - gained) + 1;
            bool online = MpManager::GetInstance()->IsOnline();
            if (level >= firstNewLevel) {
                FlashManager::GetInstance()->PushMenu("ConfrimForActionMenuState", false);
                FlashManager::GetInstance()->ConfrimForActionMenu()->LevelsGained(firstNewLevel, level, online);
                FlashManager::GetInstance()->ConfrimForActionMenu()->SetConfirmActionType(CONFIRM_LEVELS_GAINED);
                FlashManager::GetInstance()->ConfrimForActionMenu()->ShowConfirmText();
            }
        }
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        break;
    case TABLE_SCORES:
        m_flashDeathMatchTable->DetectSelection(event.m_unk_18, event.m_unk_1C, true);
        break;
    }
}

void MpInGameMenu::Update()
{
    MenuState::Update();
    m_flashDeathMatchTable->UpdateTimeLeft();

    const int endMultiplayerStateKind = 0xc;
    if (Application::GetInstance()->m_gxStateStack.CurrentState()->isKindOf(endMultiplayerStateKind) &&
        !m_unk_CC) {
        m_unk_CC = true;
        if (MpManager::GetInstance()->IsOnline()) {
            for (int i = 0; i < m_unk_5C.size(); ++i) {
                m_unk_5C[i]->SetEnable(false);
                m_flashCharacter.SetVisible(false);
                FlashManager::GetInstance()->SetVisible("txt_syncing_please_wait", true, false);

                char buffer[1024];
                CStrings *strings = Application::GetInstance()->m_unk_44;
                GXCharToChar(buffer, strings->m_unk_0 + strings->m_unk_4[0x1514 / 4], false);
                FlashManager::GetInstance()->SetText("txt_syncing_please_wait", buffer, false);
            }
        } else {
            for (int i = 0; i < m_unk_5C.size(); ++i) {
                m_unk_5C[i]->SetEnable(false);
            }
        }
    } else if (Application::GetInstance()->m_gxStateStack.CurrentState()->isKindOf(endMultiplayerStateKind) &&
               m_unk_CC) {
        GS_EndMultiplayer *state = static_cast<GS_EndMultiplayer *>(
            Application::GetInstance()->m_gxStateStack.CurrentState());
        if (state->GetTimer() <= 0) {
            MpManager::GetInstance()->MP_EndCommunication();
            MakeMultiplayerSummary(MpManager::GetInstance()->m_unk_8, true);
            FlashManager::GetInstance()->PushMenu("IgmSummaryScreen", false);
        }
    }

    if (m_flashDeathMatchTable && m_flashDeathMatchTable->m_unk_C8) {
        m_flashDeathMatchTable->m_unk_C8 = false;
        FlashManager::GetInstance()->PushMenu("ConfrimForActionMenuState", false);

        if (CheckAlreadyFriend(m_flashDeathMatchTable->GetAddFriendName())) {
            FlashManager::GetInstance()->ConfrimForActionMenu()->SetConfirmActionType(CONFIRM_ALREADY_FRIEND);
        } else {
            FlashManager::GetInstance()->ConfrimForActionMenu()->SetConfirmActionType(CONFIRM_ADD_FRIEND);
        }

        SetFriendName(m_flashDeathMatchTable->GetAddFriendName());

        FlashManager::GetInstance()->ConfrimForActionMenu()->ShowConfirmText();
    }

    if (m_unk_CC) {
        m_unk_5C[0]->SetEnable(false);
    }
}

void MpInGameMenu::GotFocus()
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

    if (MpManager::GetInstance()->IsOnline()) {
        m_unk_5C[m_unk_C8]->SetState(0);
    }

    int mode = MpManager::GetInstance()->m_unk_C;
    if (!m_flashDeathMatchTable->m_unk_C4 || m_flashDeathMatchTable->GetMode() != mode) {
        m_flashDeathMatchTable->SetMode(mode);
    }
    Application *application = Application::GetInstance();
    if (GetLanguage(application) == LANGUAGE_JAPANESE || GetLanguage(application) == LANGUAGE_KOREAN || GetLanguage(application) == LANGUAGE_RUSSIAN) {
        m_flashDeathMatchTable->SetScaleRatio(0.7f);
    }

    m_flashDeathMatchTable->SetTableTitleFields();
    m_flashDeathMatchTable->FillInTableRows();

    flashManager->SetVisible("btn_restart", false, false);
    flashManager->SetVisible("btn_igmback", false, false);
    flashManager->SetVisible("btn_score", false, false);
    m_unk_CC = false;

    GetFlashEventManager()->SetHandler(this);
    m_flashEventableObject = GetFlashEventManager()->GetObject(BUTTON_RESUME);
    GetFlashEventManager()->SetMenuBehavior(FlashEventManager::MENU_BEHAVIOR_1);

    if (MpManager::GetInstance() && MpManager::GetInstance()->m_unk_0 != GAME_ONLINE) {
        GetFlashEventManager()->Remove(m_flashDeathMatchTable);
    }

    if (MpManager::GetInstance()->IsOnline()) {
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
