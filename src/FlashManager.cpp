// FlashManager.cpp
// Owns the Flash movies of the menus and the HUD: loads them, creates the pages and widgets, passes input on and draws the cursor.
#include "game/FlashManager.h"

#include "Menus/ConfrimForActionMenuState.h"
#include "Menus/CreateGameMenu.h"
#include "Menus/CustomizeGamepad.h"
#include "Menus/DetectGamepad.h"
#include "Menus/HudState.h"
#include "Menus/IGMWeaponSelectMenu.h"
#include "Menus/IgmCheatsMenu.h"
#include "Menus/IgmControlsMenu.h"
#include "Menus/IgmCustomizeControls.h"
#include "Menus/IgmDebugMenu.h"
#include "Menus/IgmDisplay.h"
#include "Menus/IgmHelp.h"
#include "Menus/IgmOptionsSound.h"
#include "Menus/IgmRestartMenu.h"
#include "Menus/IgmShopAmmoMenu.h"
#include "Menus/IgmShopAmunitionMenu.h"
#include "Menus/IgmShopBuyMoreCoinsMenu.h"
#include "Menus/IgmShopExplosiveAmmunitionMenu.h"
#include "Menus/IgmShopExtendedMagsMenu.h"
#include "Menus/IgmShopMenu.h"
#include "Menus/IgmShopProtectionMenu.h"
#include "Menus/IgmShopSpecialMenu.h"
#include "Menus/IgmShopUnlocksMenu.h"
#include "Menus/IgmUnlockAssaultRiflesMenu.h"
#include "Menus/IgmUnlockPistolsMenu.h"
#include "Menus/IgmUnlockShotgunsMenu.h"
#include "Menus/IgmUnlockSkillsMenu.h"
#include "Menus/IgmUnlockSmgsMenu.h"
#include "Menus/InGameMenuState.h"
#include "Menus/JoinGameMenu.h"
#include "Menus/JoinGameMenuBT.h"
#include "Menus/LanguageSelectMenu.h"
#include "Menus/LeaderBoardMenu.h"
#include "Menus/LevelsState.h"
#include "Menus/LocalGameMenu.h"
#include "Menus/MainMenuConfirm.h"
#include "Menus/MainMenuControls.h"
#include "Menus/MainMenuCredits.h"
#include "Menus/MainMenuCustomizeControls.h"
#include "Menus/MainMenuDisplay.h"
#include "Menus/MainMenuFirstTimeIntroState.h"
#include "Menus/MainMenuFirstTimeState.h"
#include "Menus/MainMenuFlashScreen.h"
#include "Menus/MainMenuHelpScrn.h"
#include "Menus/MainMenuInfo.h"
#include "Menus/MainMenuIntroState.h"
#include "Menus/MainMenuSounds.h"
#include "Menus/MainMenuState.h"
#include "Menus/MpChangeNick.h"
#include "Menus/MpCreateAdvancedMenu.h"
#include "Menus/MpInGameMenu.h"
#include "Menus/MultiplayerMenu.h"
#include "Menus/OnlineAdvancedMenu.h"
#include "Menus/OnlineConnectToServer.h"
#include "Menus/OnlineGameMenu.h"
#include "Menus/OnlineInviteFriendsMenu.h"
#include "Menus/OnlineJoinFriendsMenu.h"
#include "Menus/OnlineLoggingInScrn.h"
#include "Menus/OnlineLogin.h"
#include "Menus/OnlineServerList.h"
#include "Menus/OptionsMenu.h"
#include "Menus/OptionsState.h"
#include "Menus/SelectDifficultyMenu.h"
#include "Menus/SummaryScreen.h"
#include "game/Application.h"
#include "game/CGameSettings.h"
#include "game/CMinigameControls.h"
#include "game/CStrings.h"
#include "game/ChangeNickWidget.h"
#include "game/ConfrimForActionMenuWidget.h"
#include "game/ConnectingToServerWidget.h"
#include "game/CreateGameWidget.h"
#include "game/CreditsWidget.h"
#include "game/EvJoystick.h"
#include "game/EvKeyboard.h"
#include "game/FlashButton.h"
#include "game/FlashCharacter.h"
#include "game/FlashDeathMatchTable.h"
#include "game/FlashEventManager.h"
#include "game/FlashEventableObject.h"
#include "game/FlashJoystick.h"
#include "game/GlobalEventManager.h"
#include "game/HudWidget.h"
#include "game/IgmAmmonition.h"
#include "game/IgmButtonsMp.h"
#include "game/IgmButtonsSp.h"
#include "game/IgmBuyMoreCoinsWidget.h"
#include "game/IgmCheatsWidget.h"
#include "game/IgmControlsWidget.h"
#include "game/IgmCustomizeControlsWidget.h"
#include "game/IgmCustomizeGamepadWidget.h"
#include "game/IgmDebugWidget.h"
#include "game/IgmDetectGamepadWidget.h"
#include "game/IgmDisplayWidget.h"
#include "game/IgmHelpWidget.h"
#include "game/IgmOptionsSoundWidget.h"
#include "game/IgmOptionsWidget.h"
#include "game/IgmRestartWidget.h"
#include "game/IgmShopAmmoWidget.h"
#include "game/IgmShopExplosiveAmmunitionWidget.h"
#include "game/IgmShopExtendedMagazineWidget.h"
#include "game/IgmShopInfo.h"
#include "game/IgmShopMenu.h"
#include "game/IgmShopProtection.h"
#include "game/IgmShopSpecials.h"
#include "game/IgmSummaryScreenWidget.h"
#include "game/IgmUnlockAssaultWidget.h"
#include "game/IgmUnlockPistolsWidget.h"
#include "game/IgmUnlockShotgunsWidget.h"
#include "game/IgmUnlockSkillsWidget.h"
#include "game/IgmUnlockSmgsWidget.h"
#include "game/IgmUnlockWidget.h"
#include "game/IgmWeaponSelect.h"
#include "game/InGameMenuWidget.h"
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
#include "game/MenuState.h"
#include "game/MpCreateGameAdvancedWidget.h"
#include "game/MpIgmWidget.h"
#include "game/MpOnlineAdvancedWidget.h"
#include "game/MpOnlineJoin.h"
#include "game/MpOnlineJoinFrWidget.h"
#include "game/MultiplayerWidget.h"
#include "game/MyMenuFX.h"
#include "game/OnlineConnectWidget.h"
#include "game/OnlineGameWidget.h"
#include "game/OnlineInviteFriendsWidget.h"
#include "game/OnlineLoginWidget.h"
#include "game/OptionsWidget.h"
#include "game/SelectDifficultyWidget.h"
#include "game/ServerListWidget.h"
#include "game/SlomoButton.h"
#include "game/StanceButton.h"
#include "gameswf/array.h"
#include "gameswf/character.h"
#include "gameswf/edit_text_character.h"
#include "gameswf/root.h"
#include "glitch/IDevice.h"
#include "glitch/core/irrMath.h"
#include "glitch/core/position2d.h"
#include "glitch/core/rect.h"
#include "glitch/io/IFileSystem.h"
#include "glitch/ps/PSConstants.h"
#include "glitch/video/CNullDriver.h"
#include "glitch/video/CTextureManager.h"
#include "glitch/video/ITexture.h"
#include <math.h>
#include <cmath>
#include <stdio.h>
#include <string.h>
extern int g_ScreenW;
extern int g_ScreenH;
extern glitch::IDevice *g_device;
void FLASH_DBG(int, char *, ...);
void GXCharToChar(char *, const char *, bool);
float GetDeviceScaleFactor();
#define COUNT_OF(array) (sizeof(array) / sizeof((array)[0]))

enum {
    // which movie is loaded
    SWF_MAIN_MENU = 0,
    SWF_HUD = 1,
    SWF_NONE = 2,

    STATE_ENABLED = 0,
    STATE_HIDDEN = 4,

    BUTTON_PRIMARY = 1,
    BUTTON_FIRE_AREA = 6,
    BUTTON_MELEE = 11,
    BUTTON_SLOMO = 12,
    BUTTON_CROUCH = 13,
    BUTTON_SPRINT = 15,
    BUTTON_SLOMO_LEFT = 16,
    BUTTON_SLOMO_RIGHT = 17,
    SAVED_BUTTON_COUNT = 7,

    PAD_START = 0,
    PAD_BACK = 1,
    PAD_UP = 12,
    PAD_DOWN = 13,
    PAD_LEFT = 14,
    PAD_RIGHT = 15,
    PAD_AXIS_X = 20,
    PAD_AXIS_Y = 21,

    KEY_RETURN = 0x0D,
    KEY_ESCAPE = 0x1B,
    KEY_LEFT = 0x25,
    KEY_UP = 0x26,
    KEY_RIGHT = 0x27,
    KEY_DOWN = 0x28,

    VIDEO_OPTION_KEEP_TEXTURE = 0x10,
    TEXT_GAMEPAD_NOT_MAPPED = 1407,
    CLICK_OFFSET = 20
};

std::string FlashManager::s_loadingTexture;

void FlashManager::onEvent(const IEvent *event, const EventManager *manager)
{
    if (!m_myMenuFX || m_unk_BC == SWF_NONE || !m_visible || m_unk_C3) {
        m_evManager->ClearAllEvents();
        return;
    }

    if (Application::GetInstance()->CanUseGamepad() && event->m_unk_4 == EVENT_JOYSTICK && !m_unk_284 && GetCurrentMenuName().compare("Hud") != 0) {
        // in the menus the gamepad works like the keyboard
        const EvJoystick *joystick = static_cast<const EvJoystick *>(event);
        int key = 0;
        if (joystick->m_control == PAD_AXIS_X) {
            if (std::fabs(joystick->m_value) == 1.0f)
                key = joystick->m_value > 0.0f ? KEY_RIGHT : KEY_LEFT;
        } else if (joystick->m_control == PAD_AXIS_Y) {
            if (std::fabs(joystick->m_value) == 1.0f)
                key = joystick->m_value > 0.0f ? KEY_DOWN : KEY_UP;
        } else if (joystick->m_value == 1.0f) {
            int button = CGameSettings::GetInstance()->GetBtnIDfromCurrentGamepad(joystick->m_control);
            if (button == PAD_START)
                key = KEY_RETURN;
            else if (button == PAD_BACK)
                key = KEY_ESCAPE;
            else if (button == PAD_LEFT)
                key = KEY_LEFT;
            else if (button == PAD_RIGHT)
                key = KEY_RIGHT;
            else if (button == PAD_UP)
                key = KEY_UP;
            else if (button == PAD_DOWN)
                key = KEY_DOWN;
        }

        EvKeyboard pressed(key, true);
        EvKeyboard released(key, false);
        GlobalEventManager::GetInstance()->raiseSync(pressed);
        GlobalEventManager::GetInstance()->raiseSync(released);
        return;
    }

    if (Application::GetInstance()->CanUseGamepad() && event->m_unk_4 == EVENT_JOYSTICK && m_unk_221) {
        // in the HUD the stick moves the cursor and the first button clicks with it
        const EvJoystick *joystick = static_cast<const EvJoystick *>(event);
        if (joystick->m_control == PAD_AXIS_X)
            m_unk_224 = joystick->m_value;
        else if (joystick->m_control == PAD_AXIS_Y)
            m_unk_228 = joystick->m_value;

        if (joystick->m_value == 0.0f && CGameSettings::GetInstance()->GetBtnIDfromCurrentGamepad(joystick->m_control) == PAD_START) {
            FlashEventableObject *area = FlashManager::GetInstance()->m_evManager->GetObject(BUTTON_FIRE_AREA);
            int x = Application::GetInstance()->m_iguiElement;
            int y = Application::GetInstance()->m_cguiModalScreen;
            FlashManager::GetInstance()->m_myMenuFX->GetState("Hud")->DoClickOnButton(area, x - CLICK_OFFSET, y - CLICK_OFFSET);
            FlashManager::GetInstance()->m_myMenuFX->GetState("Hud")->DoClickOnButton(area, x + CLICK_OFFSET, y - CLICK_OFFSET);
            FlashManager::GetInstance()->m_myMenuFX->GetState("Hud")->DoClickOnButton(area, x - CLICK_OFFSET, y + CLICK_OFFSET);
            FlashManager::GetInstance()->m_myMenuFX->GetState("Hud")->DoClickOnButton(area, x + CLICK_OFFSET, y + CLICK_OFFSET);
        }
        return;
    }

    m_evManager->ProcessEventSync(event, manager);
}

void FlashManager::PopToMenu(const char *name, bool animated) const
{
    GetInstance()->m_evManager->ClearAllEvents();
    while (m_myMenuFX->m_unk_114.m_unk_4 > 0 && GetCurrentMenuName().compare(name) != 0)
        PopMenu(animated);
}

FlashManager::~FlashManager()
{
    if (m_evManager) {
        delete m_evManager;
        m_evManager = NULL;
    }
    if (m_myMenuFX) {
        delete m_myMenuFX;
        m_myMenuFX = NULL;
    }
}

void FlashManager::SetButtonInitialPos(int buttonId)
{
    if (m_unk_200.size() != SAVED_BUTTON_COUNT) {
        m_unk_200.clear();
        m_unk_200.resize(SAVED_BUTTON_COUNT, glitch::core::position2d<int>(0, 0));
    }

    int x;
    int y;
    switch (buttonId) {
    case BUTTON_PRIMARY:
        GetPosition("btn_primary", x, y);
        m_unk_200[0] = glitch::core::position2d<int>(x, y);
        break;
    case BUTTON_SLOMO:
        GetPosition("btn_slomo", x, y);
        m_unk_200[1] = glitch::core::position2d<int>(x, y);
        break;
    case BUTTON_CROUCH:
        GetPosition("btn_crouch", x, y);
        m_unk_200[2] = glitch::core::position2d<int>(x, y);
        break;
    case BUTTON_SPRINT:
        GetPosition("btn_sprint", x, y);
        m_unk_200[3] = glitch::core::position2d<int>(x, y);
        break;
    case BUTTON_MELEE:
        GetPosition("btn_melee", x, y);
        m_unk_200[4] = glitch::core::position2d<int>(x, y);
        break;
    }
}

bool FlashManager::GetPosition(const char *name, int &x, int &y) const
{
    bool found = m_myMenuFX->GetPosition(name, x, y);
    x = static_cast<int>(x / m_unk_B4);
    y = static_cast<int>(y / m_unk_B8);
    return found;
}

void FlashManager::Draw()
{
    if (!m_myMenuFX || !m_visible || m_unk_BC == SWF_NONE)
        return;

    m_myMenuFX->SetOrientation(static_cast<gameswf::orientation_mode>(0));
    m_myMenuFX->SetViewport(0, 0, static_cast<int>(g_ScreenW * GetDeviceScaleFactor()), static_cast<int>(g_ScreenH * GetDeviceScaleFactor()));
    if (m_myMenuFX->m_unk_114.m_unk_4 > 0) {
        DrawMouseCursor();
        m_myMenuFX->Render();
    }
}

void FlashManager::DrawMouseCursor()
{
    if (!Application::GetInstance()->m_unk_98 && !Application::GetInstance()->m_unk_99) {
        if (GetCurrentMenuName().compare("MainMenuFlashScreen") == 0)
            return;

        if (m_unk_BC == SWF_HUD) {
            if ((Application::GetInstance()->m_unk_AE && GetCurrentMenuName().compare("Hud") == 0)
                || (CMinigameControls::GetInstance()->started() && (CMinigameControls::GetInstance()->m_unk_4C == 0 || CMinigameControls::GetInstance()->m_unk_4C == 1))) {
                if (Application::GetInstance()->m_unk_AC)
                    m_unk_80.GotoFrame("Target_IG_on", true);
                else
                    m_unk_80.GotoFrame("Target_IG_off", true);
                m_unk_80.SetPosition(Application::GetInstance()->m_iguiElement, Application::GetInstance()->m_cguiModalScreen);
                m_unk_80.SetVisible(true);
            } else {
                m_unk_80.SetVisible(false);
            }

            m_unk_30 = FlashCharacter("Cursor_IG", false);
            if (Application::GetInstance()->m_unk_AC)
                m_unk_30.GotoFrame("Cursor_IG_on", true);
            else
                m_unk_30.GotoFrame("Cursor_IG_off", true);
            m_unk_30.SetPosition(Application::GetInstance()->m_iguiElement, Application::GetInstance()->m_cguiModalScreen);
            m_unk_30.SetVisible(true);
        } else if (m_unk_BC == SWF_MAIN_MENU) {
            if (Application::GetInstance()->m_unk_AC)
                m_unk_8.GotoFrame("Cursor_MM_on", true);
            else
                m_unk_8.GotoFrame("Cursor_MM_off", true);
            m_unk_8.SetPosition(Application::GetInstance()->m_iguiElement, Application::GetInstance()->m_cguiModalScreen);
            m_unk_8.SetVisible(true);
        } else {
            m_unk_80.SetVisible(false);
        }
    } else {
        m_unk_80.SetVisible(false);
    }
}

std::string FlashManager::GetCurrentMenuName() const
{
    std::string name;
    if (m_myMenuFX->m_unk_114.m_unk_4 > 0)
        name = m_myMenuFX->m_unk_114.m_unk_0[m_myMenuFX->m_unk_114.m_unk_4 - 1]->pad_8;
    return name;
}

void FlashManager::PushMenu(const char *name, bool)
{
    GetInstance()->m_evManager->ClearAllEvents();
    MenuFX::State *state = m_myMenuFX->GetCurrentState();
    if (state && strstr(state->pad_8, name)) {
        m_unk_C0 = false;
        return;
    }
    m_myMenuFX->PushMenu(name);
    m_unk_C0 = false;
    Application::GetInstance()->m_unk_99 = false;
}

void FlashManager::PopAll() const
{
    GetInstance()->m_evManager->ClearAllEvents();
    m_myMenuFX->PopAll();
}

bool FlashManager::NeedSpillOutCorrection(const char *text)
{
    gameswf::edit_text_character *a_edit_text_character = GetInstance()->m_myMenuFX->Find(text);
    if (a_edit_text_character) {
        return (a_edit_text_character->m_unk_194 * 1.5f) < (a_edit_text_character->m_rect.m_unk_C - a_edit_text_character->m_rect.m_unk_8);
    }
    return 0;
}

void FlashManager::PopMenu(bool) const
{
    GetInstance()->m_evManager->ClearAllEvents();
    if (m_myMenuFX->m_unk_114.m_unk_4 > 0)
        m_myMenuFX->PopMenu();
    if (m_myMenuFX->m_unk_114.m_unk_4 <= 0)
        Application::GetInstance()->m_unk_99 = true;
}

FlashManager *FlashManager::GetInstance()
{
    static FlashManager mgr;
    return &mgr;
}

FlashManager::FlashManager()
    : m_myMenuFX(NULL)
    , m_unk_B4(1.0f)
    , m_unk_B8(1.0f)
    , m_unk_BC(SWF_NONE)
    , m_unk_C0(false)
    , m_unk_C1(true)
    , m_visible(true)
    , m_unk_C3(false)
    , m_evManager(NULL)
    , m_unk_218(0)
    , m_unk_21C(NULL)
    , m_unk_220(false)
    , m_unk_221(false)
    , m_unk_284(false)
{
    m_unk_1C8[5] = 0.72f;
    m_unk_1C8[6] = 0.9f;
    m_unk_1C8[9] = 0.7f;
}

void FlashManager::Init()
{
    if (m_myMenuFX)
        printf("assert %s failed(%d) %s\n", "!m_menuFX", 273, "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Game/Menu/FlashManager.cpp");

    if (Application::GetInstance()->m_unk_88 == 5 || Application::GetInstance()->m_unk_88 == 6 || Application::GetInstance()->m_unk_88 == 7) {
        RenderFX::InitializationParameters parameters;
        parameters.m_unk_0 = reinterpret_cast<int>(g_device->m_nullDriver);
        parameters.m_unk_10 = 1024;
        parameters.m_unk_C = 1024;
        parameters.m_unk_4 = TextureLoaderCallback;
        RenderFX::Initialize(parameters);
    } else {
        RenderFX::InitializationParameters parameters;
        parameters.m_unk_0 = reinterpret_cast<int>(g_device->m_nullDriver);
        parameters.m_unk_10 = 1024;
        parameters.m_unk_C = 512;
        parameters.m_unk_4 = TextureLoaderCallback;
        RenderFX::Initialize(parameters);
    }

    m_evManager = new FlashEventManager();
    m_myMenuFX = new MyMenuFX();
    SetInternalState(SWF_NONE);

    GlobalEventManager::GetInstance()->attach(5, this);
    GlobalEventManager::GetInstance()->attach(6, this);
    GlobalEventManager::GetInstance()->attach(1, this);
    GlobalEventManager::GetInstance()->attach(0, this);
    GlobalEventManager::GetInstance()->attach(4, this);
}

void FlashManager::SetJoystickPosition(bool useConfiguredPosition)
{
    FlashJoystick *joystick = static_cast<FlashJoystick *>(
        static_cast<Menus::HudState *>(m_myMenuFX->GetState("Hud"))->GetButton(0));

    int horizontal;
    int vertical;

    if (useConfiguredPosition) {
        if (!CGameSettings::Singleton) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x35,
                   "../../src/GameSettings.h");
        }

        if (CGameSettings::Singleton->m_unk_50) {
            horizontal = g_ScreenW - joystick->GetPos().X;
            vertical = joystick->GetPos().Y;
        } else {
            horizontal = joystick->GetPos().X;
            vertical = joystick->GetPos().Y;
        }
    } else {
        horizontal = g_ScreenW - joystick->GetPos().X;
        vertical = joystick->GetPos().Y;
    }

    joystick->SetPosition(horizontal, vertical, true);

    if (!CGameSettings::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x35,
               "../../src/GameSettings.h");
    }

    int leftBorder = 0;
    if (CGameSettings::Singleton->m_unk_50) {
        leftBorder = g_ScreenW;
    }
    joystick->SetLeftBoarder(leftBorder);
}

void FlashManager::update(float deltaTime)
{
    if (!m_myMenuFX || m_unk_BC == SWF_NONE || !m_visible)
        return;

    if (m_evManager)
        m_evManager->Update();

    m_unk_C0 = UpdateWidgetVisibility();
    if (!m_unk_C0)
        m_myMenuFX->Update(static_cast<int>(deltaTime), true);

    if (Application::GetInstance()->m_unk_B0 != -1) {
        long gamepad = Application::GetInstance()->m_unk_B0;
        if (!CGameSettings::GetInstance()->IsGamepadMapped(gamepad) && m_unk_21C && !m_unk_220) {
            m_unk_220 = true;
            ShowGamepadNotification();
        }
    }
    if (Application::GetInstance()->m_unk_B0 == -1)
        m_unk_220 = false;

    if (m_unk_221)
        UpdateMouseWithGamepad(deltaTime);
}

bool FlashManager::UpdateWidgetVisibility()
{
    bool allHidden = true;
    for (int i = 0; i < static_cast<int>(m_unk_C8.size()); ++i) {
        MenuWidget *widget = i < m_unk_C8.size() ? m_unk_C8[i] : NULL;
        if (widget->IsVisible()) {
            allHidden = false;
        } else if (widget->m_character && widget->m_character->m_unk_9B) {
            if (widget->m_character->get_play_state() == 1)
                widget->m_character->m_unk_9B = false;
            else
                allHidden = false;
        }
    }
    return allHidden;
}

void FlashManager::CorrectTextFieldSpillOut(const char *name, std::string text, std::string ending, int maxLength)
{
    if (text.size() > maxLength) {
        text.erase(maxLength, text.size() - 1);
        text.append(ending);
    }
    m_myMenuFX->SetText(name, text.c_str(), false);
}

void FlashManager::ShowGamepadNotification()
{
    CStrings *strings = Application::GetInstance()->m_unk_44;
    char text[512];
    GXCharToChar(text, strings->m_unk_0 + strings->m_unk_4[TEXT_GAMEPAD_NOT_MAPPED], false);
    m_myMenuFX->SetText("Textbox_txt", text, false);
    SetVisible("Textbox_txt", true, false);
    m_unk_21C->SetVisible(true);
    m_unk_21C->GotoFrame("Textbox_anim", true);
}

void FlashManager::UpdateMouseWithGamepad(float deltaTime)
{
    float moveX;
    if (m_unk_224 != 0.0f)
        moveX = m_unk_22C.smooth(m_unk_224, Application::GetInstance()->m_unk_70, 0.1f, 600)->m_value * deltaTime;
    else
        moveX = m_unk_22C.smooth(m_unk_224, Application::GetInstance()->m_unk_70, 1.0f, 100)->m_value * deltaTime;

    float moveY;
    if (m_unk_228 != 0.0f)
        moveY = m_unk_258.smooth(m_unk_228, Application::GetInstance()->m_unk_70, 0.1f, 600)->m_value * deltaTime;
    else
        moveY = m_unk_258.smooth(m_unk_228, Application::GetInstance()->m_unk_70, 1.0f, 100)->m_value * deltaTime;

    Application::GetInstance()->m_iguiElement = static_cast<int>(glitch::core::clamp(Application::GetInstance()->m_iguiElement + moveX, 0.0f, static_cast<float>(g_ScreenW)));
    Application::GetInstance()->m_cguiModalScreen = static_cast<int>(glitch::core::clamp(Application::GetInstance()->m_cguiModalScreen + moveY, 0.0f, static_cast<float>(g_ScreenH)));
}

glitch::video::ITexture *FlashManager::TextureLoaderCallback(const char *filename, int &width, int &height)
{
    if (strcmp(filename, "loading_bg.tga") == 0)
        return TextureLoaderCallback(s_loadingTexture.c_str(), width, height);

    bool keepTexture = (g_device->m_nullDriver->m_unk_60 >> 4) & 1;
    g_device->m_nullDriver->setOption(VIDEO_OPTION_KEEP_TEXTURE, true);

    glitch::core::stringc name(filename);
    name.resize(name.find('.'));
    char path[64];
    sprintf(path, "./textures/%s.tga", name.c_str());

    glitch::video::ITexture *texture = g_device->m_nullDriver->m_textureManager->getTexture(path, NULL).get();
    if (texture) {
        width = texture->m_unk_C.Width;
        height = texture->m_unk_C.Height;
    }
    g_device->m_nullDriver->setOption(VIDEO_OPTION_KEEP_TEXTURE, keepTexture);
    return texture;
}

void FlashManager::AddSavedBtnToSetList(FlashEventableObject *button, bool append)
{
    if (m_unk_20C.size() < SAVED_BUTTON_COUNT) {
        m_unk_20C.clear();
        m_unk_20C.resize(SAVED_BUTTON_COUNT, NULL);
    }

    if (!append) {
        switch (button->m_unk_8) {
        case BUTTON_PRIMARY:
            m_unk_20C[0] = button;
            break;
        case BUTTON_SLOMO:
            m_unk_20C[1] = button;
            break;
        case BUTTON_CROUCH:
            m_unk_20C[2] = button;
            break;
        case BUTTON_SPRINT:
            m_unk_20C[3] = button;
            break;
        case BUTTON_MELEE:
            m_unk_20C[4] = button;
            break;
        case BUTTON_SLOMO_LEFT:
            m_unk_20C[5] = button;
            break;
        case BUTTON_SLOMO_RIGHT:
            m_unk_20C[6] = button;
            break;
        }
    } else {
        m_unk_20C.push_back(button);
    }
}

void FlashManager::SetGamepadMouseControl(bool enabled)
{
    if (!m_unk_221 && enabled) {
        m_unk_22C.m_value = 0.0f;
        m_unk_22C.m_samples.clear();
        m_unk_258.m_value = 0.0f;
        m_unk_258.m_samples.clear();
        m_unk_224 = 0.0f;
        m_unk_228 = 0.0f;
        Application::GetInstance()->m_iguiElement = g_ScreenW >> 1;
        Application::GetInstance()->m_cguiModalScreen = g_ScreenH >> 1;
    }
    m_unk_221 = enabled;
}

FlashManager::LetterSpacingData::LetterSpacingData()
{
    m_unk_0[3]["txt_multiplayer_main"] = -80.0f;
    m_unk_0[3]["txt_multiplayer_first"] = -80.0f;
    m_unk_0[3]["txt_newgame"] = -60.0f;
    m_unk_0[3]["txt_options"] = -25.0f;
    m_unk_0[1]["txt_newgame"] = -60.0f;
    m_unk_0[5]["txt_advanced"] = -86.0f;
    m_unk_0[5]["txt_options_title"] = -100.0f;
    m_unk_0[2]["txt_controls"] = -68.0f;
    m_unk_0[2]["txt_advanced"] = -35.0f;
    m_unk_0[2]["txt_language"] = -38.0f;
    m_unk_0[1]["txt_controls"] = -75.0f;
    m_unk_0[5]["txt_localbt"] = -100.0f;
    m_unk_0[1]["txt_localbt"] = -45.0f;
    m_unk_0[3]["txt_localbt"] = -30.0f;
    m_unk_0[5]["txt_continue_summary_igm"] = -100.0f;
    m_unk_0[5]["txt_rescheck"] = -70.0f;
    m_unk_0[4]["txt_rescheck"] = -70.0f;
    m_unk_0[3]["txt_mode_online"] = -23.0f;
    m_unk_0[1]["txt_mode_online"] = -50.0f;
    m_unk_0[7]["txt_tlo"] = -50.0f;
    m_unk_0[5]["txt_fo"] = -150.0f;
    m_unk_0[5]["txt_slo"] = -100.0f;
    m_unk_0[5]["txt_aa"] = -80.0f;
    m_unk_0[1]["txt_tlo"] = -60.0f;
    m_unk_0[1]["txt_slo"] = -60.0f;
    m_unk_0[3]["txt_slo"] = -70.0f;
    m_unk_0[3]["txt_aa"] = -60.0f;
    m_unk_0[4]["txt_aa"] = -40.0f;
    m_unk_0[8]["txt_tlo"] = -60.0f;
    m_unk_0[8]["txt_slo"] = -64.0f;
    m_unk_0[8]["txt_aa"] = -70.0f;
    m_unk_0[8]["txt_fo"] = -22.0f;
    m_unk_0[6]["txt_customgame"] = -110.0f;
    m_unk_0[3]["txt_customgame"] = -55.0f;
    m_unk_0[2]["txt_customgame"] = -77.0f;
    m_unk_0[4]["txt_customgame"] = -55.0f;
    m_unk_0[2]["txt_leaderboard"] = -42.0f;
    m_unk_0[1]["txt_forgotpass"] = -60.0f;
    m_unk_0[5]["txt_continue_igm"] = -90.0f;
    m_unk_0[2]["txt_invitefriends"] = -75.0f;
    m_unk_0[2]["txt_resume"] = -22.0f;
    m_unk_0[2]["txt_mainmenu_igm"] = -21.0f;
    m_unk_0[2]["txt_shop"] = -23.0f;
    m_unk_0[5]["txt_reslevel"] = -71.0f;
    m_unk_0[0]["txt_helpscreen_content"] = -12.0f;
    m_unk_0[3]["txt_helpscreen_content"] = -60.0f;
    m_unk_0[1]["txt_helpscreen_content"] = -23.0f;
    m_unk_0[8]["txt_helpscreen_content"] = -10.0f;
    m_unk_0[3]["txt_help_content"] = -60.0f;
    m_unk_0[3]["txt_mystats"] = -55.0f;
}

void FlashManager::SetInternalState(int state)
{
    if (m_unk_BC == state)
        return;

    Application::GetInstance()->m_unk_99 = true;

    if (m_unk_BC == SWF_MAIN_MENU || m_unk_BC == SWF_HUD) {
        m_evManager->RemoveAllObjects();
        m_evManager->ClearAllEvents();
        DestroyWidgets();
        DestroyStates();
        m_myMenuFX->Unload();
        RenderFX::ClearFonts(NULL);
        RenderFX::ClearGlyphTextureCaches(NULL);
        g_device->m_nullDriver->removeUnused();
    }

    m_unk_BC = state;

    if (state == SWF_MAIN_MENU) {
        LoadSwf("MainMenu");
        m_myMenuFX->SetInputBehavior(4);
        CreateWidgets();
        CreateStates();
        RenderFX::ForceTexturesToVRAM(true, NULL);
        m_evManager->SetMenuBehavior(FlashEventManager::MENU_BEHAVIOR_1);
        m_unk_8 = FlashCharacter("Cursor_MM", false);
        m_unk_58 = FlashCharacter("Target_MM", false);
        m_unk_8.SetVisible(false);

        if (m_unk_21C) {
            delete m_unk_21C;
            m_unk_21C = NULL;
        }
        m_unk_21C = new FlashCharacter("Widget_textbox", false);
        m_unk_21C->SetVisible(false);
    } else if (state == SWF_HUD) {
        LoadSwf("HUD");
        m_myMenuFX->SetInputBehavior(4);
        CreateWidgets();
        CreateStates();
        RenderFX::ForceTexturesToVRAM(true, NULL);
        m_evManager->SetMenuBehavior(FlashEventManager::MENU_BEHAVIOR_0);
        m_unk_80 = FlashCharacter("Target_IG", false);
        m_unk_30 = FlashCharacter("Cursor_IG", false);

        if (m_unk_21C) {
            delete m_unk_21C;
            m_unk_21C = NULL;
        }
        m_unk_21C = new FlashCharacter("Widget_textbox", false);
        m_unk_21C->SetVisible(false);
    } else if (state != SWF_NONE) {
        FLASH_DBG(12, "try to switch Flash Manager to unknown internal state");
    }
}

void FlashManager::SetInterrupted(bool interrupted)
{
    m_unk_C3 = interrupted;
    m_evManager->OnInterrupt(interrupted);
    if (m_myMenuFX) {
        MenuState *state = static_cast<MenuState *>(m_myMenuFX->GetCurrentState());
        if (state)
            state->ConsumeEvent();
    }
}

void FlashManager::SetVisible(const char *name, bool visible, bool all) const
{
    if (!all) {
        m_myMenuFX->SetVisible(name, visible);
    } else {
        gameswf::array<gameswf::character *> *characters = m_myMenuFX->FindCharacters(m_myMenuFX->GetFlashRoot(), name, 0);
        for (int i = 0; i < characters->m_unk_4; ++i)
            characters->m_unk_0[i]->m_unk_9B = visible;
    }
}

void FlashManager::GotoFrame(const char *text, int value, bool enabled) const
{
    m_myMenuFX->GotoFrame(text, value, enabled);
}

void FlashManager::GotoFrame(const char *text, const char *text2, bool enabled) const
{
    m_myMenuFX->GotoFrame(text, text2, enabled);
}

void FlashManager::SetText(const char *text, const char *text2, bool enabled, bool enabled2) const
{
    if (enabled2) {
        float amount = GetCurrSizeReduction();
        m_myMenuFX->SetText(text, text2, enabled, amount);
        return;
    }
    m_myMenuFX->SetText(text, text2, enabled);
}

void FlashManager::SetTextScaled(const char *text, const char *text2, bool enabled, float value) const
{
    m_myMenuFX->SetText(text, text2, enabled, value);
}

void FlashManager::SetTextWithCorrection(const char *text, const char *text2, bool enabled, float value, float value2)
{
    m_myMenuFX->SetTextWithCorrection(text, text2, enabled, value, value2);
}

void FlashManager::SetText(const char *text, const char *text2, bool enabled) const
{
    m_myMenuFX->SetText(text, text2, enabled);
}

int FlashManager::GetTextHeight(const char *text) const
{
    RenderFX *renderFX = m_myMenuFX;
    return static_cast<int>(renderFX->GetTextHeight(text)) / 2;
}

int FlashManager::GetTextWidth(const char *text) const
{
    RenderFX *renderFX = m_myMenuFX;
    return static_cast<int>(renderFX->GetTextWidth(text)) / 2;
}

void FlashManager::SetAlpha(const char *text, float value)
{
    m_myMenuFX->SetAlpha(text, value);
}

void FlashManager::SetPosition(const char *text, int value, int value2) const
{
    m_myMenuFX->SetPosition(text, static_cast<int>(static_cast<float>(value) * m_unk_B4), static_cast<int>(static_cast<float>(value2) * m_unk_B8));
}

bool FlashManager::GetBounds(glitch::core::recti &recti2, const char *text) const
{
    bool ok = m_myMenuFX->GetBounds(recti2, text);
    recti2.UpperLeftCorner.X = static_cast<int>(static_cast<float>(recti2.UpperLeftCorner.X) / m_unk_B4);
    recti2.UpperLeftCorner.Y = static_cast<int>(static_cast<float>(recti2.UpperLeftCorner.Y) / m_unk_B8);
    recti2.LowerRightCorner.X = static_cast<int>(static_cast<float>(recti2.LowerRightCorner.X) / m_unk_B4);
    recti2.LowerRightCorner.Y = static_cast<int>(static_cast<float>(recti2.LowerRightCorner.Y) / m_unk_B8);
    return ok;
}

gameswf::edit_text_character *FlashManager::FindEditTextChar(const char *text)
{
    RenderFX *renderFX = m_myMenuFX;
    return renderFX->Find(text);
}

gameswf::character *FlashManager::FindElement(const char *text) const
{
    RenderFX *renderFX = m_myMenuFX;
    return renderFX->Find(text);
}

void FlashManager::CreateWidgets()
{
    if (m_unk_C8.size() != 0)
        printf("assert %s failed(%d) %s\n", "m_widgets.size() == 0", 1011, "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Game/Menu/FlashManager.cpp");

    if (m_unk_BC == SWF_MAIN_MENU) {
        m_unk_C8.push_back(new MainMenuIntroWidget());
        m_unk_C8.push_back(new MainMenuWidget());
        m_unk_C8.push_back(new OptionsWidget());
        m_unk_C8.push_back(new LevelsWidget());
        m_unk_C8.push_back(new MultiplayerWidget());
        m_unk_C8.push_back(new OnlineLoginWidget());
        m_unk_C8.push_back(new OnlineGameWidget());
        m_unk_C8.push_back(new OnlineConnectWidget());
        m_unk_C8.push_back(new LocalGameWidget());
        m_unk_C8.push_back(new CreateGameWidget());
        m_unk_C8.push_back(new JoinGameWidget());
        m_unk_C8.push_back(new LeaderBoardWidget());
        m_unk_C8.push_back(new MainMenuFlashScreenWidget());
        m_unk_C8.push_back(new MpCreateGameAdvancedWidget());
        m_unk_C8.push_back(new MpOnlineAdvancedWidget());
        m_unk_C8.push_back(new MainMenuControlsWidget());
        m_unk_C8.push_back(new MainMenuSoundsWidget());
        m_unk_C8.push_back(new MpOnlineJoin());
        m_unk_C8.push_back(new MpOnlineJoinFrWidget());
        m_unk_C8.push_back(new LanguageSelectWidget());
        m_unk_C8.push_back(new MainMenuDisplayWidget());
        m_unk_C8.push_back(new MainMenuConfirmWidget());
        m_unk_C8.push_back(new CreditsWidget());
        m_unk_C8.push_back(new ConnectingToServerWidget());
        m_unk_C8.push_back(new ServerListWidget());
        m_unk_C8.push_back(new LoggingInWidget());
        m_unk_C8.push_back(new InfoWidget());
        m_unk_C8.push_back(new SelectDifficultyWidget());
        m_unk_C8.push_back(new JoinBTWidget());
        m_unk_C8.push_back(new ChangeNickWidget());
        m_unk_C8.push_back(new MainMenuIntroFirstStartWidget());
        m_unk_C8.push_back(new MainMenuFirstStartWidget());
        m_unk_C8.push_back(new MainMenuHelp());
        m_unk_C8.push_back(new MainMenuCustomizeControlsWidget());
        m_unk_C8.push_back(new MainMenuDetectGamepadWidget());
        m_unk_C8.push_back(new MainMenuCustomizeGamepadWidget());
    } else if (m_unk_BC == SWF_HUD) {
        m_unk_C8.push_back(new HudWidget());
        m_unk_C8.push_back(new InGameMenuWidget());
        m_unk_C8.push_back(new ConfrimForActionMenuWidget());
        m_unk_C8.push_back(new IgmOptionsWidget());
        m_unk_C8.push_back(new IgmRestartWidget());
        m_unk_C8.push_back(new IgmDebugWidget());
        m_unk_C8.push_back(new IgmCheatsWidget());
        m_unk_C8.push_back(new MpIgmWidget());
        m_unk_C8.push_back(new IgmControlsWidget());
        m_unk_C8.push_back(new IgmCustomizeControlsWidget());
        m_unk_C8.push_back(new IgmOptionsSoundWidget());
        m_unk_C8.push_back(new IgmDisplayWidget());
        m_unk_C8.push_back(new IgmShopMenu());
        m_unk_C8.push_back(new IgmShopInfo());
        m_unk_C8.push_back(new IgmShopProtection());
        m_unk_C8.push_back(new IgmShopSpecials());
        m_unk_C8.push_back(new IgmAmmonition());
        m_unk_C8.push_back(new IgmWeaponSelect());
        m_unk_C8.push_back(new OnlineInviteFriendsWidget());
        m_unk_C8.push_back(new IgmButtonsSp());
        m_unk_C8.push_back(new IgmButtonsMp());
        m_unk_C8.push_back(new IgmBuyMoreCoinsWidget());
        m_unk_C8.push_back(new IgmUnlockWidget());
        m_unk_C8.push_back(new IgmUnlockPistolsWidget());
        m_unk_C8.push_back(new IgmUnlockShotgunsWidget());
        m_unk_C8.push_back(new IgmUnlockSmgsWidget());
        m_unk_C8.push_back(new IgmUnlockAssaultWidget());
        m_unk_C8.push_back(new IgmUnlockSkillsWidget());
        m_unk_C8.push_back(new IgmShopAmmoWidget());
        m_unk_C8.push_back(new IgmShopExplosiveAmmunitionWidget());
        m_unk_C8.push_back(new IgmSummaryScreenWidget());
        m_unk_C8.push_back(new IgmHelpWidget());
        m_unk_C8.push_back(new IgmShopExtendedMagazineWidget());
        m_unk_C8.push_back(new IgmDetectGamepadWidget());
        m_unk_C8.push_back(new IgmCustomizeGamepadWidget());
    }
}

void FlashManager::CreateStates()
{
    if (m_unk_1F4.size() != 0)
        printf("assert %s failed(%d) %s\n", "m_states.size() == 0", 1123, "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Game/Menu/FlashManager.cpp");

    const char *rootName;
    if (m_unk_BC == SWF_MAIN_MENU) {
        m_unk_1F4.push_back(new Menus::MainMenuIntroState());
        m_unk_1F4.push_back(new Menus::MainMenuState());
        m_unk_1F4.push_back(new Menus::OptionsState());
        m_unk_1F4.push_back(new Menus::LevelsState());
        m_unk_1F4.push_back(new Menus::MultiplayerMenu());
        m_unk_1F4.push_back(new Menus::OnlineLogin());
        m_unk_1F4.push_back(new Menus::OnlineGameMenu());
        m_unk_1F4.push_back(new Menus::OnlineServerList());
        m_unk_1F4.push_back(new Menus::LocalGameMenu());
        m_unk_1F4.push_back(new Menus::CreateGameMenu());
        m_unk_1F4.push_back(new Menus::JoinGameMenu());
        m_unk_1F4.push_back(new Menus::JoinGameMenuBT());
        m_unk_1F4.push_back(new Menus::LeaderBoardMenu());
        m_unk_1F4.push_back(new Menus::MainMenuFlashScreen());
        m_unk_1F4.push_back(new Menus::MpCreateAdvancedMenu());
        m_unk_1F4.push_back(new Menus::OnlineAdvancedMenu());
        m_unk_1F4.push_back(new Menus::MainMenuControls());
        m_unk_1F4.push_back(new Menus::MainMenuSounds());
        m_unk_1F4.push_back(new Menus::OnlineJoinFriendsMenu());
        m_unk_1F4.push_back(new Menus::LanguageSelectMenu());
        m_unk_1F4.push_back(new Menus::MainMenuDisplay());
        m_unk_1F4.push_back(new Menus::MainMenuConfirm());
        m_unk_1F4.push_back(new Menus::MainMenuCredits());
        m_unk_1F4.push_back(new Menus::OnlineConnectToServer());
        m_unk_1F4.push_back(new Menus::OnlineServerList());
        m_unk_1F4.push_back(new Menus::OnlineLoggingInScrn());
        m_unk_1F4.push_back(new Menus::MainMenuInfo());
        m_unk_1F4.push_back(new Menus::SelectDifficultyMenu());
        m_unk_1F4.push_back(new Menus::MpChangeNick());
        m_unk_1F4.push_back(new Menus::MainMenuFirstTimeIntroState());
        m_unk_1F4.push_back(new Menus::MainMenuFirstTimeState());
        m_unk_1F4.push_back(new Menus::MainMenuHelpScrn());
        m_unk_1F4.push_back(new Menus::MainMenuCustomizeControls());
        m_unk_1F4.push_back(new Menus::DetectGamepad(34));
        m_unk_1F4.push_back(new Menus::CustomizeGamepad(35));
        rootName = "mc_logo";
    } else if (m_unk_BC == SWF_HUD) {
        m_unk_1F4.push_back(new Menus::HudState());
        m_unk_1F4.push_back(new Menus::InGameMenuState());
        m_unk_1F4.push_back(new Menus::ConfrimForActionMenuState());
        m_unk_1F4.push_back(new Menus::OptionsMenu());
        m_unk_1F4.push_back(new Menus::IgmRestartMenu());
        m_unk_1F4.push_back(new Menus::IgmDebugMenu());
        m_unk_1F4.push_back(new Menus::IgmCheatsMenu());
        m_unk_1F4.push_back(new Menus::MpInGameMenu());
        m_unk_1F4.push_back(new Menus::IgmControlsMenu());
        m_unk_1F4.push_back(new Menus::IgmCustomizeControls());
        m_unk_1F4.push_back(new Menus::IgmOptionsSound());
        m_unk_1F4.push_back(new Menus::IgmDisplay());
        m_unk_1F4.push_back(new Menus::IgmShopMenu());
        m_unk_1F4.push_back(new Menus::IgmShopProtectionMenu());
        m_unk_1F4.push_back(new Menus::IgmShopSpecialMenu());
        m_unk_1F4.push_back(new Menus::IgmShopAmunitionMenu());
        m_unk_1F4.push_back(new Menus::IGMWeaponSelectMenu());
        m_unk_1F4.push_back(new Menus::OnlineInviteFriendsMenu());
        m_unk_1F4.push_back(new Menus::IgmShopBuyMoreCoinsMenu());
        m_unk_1F4.push_back(new Menus::IgmShopUnlocksMenu());
        m_unk_1F4.push_back(new Menus::IgmUnlockPistolsMenu());
        m_unk_1F4.push_back(new Menus::IgmUnlockShotgunsMenu());
        m_unk_1F4.push_back(new Menus::IgmUnlockSmgsMenu());
        m_unk_1F4.push_back(new Menus::IgmUnlockAssaultRiflesMenu());
        m_unk_1F4.push_back(new Menus::IgmUnlockSkillsMenu());
        m_unk_1F4.push_back(new Menus::IgmShopAmmoMenu());
        m_unk_1F4.push_back(new Menus::IgmShopExplosiveAmmunitionMenu());
        m_unk_1F4.push_back(new Menus::SummaryScreen());
        m_unk_1F4.push_back(new Menus::IgmHelp());
        m_unk_1F4.push_back(new Menus::IgmShopExtendedMagsMenu());
        m_unk_1F4.push_back(new Menus::DetectGamepad(33));
        m_unk_1F4.push_back(new Menus::CustomizeGamepad(34));
        rootName = "HUD_dummy";
    }

    for (int i = 0; i < static_cast<int>(m_unk_1F4.size()); ++i)
        m_myMenuFX->RegisterState(m_unk_1F4[i], rootName);
}

void FlashManager::SetButtonVisible(int buttonId, bool visible)
{
    FlashEventableObject *object = m_evManager->GetObject(buttonId);
    if (object) {
        if (visible)
            object->SetState(STATE_ENABLED);
        else
            object->SetState(STATE_HIDDEN);
    } else {
        FLASH_DBG(14, "Can not set visibility over object which is not in FlashEventManager");
    }
}

bool FlashManager::IsButtonVisible(int buttonId)
{
    FlashEventableObject *object = m_evManager->GetObject(buttonId);
    if (object)
        return object->m_unk_4 != STATE_HIDDEN;
    FLASH_DBG(14, "IsButtonVisible failed, object not found");
    return false;
}

MenuState *FlashManager::GetHud()
{
    MenuFX *menuFX = m_myMenuFX;
    return menuFX->GetState("Hud");
}

gameswf::array<gameswf::character *> *FlashManager::FindCharacters(gameswf::character *a_character, const char *text, int value) const
{
    RenderFX *renderFX = m_myMenuFX;
    return renderFX->FindCharacters(a_character, text, value);
}

void FlashManager::LoadSwf(const char *name)
{
    char path[64];
    sprintf(path, "%s_Mac.swf", name);

    if (!g_device->m_fileSystem->existFile(path)) {
        sprintf(path, "%s_Mac.swf", name);
        if (!g_device->m_fileSystem->existFile(path)) {
            return;
        }
    }

    m_myMenuFX->Load(path, 0);

    if (m_myMenuFX->GetRoot()) {
        m_unk_B4 = static_cast<float>(m_myMenuFX->GetRoot()->get_movie_width()) /
                   static_cast<float>(g_ScreenW);
        m_unk_B8 = static_cast<float>(m_myMenuFX->GetRoot()->get_movie_height()) /
                   static_cast<float>(g_ScreenH);
    } else {
        m_unk_B4 = 1.0f;
        m_unk_B8 = 1.0f;
    }

    gameswf::array<gameswf::character *> *widgets =
        m_myMenuFX->FindCharacters(m_myMenuFX->GetFlashRoot(), "widget", 0);
    for (int i = 0; i < widgets->m_unk_4; ++i) {
        widgets->m_unk_0[i]->m_unk_9B = false;
    }
}

gameswf::root *FlashManager::GetFlashRoot() const
{
    RenderFX *renderFX = m_myMenuFX;
    return renderFX->GetRoot();
}

bool FlashManager::GetLetterSpacing(const char *text, float &value) const
{
    return m_letterSpacingData.GetLetterSpacing(text, value);
}

bool FlashManager::LetterSpacingData::GetLetterSpacing(const char *name, float &spacing) const
{
    unsigned int resolution = Application::GetInstance()->m_unk_88;
    if (resolution < COUNT_OF(m_unk_0)) {
        m_unk_F0 = m_unk_0[resolution].find(name);
        if (m_unk_F0 != m_unk_0[resolution].end()) {
            spacing = m_unk_F0->second;
            return true;
        }
    }
    return false;
}

bool FlashManager::UpdateScoreBoard()
{
    MenuFX::State *state = m_myMenuFX->GetCurrentState();
    if (state != 0 && strstr(state->pad_8, "MpInGameMenu") != 0)
    {
        static_cast<Menus::MpInGameMenu *>(state)->m_flashDeathMatchTable->FillInTableRows();
        return true;
    }
    return false;
}

Menus::ConfrimForActionMenuState *FlashManager::ConfrimForActionMenu()
{
    MenuFX::State *state = m_myMenuFX->GetCurrentState();
    if (state != 0 && strstr(state->pad_8, "ConfrimForActionMenuState") != 0)
        return static_cast<Menus::ConfrimForActionMenuState *>(state);
    return 0;
}

Menus::MainMenuConfirm *FlashManager::ConfirmForActionMainMenu()
{
    MenuFX::State *state = m_myMenuFX->GetCurrentState();
    if (state != 0 && strstr(state->pad_8, "MainMenuConfirm") != 0)
        return static_cast<Menus::MainMenuConfirm *>(state);
    return 0;
}

void FlashManager::SetCustomButtonPosition(int x, int y, int buttonId)
{
    for (int i = 0; i < m_unk_20C.size(); ++i) {
        if (read_again(m_unk_20C[i]->m_unk_8) == buttonId && m_unk_20C[i]) {
            FlashEventableObject *object = m_unk_20C[i];
            switch (buttonId) {
            case BUTTON_SLOMO:
                static_cast<SlomoButton *>(object)->SetPos(x, y, true);
                static_cast<FlashButton *>(m_unk_20C[5])->SetPos(x, y, true);
                static_cast<FlashButton *>(m_unk_20C[6])->SetPos(x, y, true);
                break;
            case BUTTON_CROUCH:
                static_cast<StanceButton *>(object)->SetPos(x, y, true);
                break;
            case BUTTON_PRIMARY:
            case BUTTON_MELEE:
            case BUTTON_SPRINT:
                static_cast<FlashButton *>(object)->SetPos(x, y, true);
                break;
            }
        }
    }
}


void FlashManager::ResetButtonPositions()
{
    for (int index = 0; index < m_unk_20C.size(); ++index)
    {
        FlashEventableObject *object = m_unk_20C[index];
        if (object == 0)
            continue;

        switch (object->m_unk_8)
        {
        case 1:
            static_cast<FlashButton *>(object)->SetPos(m_unk_200[0].X, m_unk_200[0].Y, true);
            break;
        case 0xc:
            static_cast<SlomoButton *>(object)->SetPos(m_unk_200[1].X, m_unk_200[1].Y, true);
            static_cast<FlashButton *>(m_unk_20C[5])->SetPos(m_unk_200[1].X, m_unk_200[1].Y, true);
            static_cast<FlashButton *>(m_unk_20C[6])->SetPos(m_unk_200[1].X, m_unk_200[1].Y, true);
            break;
        case 0xd:
            static_cast<StanceButton *>(object)->SetPos(m_unk_200[2].X, m_unk_200[2].Y, true);
            break;
        case 0xf:
            static_cast<FlashButton *>(object)->SetPos(m_unk_200[3].X, m_unk_200[3].Y, true);
            break;
        case 0xb:
            static_cast<FlashButton *>(object)->SetPos(m_unk_200[4].X, m_unk_200[4].Y, true);
            break;
        default:
            break;
        }
    }
}

FlashEventManager *FlashManager::GetEvManager()
{
    return m_evManager;
}

void FlashManager::SetVisible(bool visible)
{
    m_visible = visible;
}

void FlashManager::DestroyStates()
{
    for (int index = 0; index < static_cast<int>(m_unk_1F4.size()); ++index)
    {
        if (m_unk_1F4[index] != 0)
        {
            delete m_unk_1F4[index];
            m_unk_1F4[index] = 0;
        }
    }
    m_unk_1F4.clear();
}

void FlashManager::DestroyWidgets()
{
    for (int index = 0; index < static_cast<int>(m_unk_C8.size()); ++index)
    {
        if (m_unk_C8[index] != 0)
        {
            delete m_unk_C8[index];
            m_unk_C8[index] = 0;
        }
    }
    m_unk_C8.clear();
}

int FlashManager::GetWidgetsCount() const
{
    return static_cast<int>(m_unk_C8.size());
}

MenuWidget *FlashManager::GetWidget(int index)
{
    if (index < 0)
        return 0;
    if (static_cast<unsigned int>(index) >= m_unk_C8.size())
        return 0;
    return m_unk_C8[index];
}

bool FlashManager::AreAnimsEnabled() const
{
    return m_unk_C1;
}

void FlashManager::EnableAnims(bool enabled)
{
    m_unk_C1 = enabled;
}

int FlashManager::GetDepth() const
{
    return m_myMenuFX->m_unk_114.m_unk_4;
}
