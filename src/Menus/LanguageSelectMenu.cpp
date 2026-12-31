#include "glitch/ps/PSConstants.h"

#include "Menus/LanguageSelectMenu.h"

#include "game/Application.h"

#include "game/CGameSettings.h"

#include "game/CStrings.h"

#include "game/FlashButton.h"

#include "game/FlashEventManager.h"

#include "game/FlashManager.h"

#include "game/GS_FlashMainMenu.h"

#include "game/GS_MainMenuLoading.h"

#include "game/MenuWidget.h"

#include "game/VoxSoundManager.h"

#include "game/gxStateStack.h"

#include "gameswf/character.h"

#include "glitch/core/position2d.h"

#include "glitch/core/vector3d.h"

void GXCharToChar(char *, const char *, bool);

void SetBlackScreen(bool);

enum
{
    MENU_LANGUAGE_SELECT = 19,

    EVENT_CLICK = 2,
    BUTTON_BACK = 260,
    BUTTON_ENGLISH = 282,
    BUTTON_GERMAN = 283,
    BUTTON_FRENCH = 284,
    BUTTON_ITALIAN = 285,
    BUTTON_SPANISH = 286,
    BUTTON_BRAZILIAN = 287,
    BUTTON_CHINESE = 288,
    BUTTON_JAPANESE = 289,
    BUTTON_KOREAN = 290,
    BUTTON_RUSSIAN = 291,
    OBJECT_HIGHLIGHT = 292,

    LANGUAGE_ENGLISH = 0,
    LANGUAGE_FRENCH = 1,
    LANGUAGE_GERMAN = 2,
    LANGUAGE_ITALIAN = 3,
    LANGUAGE_SPANISH = 4,
    LANGUAGE_JAPANESE = 5,
    LANGUAGE_KOREAN = 6,
    LANGUAGE_CHINESE = 7,
    LANGUAGE_BRAZILIAN = 8,
    LANGUAGE_RUSSIAN = 9,

    // positions in the list of buttons
    LAST_LANGUAGE_BUTTON = 9,
    BACK_BUTTON = 10,

    STRING_LANGUAGE_TITLE = 0x410,
    STRING_BACK = 764
};

static FlashEventManager *GetFlashEventManager()
{
    return FlashManager::GetInstance()->GetEvManager();
}

namespace Menus {
bool LanguageSelectMenu::Notify(const MenuWidget *, int)
{
    return true;
}
}

namespace Menus {
void LanguageSelectMenu::FocusLowerControl()
{
    const int current = m_unk_A4;
    if (m_unk_B0 == current)
        return;

    int next;
    if (current == 1 || current == 4 || current == 7 || current == 9)
        next = 10;
    else
        next = current + 1;

    if (next != current && (m_unk_C2 || next != 10))
        FocusButton(next);
}
}

namespace Menus {
void LanguageSelectMenu::FocusRightControl()
{
    int next;
    if (m_unk_A4 > LAST_LANGUAGE_BUTTON)
        next = m_unk_A8;
    else
        next = m_unk_C4[m_unk_A4].right;

    if (m_unk_C2 || next != BACK_BUTTON)
        FocusButton(next);
}
}

namespace Menus {
void LanguageSelectMenu::FocusLeftControl()
{
    int next;
    if (m_unk_A4 > LAST_LANGUAGE_BUTTON)
        next = m_unk_A8;
    else
        next = m_unk_C4[m_unk_A4].left;

    if (m_unk_C2 || next != BACK_BUTTON)
        FocusButton(next);
}
}

namespace Menus {
void LanguageSelectMenu::FocusUpperControl()
{
    const int current = m_unk_A4;
    if (m_unk_B0 == current) {
        MenuState::FocusRightControl();
        return;
    }

    const int next = current > 0 ? current - 1 : 9;
    if (next != current && (m_unk_C2 || next != 10))
        FocusButton(next);
}
}

namespace Menus {
void LanguageSelectMenu::ShowHighlight(int objectId)
{
    m_unk_C1 = true;

    FlashButton *button = static_cast<FlashButton *>(GetFlashEventManager()->GetObject(OBJECT_HIGHLIGHT));
    FlashButton *object = static_cast<FlashButton *>(GetFlashEventManager()->GetObject(objectId));
    button->SetPos(object->GetPos().X, object->GetPos().Y, true);
    button->SetVisible(true);
    FlashManager::GetInstance()->GotoFrame("language_highlight", "start", true);
}
}

namespace Menus {
LanguageSelectMenu::~LanguageSelectMenu()
{
}
}

namespace Menus {
LanguageSelectMenu::LanguageSelectMenu()
    : MenuState("LanguageSelectMenu")
{
    m_unk_90.push_back(MENU_LANGUAGE_SELECT);
    m_unk_5C.push_back(new FlashButton("btn_en", BUTTON_ENGLISH, NULL, -1, false, false));
    m_unk_5C.push_back(new FlashButton("btn_jp", BUTTON_JAPANESE, NULL, -1, false, false));
    m_unk_5C.push_back(new FlashButton("btn_sp", BUTTON_SPANISH, NULL, -1, false, false));
    m_unk_5C.push_back(new FlashButton("btn_it", BUTTON_ITALIAN, NULL, -1, false, false));
    m_unk_5C.push_back(new FlashButton("btn_ch", BUTTON_CHINESE, NULL, -1, false, false));
    m_unk_5C.push_back(new FlashButton("btn_fr", BUTTON_FRENCH, NULL, -1, false, false));
    m_unk_5C.push_back(new FlashButton("btn_de", BUTTON_GERMAN, NULL, -1, false, false));
    m_unk_5C.push_back(new FlashButton("btn_ru", BUTTON_RUSSIAN, NULL, -1, false, false));
    m_unk_5C.push_back(new FlashButton("btn_br", BUTTON_BRAZILIAN, NULL, -1, false, false));
    m_unk_5C.push_back(new FlashButton("btn_kr", BUTTON_KOREAN, NULL, -1, false, false));
    m_unk_5C.push_back(new FlashButton("btn_back", BUTTON_BACK, "txt_back", STRING_BACK, false, false));
    m_unk_5C.push_back(new FlashButton("language_highlight", OBJECT_HIGHLIGHT, NULL, -1, false, false));

    m_unk_C4[0].left = 8;
    m_unk_C4[1].left = 9;
    m_unk_C4[2].left = 0;
    m_unk_C4[3].left = 1;
    m_unk_C4[4].left = 7;
    m_unk_C4[5].left = 2;
    m_unk_C4[6].left = 3;
    m_unk_C4[7].left = 4;
    m_unk_C4[8].left = 5;
    m_unk_C4[9].left = 6;
    m_unk_C4[0].right = 2;
    m_unk_C4[1].right = 3;
    m_unk_C4[2].right = 5;
    m_unk_C4[3].right = 6;
    m_unk_C4[4].right = 7;
    m_unk_C4[5].right = 8;
    m_unk_C4[6].right = 9;
    m_unk_C4[7].right = 4;
    m_unk_C4[8].right = 0;
    m_unk_C4[9].right = 1;
}
}

namespace Menus {
void LanguageSelectMenu::GotFocus()
{
    MenuState::GotFocus();
    FlashManager::GetInstance()->SetVisible("btn_back", true, false);

    FlashManager *flashManager = FlashManager::GetInstance();
    CStrings *strings = Application::GetInstance()->m_unk_44;
    char buffer[1024];
    GXCharToChar(buffer, strings->m_unk_0 + strings->m_unk_4[STRING_LANGUAGE_TITLE], false);
    flashManager->SetText("txt_title_language", buffer, false);
    flashManager->SetVisible("txt_title_language", true, false);
    flashManager->SetVisible("btn_moregames", false, false);
    flashManager->SetVisible("btn_gllive", false, false);

    if (Application::GetInstance()->m_unk_88 == -1) {
        GetFlashEventManager()->GetObject(BUTTON_BACK)->SetVisible(false);
        m_unk_C2 = false;
    } else {
        m_unk_C2 = true;
    }

    static_cast<FlashButton *>(GetFlashEventManager()->GetObject(OBJECT_HIGHLIGHT))->SetVisible(false);
    m_unk_C1 = false;
    m_unk_C3 = true;
    GetFlashEventManager()->SetHandler(this);
}
}

namespace Menus {
void LanguageSelectMenu::Update()
{
    MenuState::Update();
    FlashManager::GetInstance()->SetVisible("txt_title_language", true, false);

    if (m_unk_C1) {
        gameswf::character *highlight = FlashManager::GetInstance()->FindElement("language_highlight");
        if (!highlight || highlight->get_play_state() == 1) {
            FlashManager::GetInstance()->PopMenu(false);
            if (CGameSettings::GetInstance()->m_unk_8 != 2) {
                Application::GetInstance()->m_gxStateStack.ClearStateStack();
                GS_FlashMainMenu::s_showSplash = true;
                GS_MainMenuLoading *loading = new GS_MainMenuLoading(false);
                Application::GetInstance()->m_gxStateStack.PushState(loading);
                SetBlackScreen(false);
                CGameSettings::GetInstance()->m_unk_8 = 0;
            }
        }
    }

    if (CGameSettings::GetInstance()->m_unk_8 == 2) {
        Application::GetInstance()->m_gxStateStack.ClearStateStack();
        GS_MainMenuLoading *loading = new GS_MainMenuLoading(false);
        Application::GetInstance()->m_gxStateStack.PushState(loading);
        SetBlackScreen(false);
    }
}
}

namespace Menus {
void LanguageSelectMenu::LostFocus()
{
    MenuState::LostFocus();
    GetFlashEventManager()->RemoveAllObjects();
    GetFlashEventManager()->SetHandler(0);

    if (CGameSettings::GetInstance()->m_unk_8 == 0 && m_unk_C1)
        CGameSettings::GetInstance()->m_unk_8 = 2;
}
}

namespace Menus {
void LanguageSelectMenu::HandleEvent(const SEventInfo &event)
{
    if (m_eventInfo.m_unk_4 == 0 && event.m_unk_C == EVENT_CLICK)
        m_eventInfo = event;
    m_eventInfo.m_unk_4 = 0;

    if (!m_unk_C3)
        return;
    if (event.m_unk_C != EVENT_CLICK)
        return;

    switch (event.m_unk_20) {
    case BUTTON_ENGLISH:
        SetBlackScreen(true);
        Application::GetInstance()->m_unk_88 = LANGUAGE_ENGLISH;
        Application::GetInstance()->LoadStrings("MAIN");
        ShowHighlight(BUTTON_ENGLISH);
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        m_unk_C3 = false;
        break;
    case BUTTON_GERMAN:
        SetBlackScreen(true);
        Application::GetInstance()->m_unk_88 = LANGUAGE_GERMAN;
        Application::GetInstance()->LoadStrings("MAIN");
        ShowHighlight(BUTTON_GERMAN);
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        m_unk_C3 = false;
        break;
    case BUTTON_FRENCH:
        SetBlackScreen(true);
        Application::GetInstance()->m_unk_88 = LANGUAGE_FRENCH;
        Application::GetInstance()->LoadStrings("MAIN");
        ShowHighlight(BUTTON_FRENCH);
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        m_unk_C3 = false;
        break;
    case BUTTON_ITALIAN:
        SetBlackScreen(true);
        Application::GetInstance()->m_unk_88 = LANGUAGE_ITALIAN;
        Application::GetInstance()->LoadStrings("MAIN");
        ShowHighlight(BUTTON_ITALIAN);
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        m_unk_C3 = false;
        break;
    case BUTTON_SPANISH:
        SetBlackScreen(true);
        Application::GetInstance()->m_unk_88 = LANGUAGE_SPANISH;
        Application::GetInstance()->LoadStrings("MAIN");
        ShowHighlight(BUTTON_SPANISH);
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        m_unk_C3 = false;
        break;
    case BUTTON_BRAZILIAN:
        SetBlackScreen(true);
        Application::GetInstance()->m_unk_88 = LANGUAGE_BRAZILIAN;
        Application::GetInstance()->LoadStrings("MAIN");
        ShowHighlight(BUTTON_BRAZILIAN);
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        m_unk_C3 = false;
        break;
    case BUTTON_CHINESE:
        SetBlackScreen(true);
        Application::GetInstance()->m_unk_88 = LANGUAGE_CHINESE;
        Application::GetInstance()->LoadStrings("MAIN");
        ShowHighlight(BUTTON_CHINESE);
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        m_unk_C3 = false;
        break;
    case BUTTON_JAPANESE:
        SetBlackScreen(true);
        Application::GetInstance()->m_unk_88 = LANGUAGE_JAPANESE;
        Application::GetInstance()->LoadStrings("MAIN");
        ShowHighlight(BUTTON_JAPANESE);
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        m_unk_C3 = false;
        break;
    case BUTTON_KOREAN:
        SetBlackScreen(true);
        Application::GetInstance()->m_unk_88 = LANGUAGE_KOREAN;
        Application::GetInstance()->LoadStrings("MAIN");
        ShowHighlight(BUTTON_KOREAN);
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        m_unk_C3 = false;
        break;
    case BUTTON_RUSSIAN:
        SetBlackScreen(true);
        Application::GetInstance()->m_unk_88 = LANGUAGE_RUSSIAN;
        Application::GetInstance()->LoadStrings("MAIN");
        ShowHighlight(BUTTON_RUSSIAN);
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        m_unk_C3 = false;
        break;
    case BUTTON_BACK:
        if (!m_unk_C1) {
            VoxSoundManager::GetInstance()->Play("sfx_menu_back", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
            FlashManager::GetInstance()->PopMenu(false);
        }
        break;
    }
    CGameSettings::GetInstance()->Save();
}
}
