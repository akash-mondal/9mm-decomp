#include "glitch/ps/PSConstants.h"
#include "Menus/MainMenuInfo.h"
#include "Menus/MainMenuCredits.h"
#include "functions.h"
#include "game/Application.h"
#include "game/CGameProgress.h"
#include "game/CGameSettings.h"
#include "game/CStrings.h"
#include "game/EvKeyboard.h"
#include "game/FlashButton.h"
#include "game/FlashEventManager.h"
#include "game/FlashManager.h"
#include "game/GS_FlashMainMenu.h"
#include "game/SEventInfo.h"
#include "game/VoxSoundManager.h"
#include "game/gxStateStack.h"
#include "glitch/core/rect.h"
#include "glitch/core/vector3d.h"
#include <string.h>

char cheatButton1Name[11] = "btn_cheat1";
char cheatButton2Name[11] = "btn_cheat2";
char cheatButton3Name[11] = "btn_cheat3";

enum
{
    DEBUG_MENU = 8,

    EVENT_DRAG = 0,
    EVENT_CLICK = 2,

    BUTTON_BACK = 0x104,
    BUTTON_TWITTER = 0x110,
    BUTTON_ABOUT = 0x111,
    BUTTON_SCROLL = 0x112,
    BUTTON_CHEAT_1 = 0x114,
    BUTTON_CHEAT_2 = 0x115,
    BUTTON_CHEAT_3 = 0x116,

    KEY_RETURN = 0x0D,
    KEY_ESCAPE = 0x1B,
    KEY_SPACE = 0x20,

    MAX_CHEAT_CLICKS = 20,

    LANGUAGE_FRENCH = 1,
    LANGUAGE_KOREAN = 6,

    CREDITS_FIRST = 457,
    CREDITS_VERSION = 459,
    CREDITS_COPYRIGHT_1 = 462,
    CREDITS_COPYRIGHT_2 = 463,
    CREDITS_SKIPPED = 511,
    CREDITS_LAST = 554,
    CREDITS_COPYRIGHT_3 = 1191
};

static FlashEventManager *GetFlashEventManager();

static const char *GetString(int id)
{
    CStrings *strings = Application::GetInstance()->m_unk_44;
    return strings->m_unk_0 + strings->m_unk_4[id];
}

static inline bool IsKorean()
{
    return Application::GetInstance()->m_unk_88 == LANGUAGE_KOREAN;
}

namespace Menus {

void MainMenuCredits::GotFocus()
{
    MenuState::GotFocus();

    FlashManager *flashManager = FlashManager::GetInstance();
    static_cast<GS_FlashMainMenu *>(Application::GetInstance()->m_gxStateStack.CurrentState())->StopUpdateAndRender();
    m_unk_2A8 = 0.0f;
    m_unk_29C = false;

    for (int i = 0; i < m_unk_100; ++i) {
        flashManager->SetVisible(m_fieldNames[i], false, false);
        m_unk_284[i] = -1;
    }

    flashManager->SetVisible("mc_lines", false, false);
    flashManager->SetVisible("mc_eagle", false, false);
    flashManager->SetVisible("mc_circle", false, false);

    m_unk_2B8.clear();
    LoadTexts();
    CalculateTextParameters();

    bool isKorean = Application::GetInstance()->m_unk_88 == LANGUAGE_KOREAN;
    FlashManager *manager = FlashManager::GetInstance();
    manager->SetVisible("korean_ratings", isKorean, false);
    manager->SetVisible("grb_credits", false, false);
    manager->SetVisible("grb_credits1", false, false);
    manager->SetVisible("grb_credits2", false, false);
    m_unk_C8 = static_cast<int>(static_cast<float>(m_unk_C8) * manager->m_unk_B8);
    GetFlashEventManager()->SetHandler(this);
}

void MainMenuCredits::LoadTexts()
{
    char version[32];
    char text[1024];

    for (int id = m_unk_F4; id <= m_unk_F8; ++id) {
        if (id == CREDITS_COPYRIGHT_1 || id == CREDITS_COPYRIGHT_2 || id == CREDITS_COPYRIGHT_3) {
            GXCharToChar(text, GetString(id), Application::GetInstance()->m_unk_88 == LANGUAGE_FRENCH);
        } else {
            if (id == CREDITS_SKIPPED)
                continue;

            GXCharToChar(text, GetString(id), false);
            if (id == CREDITS_VERSION) {
                Application::GetInstance()->GetVersion(version);
                strcat(text, " ");
                strcat(text, version);
                strcat(text, "k");
            }
        }
        m_unk_2B8.push_back(text);
    }
}

MainMenuCredits::MainMenuCredits()
    : MenuState("MainMenuCredits")
{
    m_unk_90.push_back(22);
    m_unk_5C.push_back(new FlashButton("btn_back", BUTTON_BACK, "txt_back", 764, false, false));
    m_unk_5C.push_back(new FlashButton("btn_slider", BUTTON_SCROLL, 0, -1, false, false));
    new FlashButton(cheatButton3Name, BUTTON_CHEAT_3, 0, -1, false, false);

    m_unk_F4 = CREDITS_FIRST;
    m_unk_F8 = CREDITS_LAST;
    m_unk_2B8.reserve(98);
    m_unk_FC = m_unk_F8 + 1 - m_unk_F4;

    glitch::core::rect<int> bounds;
    FlashManager::GetInstance()->GetBounds(bounds, "text_fields_credits");
    m_unk_F0 = bounds.getHeight() / 2;
    m_unk_E4 = bounds.UpperLeftCorner.Y;

    int x = 0;
    int y = 0;
    FlashManager::GetInstance()->GetPosition("txt_field1", x, y);
    m_unk_E8 = x;
    m_unk_C4 = m_unk_F0 * 2;
    m_unk_C8 = static_cast<int>(40.0f / FlashManager::GetInstance()->m_unk_B8);
    m_unk_2A8 = 0.0f;
    m_unk_2AC = 30;

    m_unk_100 = 6;
    strcpy(m_fieldNames[0], "txt_field1");
    strcpy(m_fieldNames[1], "txt_field2");
    strcpy(m_fieldNames[2], "txt_field3");
    strcpy(m_fieldNames[3], "txt_field4");
    strcpy(m_fieldNames[4], "txt_field5");
    strcpy(m_fieldNames[5], "txt_field6");
    for (int i = 0; i < 6; ++i)
        m_unk_284[i] = -1;
}

MainMenuCredits::~MainMenuCredits()
{
}

void MainMenuInfo::HandleEvent(const SEventInfo &event)
{
    if (m_eventInfo.m_unk_4 == 0 && event.m_unk_C == EVENT_CLICK)
        m_eventInfo = event;

    if (event.m_unk_8) {
        switch (event.m_unk_20) {
        case BUTTON_CHEAT_1:
            ProcessInputCheats(1);
            FLASH_DBG(DEBUG_MENU, "CHEAT_1");
            break;
        case BUTTON_CHEAT_2:
            ProcessInputCheats(2);
            FLASH_DBG(DEBUG_MENU, "CHEAT_2");
            break;
        }
    }

    if (AllButtonsReady()) {
        m_eventInfo.m_unk_4 = 0;
        if (event.m_unk_C == EVENT_CLICK) {
            switch (event.m_unk_20) {
            case BUTTON_ABOUT:
                VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
                FlashManager::GetInstance()->PushMenu("MainMenuCredits", false);
                FLASH_DBG(DEBUG_MENU, "CREDITS");
                break;
            case BUTTON_TWITTER:
                VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
                FLASH_DBG(DEBUG_MENU, "TWITTER");
                break;
            case BUTTON_BACK:
                VoxSoundManager::GetInstance()->Play("sfx_menu_back", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
                FLASH_DBG(DEBUG_MENU, "BACK");
                FlashManager::GetInstance()->PopMenu(false);
                break;
            }
        }
    }
}

void MainMenuCredits::ProcessInputCheats(int cheat)
{
    static std::vector<int> goreModeClicks;
    static bool once = true;
    if (once) {
        goreModeClicks.push_back(3);
        goreModeClicks.push_back(3);
        goreModeClicks.push_back(3);
        goreModeClicks.push_back(3);
        goreModeClicks.push_back(3);
        once = false;
    }
    static int goreModeClicksNeeded = goreModeClicks.size();

    if (m_unk_2C4.size() < MAX_CHEAT_CLICKS) {
        m_unk_2C4.push_back(cheat);
    } else {
        m_unk_2C4.erase(m_unk_2C4.begin());
        m_unk_2C4.push_back(cheat);
    }

    int clickCount = m_unk_2C4.size();
    if (!CGameSettings::GetInstance()->m_unk_C && clickCount >= goreModeClicksNeeded) {
        for (int i = goreModeClicksNeeded - 1, j = clickCount - 1; i >= 0; --i, --j) {
            if (m_unk_2C4[j] != goreModeClicks[i])
                return;
        }
        EnableGoreMode();
    }
}

void MainMenuInfo::ProcessInputCheats(int cheat)
{
    static std::vector<int> cheatsClicks;
    static bool once = true;
    if (once) {
        cheatsClicks.push_back(1);
        cheatsClicks.push_back(1);
        cheatsClicks.push_back(1);
        cheatsClicks.push_back(2);
        cheatsClicks.push_back(2);
        cheatsClicks.push_back(2);
        cheatsClicks.push_back(1);
        cheatsClicks.push_back(1);
        cheatsClicks.push_back(1);
        once = false;
    }
    static int cheatsClicksNeeded = cheatsClicks.size();

    if (m_unk_C4.size() < MAX_CHEAT_CLICKS) {
        m_unk_C4.push_back(cheat);
    } else {
        m_unk_C4.erase(m_unk_C4.begin());
        m_unk_C4.push_back(cheat);
    }

    int clickCount = m_unk_C4.size();
    if (!CGameSettings::GetInstance()->m_unk_62 && clickCount >= cheatsClicksNeeded) {
        for (int i = cheatsClicksNeeded - 1, j = clickCount - 1; i >= 0; --i, --j) {
            if (m_unk_C4[j] != cheatsClicks[i])
                return;
        }
        EnableCheats();
    }
}

void MainMenuInfo::EnableCheats()
{
    FLASH_DBG(DEBUG_MENU, "CHEATS ENABLED!!!");

    VoxSoundManager::GetInstance()->Play("sfx_start_game", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);

    CGameSettings::GetInstance()->m_unk_62 = true;

    for (int index = 0; index < 12; ++index) {
        CGameProgress::GetInstance()->m_unk_8[index] = true;
    }
}

void MainMenuCredits::HandleEvent(const SEventInfo &event)
{
    if (m_eventInfo.m_unk_4 == 0 && event.m_unk_C == EVENT_CLICK)
        m_eventInfo = event;

    if (event.m_unk_8 && event.m_unk_20 == BUTTON_CHEAT_3) {
        FLASH_DBG(DEBUG_MENU, "CHEAT_3");
        ProcessInputCheats(3);
    }

    if (event.m_unk_C == EVENT_DRAG) {
        if (event.m_unk_20 == BUTTON_SCROLL) {
            if (!m_unk_29C) {
                m_unk_2A4 = m_unk_2A0 = event.m_unk_1C;
                m_unk_29C = true;
            } else {
                m_unk_2A4 = event.m_unk_1C;
                char text[20];
                itoa(m_unk_2A4 - m_unk_2A0, text);
                FLASH_DBG(DEBUG_MENU, text);
            }
        }
    } else if (event.m_unk_C == EVENT_CLICK) {
        switch (event.m_unk_20) {
        case BUTTON_BACK:
            VoxSoundManager::GetInstance()->Play("sfx_menu_back", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
            FLASH_DBG(DEBUG_MENU, "BACK");
            FlashManager::GetInstance()->PopMenu(false);
            break;
        case BUTTON_SCROLL:
            m_unk_29C = false;
            m_unk_2A8 += static_cast<float>(m_unk_2A0 - m_unk_2A4);
            m_unk_2A4 = 0;
            m_unk_2A0 = 0;
            if (m_unk_2A8 < 0.0f)
                m_unk_2A8 += static_cast<float>(m_unk_EC);
            else if (m_unk_2A8 > static_cast<float>(m_unk_EC))
                m_unk_2A8 -= static_cast<float>(m_unk_EC);
            break;
        }
    }

    m_eventInfo.m_unk_4 = 0;
}

void MainMenuCredits::EnableGoreMode()
{
    FLASH_DBG(DEBUG_MENU, "GORE MODE ENABLED!!!");
    VoxSoundManager::GetInstance()->Play("sfx_start_game", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
    CGameSettings::GetInstance()->m_unk_C = true;
}

void MainMenuCredits::CalculateTextParameters()
{
    FlashManager *flashManager = FlashManager::GetInstance();
    int textTop = 0;
    int lineHeight = m_unk_C4;

    m_unk_CC.push_back(textTop);
    m_unk_D8.push_back(m_unk_C4);

    Is1024x768Res();
    float scale = 2.0f / flashManager->m_unk_B8;

    for (int i = 0; i < m_unk_FC; ++i) {
        textTop = textTop + lineHeight + m_unk_C8;
        m_unk_CC.push_back(textTop);

        flashManager->SetText("txt_field1", m_unk_2B8[i].c_str(), false);
        lineHeight = static_cast<int>(static_cast<float>(flashManager->GetTextHeight("txt_field1")) * scale);
        m_unk_D8.push_back(lineHeight);
    }

    m_unk_EC = m_unk_CC.back() + m_unk_D8.back();
}

MainMenuInfo::MainMenuInfo()
    : MenuState("MainMenuInfo")
{
    m_unk_90.push_back(26);
    m_unk_5C.push_back(new FlashButton("btn_about", BUTTON_ABOUT, "txt_about", 134, false, false));
    m_unk_5C.push_back(new FlashButton("btn_twitter", BUTTON_TWITTER, 0, -1, false, false));
    m_unk_5C.push_back(new FlashButton(cheatButton1Name, BUTTON_CHEAT_1, 0, -1, false, false));
    m_unk_5C.push_back(new FlashButton(cheatButton2Name, BUTTON_CHEAT_2, 0, -1, false, false));
    m_unk_5C.push_back(new FlashButton("btn_back", BUTTON_BACK, "txt_back", 84, false, false));
}

void MainMenuInfo::Update()
{
    MenuState::Update();
    FlashManager::GetInstance();
}

void MainMenuCredits::LostFocus()
{
    MenuState::LostFocus();

    static_cast<GS_FlashMainMenu *>(Application::GetInstance()->m_gxStateStack.CurrentState())->StartUpdateAndRender();
    FlashManager::GetInstance()->SetVisible("mc_lines", true, false);
    FlashManager::GetInstance()->SetVisible("mc_eagle", true, false);
    FlashManager::GetInstance()->SetVisible("mc_circle", true, false);
    m_unk_29C = false;
    m_unk_2A8 = 0.0f;
    GetFlashEventManager()->RemoveAllObjects();
    GetFlashEventManager()->SetHandler(NULL);
}

static inline bool IsKorean()
{
    return Application::GetInstance()->m_unk_88 == 6;
}

void MainMenuInfo::GotFocus()
{
    MenuState::GotFocus();
    const bool korean = IsKorean();
    FlashManager *fm = FlashManager::GetInstance();
    fm->SetVisible("korean_ratings", korean, false);
    GetFlashEventManager()->SetHandler(this);
}

void MainMenuInfo::LostFocus()
{
    MenuState::LostFocus();
    FlashManager::GetInstance();
    FlashManager::GetInstance()->SetVisible("btn_back", false, false);
    GetFlashEventManager()->RemoveAllObjects();
    GetFlashEventManager()->SetHandler(NULL);
}

MainMenuInfo::~MainMenuInfo()
{
}

void MainMenuInfo::FocusUpperControl()
{
    int currentIndex = m_unk_A4;
    int excludedIndex = m_unk_B0;
    if (excludedIndex != currentIndex) {
        int index = currentIndex;
        do {
            --index;
            if (index < 0)
                index = m_unk_5C.size() - 1;
        } while ((excludedIndex != -1 && index == excludedIndex) ||
                 (m_unk_5C[index]->m_unk_4 != FlashEventableObject::E_STATE_0 && index != currentIndex) ||
                 m_unk_5C[index]->m_unk_8 == BUTTON_CHEAT_1 ||
                 m_unk_5C[index]->m_unk_8 == BUTTON_CHEAT_2);

        if (index != currentIndex)
            FocusButton(index);
    }
}

void MainMenuInfo::FocusLowerControl()
{
    int currentIndex = m_unk_A4;
    int excludedIndex = m_unk_B0;
    if (excludedIndex != currentIndex) {
        int index = currentIndex;
        do {
            ++index;
            if (index > m_unk_5C.size() - 1)
                index = 0;
        } while ((excludedIndex != -1 && index == excludedIndex) ||
                 (m_unk_5C[index]->m_unk_4 != FlashEventableObject::E_STATE_0 && index != currentIndex) ||
                 m_unk_5C[index]->m_unk_8 == BUTTON_CHEAT_1 ||
                 m_unk_5C[index]->m_unk_8 == BUTTON_CHEAT_2);

        if (index != currentIndex)
            FocusButton(index);
    }
}

void MainMenuCredits::HandleKeyboardEvent(EvKeyboard *event)
{
    if (!event->m_pressed)
        return;

    switch (event->m_keycode) {
    case KEY_RETURN:
    case KEY_SPACE:
        if (m_unk_A4 < 0 || m_unk_A4 > static_cast<int>(m_unk_5C.size()) - 1 || !m_unk_5C.size())
            break;
        DoClickOnButton(m_unk_5C[m_unk_A4]);
        break;
    case KEY_ESCAPE:
        if (m_flashEventableObject)
            DoClickOnButton(m_flashEventableObject);
        break;
    }
}

void MainMenuCredits::Update()
{
    MenuState::Update();

    int elapsed = Application::GetInstance()->m_unk_74;
    FLASH_DBG(DEBUG_MENU, "dt: %i", elapsed);

    if (!m_unk_29C) {
        m_unk_2A8 = (static_cast<float>(elapsed) / 1000.0f) * static_cast<float>(m_unk_2AC) + m_unk_2A8;
        if (m_unk_2A8 > static_cast<float>(m_unk_EC))
            m_unk_2A8 -= static_cast<float>(m_unk_EC);
    }

    RefreshTextPositions();
}

void MainMenuCredits::RefreshTextPositions()
{
    float scroll = m_unk_2A8 - static_cast<float>(m_unk_2A4) + static_cast<float>(m_unk_2A0);
    if (scroll < 0.0f)
        scroll += static_cast<float>(m_unk_EC);
    else if (scroll > static_cast<float>(m_unk_EC))
        scroll -= static_cast<float>(m_unk_EC);

    FlashManager *flashManager = FlashManager::GetInstance();
    int field = 0;
    for (int i = 1, text = 0; i < m_unk_FC + 1 && field < m_unk_100; ++i, ++text) {
        if (!(static_cast<float>(m_unk_CC[i] + m_unk_D8[i]) < scroll)
            && !(scroll + static_cast<float>(m_unk_F0 * 2) < static_cast<float>(m_unk_CC[i]))) {
            if (m_unk_284[field] != text) {
                m_unk_284[field] = text;
                flashManager->SetText(m_fieldNames[field], m_unk_2B8[text].c_str(), false);
            }
            flashManager->SetVisible(m_fieldNames[field], true, false);
            flashManager->SetPosition(m_fieldNames[field], m_unk_E8,
                static_cast<int>(static_cast<float>(m_unk_CC[i]) - scroll + static_cast<float>(m_unk_E4)));
            ++field;
        }
    }

    while (field < m_unk_100)
        flashManager->SetVisible(m_fieldNames[field++], false, false);
}

}

static FlashEventManager *GetFlashEventManager()
{
    return FlashManager::GetInstance()->GetEvManager();
}

namespace Menus {

bool MainMenuInfo::Notify(const MenuWidget *, int)
{
    return false;
}

void MainMenuCredits::HandleMouseMoveEvent(const SEventInfo &)
{
}

bool MainMenuCredits::Notify(const MenuWidget *, int)
{
    return true;
}

}
