// MenuWidget.cpp: the widgets of the main menu
#include "game/MenuWidget.h"

// before the derived classes: only then their destructors know that this one does nothing
MenuWidget::~MenuWidget()
{
}

#include "functions.h"
#include "game/ChangeNickWidget.h"
#include "game/ConnectingToServerWidget.h"
#include "game/CreateGameWidget.h"
#include "game/CreditsWidget.h"
#include "game/FlashManager.h"
#include "game/InfoWidget.h"
#include "game/JoinBTWidget.h"
#include "game/JoinGameWidget.h"
#include "game/LanguageSelectWidget.h"
#include "game/LeaderBoardWidget.h"
#include "game/LevelsWidget.h"
#include "game/LocalGameWidget.h"
#include "game/LoggingInWidget.h"
#include "game/MainMenuConfirmWidget.h"
#include "game/MainMenuControlsWidget.h"
#include "game/MainMenuCustomizeControlsWidget.h"
#include "game/MainMenuCustomizeGamepadWidget.h"
#include "game/MainMenuDetectGamepadWidget.h"
#include "game/MainMenuDisplayWidget.h"
#include "game/MainMenuFirstStartWidget.h"
#include "game/MainMenuFlashScreenWidget.h"
#include "game/MainMenuHelp.h"
#include "game/MainMenuIntroFirstStartWidget.h"
#include "game/MainMenuIntroWidget.h"
#include "game/MainMenuSoundsWidget.h"
#include "game/MainMenuWidget.h"
#include "game/MpCreateGameAdvancedWidget.h"
#include "game/MpOnlineAdvancedWidget.h"
#include "game/MpOnlineJoin.h"
#include "game/MpOnlineJoinFrWidget.h"
#include "game/MultiplayerWidget.h"
#include "game/MyMenuFX.h"
#include "game/OnlineConnectWidget.h"
#include "game/OnlineGameWidget.h"
#include "game/OnlineLoginWidget.h"
#include "game/OptionsWidget.h"
#include "game/SelectDifficultyWidget.h"
#include "game/ServerListWidget.h"
#include "gameswf/array.h"
#include "gameswf/edit_text_character.h"
#include "globals.h"

static inline const char* TuStringCStr(const gameswf::tu_string* value)
{
    const unsigned char* raw = reinterpret_cast<const unsigned char*>(value);
    if (raw[0] == 0xFF) {
        return value->m_unk_C;
    }
    return reinterpret_cast<const char*>(raw + 1);
}

void MenuWidget::UpdateLocalization()
{
}

bool MenuWidget::IsVisible() const
{
    return m_isVisible;
}

bool MenuWidget::AutoHide() const
{
    return true;
}

void MenuWidget::OnEvent(RenderFX::Event&)
{
}

gameswf::edit_text_character* MenuWidget::GetCharacter()
{
    return m_character;
}

void MainMenuWidget::OnEvent(RenderFX::Event &)
{
}

void MainMenuFirstStartWidget::OnEvent(RenderFX::Event &)
{
}

MainMenuFirstStartWidget::~MainMenuFirstStartWidget()
{
}

MainMenuWidget::~MainMenuWidget()
{
}

void MenuWidget::Enable()
{
    gameswf::array<gameswf::character*>* buttons =
        reinterpret_cast<gameswf::array<gameswf::character*>*>(
            m_renderFX->FindCharacters(m_character, "btn", 1));

    for (int i = 0; i < buttons->m_unk_4; ++i) {
        gameswf::character* button = (*buttons)[i];
        m_renderFX->SetEnabled(button, true);
    }

    m_unk_11 = true;
}

MenuWidget::MenuWidget(const char *text)
{
    m_character = 0;
    m_renderFX = FlashManager::GetInstance()->m_myMenuFX;
    m_unk_C = 0;
    m_isVisible = 0;
    m_unk_11 = 1;
    gameswf::edit_text_character *a_edit_text_character = FlashManager::GetInstance()->m_myMenuFX->Find(text);
    m_character = a_edit_text_character;
    if (!a_edit_text_character) {
        printf("assert %s failed(%d) %s\n", "m_character", 0x14, "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Game/Menu/MenuWidget.cpp");
        a_edit_text_character = m_character;
        if (!a_edit_text_character) {
            return;
        }
    }
    a_edit_text_character->m_unk_9B = m_isVisible;
}

void MainMenuFirstStartWidget::Show()
{
    m_isVisible = true;
    m_character->m_unk_9B = true;

    if (m_unk_12) {
        m_renderFX->PlayAnim(m_character, "fade_in", 0);
        m_unk_12 = false;
    }
}

void MainMenuWidget::Show()
{
    m_isVisible = true;
    m_character->m_unk_9B = true;
    if (m_unk_12) {
        m_renderFX->PlayAnim(m_character, "fade_in", 0);
        m_unk_12 = false;
    }
}

void MenuWidget::Hide(bool animated)
{
    m_isVisible = false;
    if (animated && m_renderFX->PlayAnim(m_character, "fade_out", 0)) {
        return;
    }

    m_character->m_unk_9B = false;
}

void MenuWidget::Disable()
{
    gameswf::array<gameswf::character*>* buttons =
        reinterpret_cast<gameswf::array<gameswf::character*>*>(
            m_renderFX->FindCharacters(m_character, "btn", 2));

    for (int i = 0; i < buttons->m_unk_4; ++i) {
        if ((*buttons)[i]->m_unk_9B) {
            m_renderFX->SetEnabled((*buttons)[i], false);
        }
    }

    m_unk_11 = false;
}

MainMenuHelp::MainMenuHelp()
    : MenuWidget("widgetHelp")
{
}

MainMenuDisplayWidget::MainMenuDisplayWidget()
    : MenuWidget("widgetDisplay")
{
}

MainMenuDetectGamepadWidget::MainMenuDetectGamepadWidget()
    : MenuWidget("widgetDetectGamepad")
{
}

MainMenuCustomizeGamepadWidget::MainMenuCustomizeGamepadWidget()
    : MenuWidget("widgetMMCustomizeGamepad")
{
}

MainMenuFlashScreenWidget::MainMenuFlashScreenWidget()
    : MenuWidget("widgetSplash")
{
}

MainMenuIntroWidget::MainMenuIntroWidget()
    : MenuWidget("widgetIntro")
{
}

OptionsWidget::OptionsWidget()
    : MenuWidget("widgetOptions")
{
}

LevelsWidget::LevelsWidget()
    : MenuWidget("widgetLevels")
{
}

MultiplayerWidget::MultiplayerWidget()
    : MenuWidget("widgetMulti")
{
}

OnlineLoginWidget::OnlineLoginWidget()
    : MenuWidget("widgetLogin")
{
}

OnlineGameWidget::OnlineGameWidget()
    : MenuWidget("widgetOnline")
{
}

OnlineConnectWidget::OnlineConnectWidget()
    : MenuWidget("widgetOnline")
{
}

LocalGameWidget::LocalGameWidget()
    : MenuWidget("widgetLocal")
{
}

CreateGameWidget::CreateGameWidget()
    : MenuWidget("widgetCreate")
{
}

JoinGameWidget::JoinGameWidget()
    : MenuWidget("widgetJoin")
{
}

LeaderBoardWidget::LeaderBoardWidget()
    : MenuWidget("widgetLeaderboard")
{
}

MpCreateGameAdvancedWidget::MpCreateGameAdvancedWidget()
    : MenuWidget("widgetCustomgame")
{
}

MpOnlineAdvancedWidget::MpOnlineAdvancedWidget()
    : MenuWidget("widgetCustomgameOnline")
{
}

MainMenuControlsWidget::MainMenuControlsWidget()
    : MenuWidget("widgetControls")
{
}

MainMenuCustomizeControlsWidget::MainMenuCustomizeControlsWidget()
    : MenuWidget("widgetMMCustomizeKeyboard")
{
}

MpOnlineJoin::MpOnlineJoin()
    : MenuWidget("widgetOnlinematches")
{
}

MainMenuSoundsWidget::MainMenuSoundsWidget()
    : MenuWidget("widgetSounds")
{
}

MpOnlineJoinFrWidget::MpOnlineJoinFrWidget()
    : MenuWidget("widgetInvite")
{
}

LanguageSelectWidget::LanguageSelectWidget()
    : MenuWidget("widgetLanguages")
{
}

MainMenuConfirmWidget::MainMenuConfirmWidget()
    : MenuWidget("widgetMessage")
{
}

CreditsWidget::CreditsWidget()
    : MenuWidget("widgetCredits")
{
}

ConnectingToServerWidget::ConnectingToServerWidget()
    : MenuWidget("widgetConnecting")
{
}

ServerListWidget::ServerListWidget()
    : MenuWidget("widgetOnlinematches")
{
}

InfoWidget::InfoWidget()
    : MenuWidget("widgetInfo")
{
}

SelectDifficultyWidget::SelectDifficultyWidget()
    : MenuWidget("widgetDifficulty")
{
}

JoinBTWidget::JoinBTWidget()
    : MenuWidget("widgetLoggingin")
{
}

LoggingInWidget::LoggingInWidget()
    : MenuWidget("widgetLoggingin")
{
}

ChangeNickWidget::ChangeNickWidget()
    : MenuWidget("widgetChangeNick")
{
}

MainMenuIntroFirstStartWidget::MainMenuIntroFirstStartWidget()
    : MenuWidget("widgetIntro2")
{
}

MainMenuFirstStartWidget::MainMenuFirstStartWidget()
    : MenuWidget("widgetMMfirst")
    , m_unk_12(true)
{
}

MainMenuWidget::MainMenuWidget()
    : MenuWidget("widgetMM")
{
    m_unk_12 = true;
}

void MenuWidget::Show()
{
    m_isVisible = true;
    m_character->m_unk_9B = true;

    std::string characterName(TuStringCStr(m_character->gameswf::character::m_tu_string));

    m_character->m_unk_9B = true;
    m_renderFX->PlayAnim(m_character, "fade_in", 0);
}

// destructors of the menu widgets: {} in their headers
DEFINED_IN_HEADER(MainMenuHelp::~MainMenuHelp() {})
DEFINED_IN_HEADER(MainMenuDisplayWidget::~MainMenuDisplayWidget() {})
DEFINED_IN_HEADER(MainMenuDetectGamepadWidget::~MainMenuDetectGamepadWidget() {})
DEFINED_IN_HEADER(MainMenuCustomizeGamepadWidget::~MainMenuCustomizeGamepadWidget() {})
DEFINED_IN_HEADER(MainMenuFlashScreenWidget::~MainMenuFlashScreenWidget() {})
DEFINED_IN_HEADER(MainMenuIntroWidget::~MainMenuIntroWidget() {})
DEFINED_IN_HEADER(OptionsWidget::~OptionsWidget() {})
DEFINED_IN_HEADER(LevelsWidget::~LevelsWidget() {})
DEFINED_IN_HEADER(MultiplayerWidget::~MultiplayerWidget() {})
DEFINED_IN_HEADER(OnlineLoginWidget::~OnlineLoginWidget() {})
DEFINED_IN_HEADER(OnlineGameWidget::~OnlineGameWidget() {})
DEFINED_IN_HEADER(OnlineConnectWidget::~OnlineConnectWidget() {})
DEFINED_IN_HEADER(LocalGameWidget::~LocalGameWidget() {})
DEFINED_IN_HEADER(CreateGameWidget::~CreateGameWidget() {})
DEFINED_IN_HEADER(JoinGameWidget::~JoinGameWidget() {})
DEFINED_IN_HEADER(LeaderBoardWidget::~LeaderBoardWidget() {})
DEFINED_IN_HEADER(MpCreateGameAdvancedWidget::~MpCreateGameAdvancedWidget() {})
DEFINED_IN_HEADER(MpOnlineAdvancedWidget::~MpOnlineAdvancedWidget() {})
DEFINED_IN_HEADER(MainMenuControlsWidget::~MainMenuControlsWidget() {})
DEFINED_IN_HEADER(MainMenuCustomizeControlsWidget::~MainMenuCustomizeControlsWidget() {})
DEFINED_IN_HEADER(MpOnlineJoin::~MpOnlineJoin() {})
DEFINED_IN_HEADER(MainMenuSoundsWidget::~MainMenuSoundsWidget() {})
DEFINED_IN_HEADER(MpOnlineJoinFrWidget::~MpOnlineJoinFrWidget() {})
DEFINED_IN_HEADER(LanguageSelectWidget::~LanguageSelectWidget() {})
DEFINED_IN_HEADER(MainMenuConfirmWidget::~MainMenuConfirmWidget() {})
DEFINED_IN_HEADER(CreditsWidget::~CreditsWidget() {})
DEFINED_IN_HEADER(ConnectingToServerWidget::~ConnectingToServerWidget() {})
DEFINED_IN_HEADER(ServerListWidget::~ServerListWidget() {})
DEFINED_IN_HEADER(InfoWidget::~InfoWidget() {})
DEFINED_IN_HEADER(SelectDifficultyWidget::~SelectDifficultyWidget() {})
DEFINED_IN_HEADER(JoinBTWidget::~JoinBTWidget() {})
DEFINED_IN_HEADER(LoggingInWidget::~LoggingInWidget() {})
DEFINED_IN_HEADER(ChangeNickWidget::~ChangeNickWidget() {})
DEFINED_IN_HEADER(MainMenuIntroFirstStartWidget::~MainMenuIntroFirstStartWidget() {})
