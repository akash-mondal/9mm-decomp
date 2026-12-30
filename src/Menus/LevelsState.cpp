#include "glitch/ps/PSConstants.h"

#include "Menus/LevelsState.h"

#include "game/Application.h"

#include "game/CArmorManager.h"

#include "game/CBulletTime.h"

#include "game/CGameProgress.h"

#include "game/CGameSettings.h"

#include "game/CStrings.h"

#include "game/FlashButton.h"

#include "game/FlashEventManager.h"

#include "game/FlashManager.h"

#include "game/GS_Loading.h"

#include "game/LevelInfo.h"

#include "game/MenuWidget.h"

#include "game/RotateJoystick.h"

#include "game/VoxSoundManager.h"

#include "gameswf/character.h"

#include "glitch/core/vector3d.h"

#include <algorithm>

#include <cstdio>

#include <cstdlib>

extern int g_ScreenW;

extern int g_ScreenH;

void GXCharToChar(char *, const char *, bool);

void FLASH_DBG(int, char *, ...);

enum
{
    LEVEL_COUNT = 12,

    // behind the level buttons: both arrows, back, unlock, joystick
    OTHER_BUTTON_COUNT = 5,

    LANGUAGE_5 = 5,
    LANGUAGE_9 = 9,

    EVENT_NOTHING = -1,
    EVENT_PRESS = 0,
    EVENT_DRAG = 1,
    EVENT_RELEASE = 2,

    BUTTON_NONE = -1,
    BUTTON_SPLASH = 5,
    BUTTON_BACK = 0x104,
    BUTTON_UNLOCK = 0x117,
    BUTTON_FIRST_LEVEL = 0x197,
    BUTTON_LAST_LEVEL = 0x1a2,
    BUTTON_ARROW_LEFT = 0x1a3,
    BUTTON_ARROW_RIGHT = 0x1a4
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
static inline int GetNearestLevel(const LevelsState *menu)
{
    int count = menu->m_unk_5C.size();
    int smallestDistance = 9999;
    int nearest = -1;
    for (int i = 0; i != count - (OTHER_BUTTON_COUNT - 1); ++i) {
        int distance = abs(i * menu->m_unk_C4 - menu->m_unk_C8);
        if (smallestDistance > distance) {
            smallestDistance = distance;
            nearest = i;
        }
    }
    return nearest;
}
}

namespace Menus {
bool LevelsState::Notify(const MenuWidget *, int)
{
    return false;
}
}

namespace Menus {
void LevelsState::UpdateLevelIndexAfterRelease()
{
    int distance = abs(m_unk_FC - m_unk_100);
    if (distance <= m_unk_F4)
        return;

    int levels = distance / m_unk_C4 + 1;
    if (m_unk_FC > m_unk_100) {
        m_unk_104 += levels;
        if (m_unk_104 > m_unk_5C.size() - (OTHER_BUTTON_COUNT + 1))
            m_unk_104 = m_unk_5C.size() - (OTHER_BUTTON_COUNT + 1);
    } else {
        m_unk_104 -= levels;
        if (m_unk_104 < 0)
            m_unk_104 = 0;
    }
    FocusButton(m_unk_104);
}
}

namespace Menus {
void LevelsState::FocusLeftControl()
{
    m_eventInfo.m_unk_C = EVENT_RELEASE;
    if (m_unk_104 > 0) {
        --m_unk_104;
        FocusButton(m_unk_104);
    }
}
}

namespace Menus {
void LevelsState::FocusRightControl()
{
    m_eventInfo.m_unk_C = EVENT_RELEASE;
    if (m_unk_104 + 1 < m_unk_10C.size()) {
        ++m_unk_104;
        FocusButton(m_unk_104);
    }
}
}

namespace Menus {
void LevelsState::FocusLowerControl()
{
    MenuState::FocusRightControl();
}
}

namespace Menus {
void LevelsState::FocusUpperControl()
{
    MenuState::FocusRightControl();
}
}

namespace Menus {
void LevelsState::SetButtonPosition(int index, int x)
{
    FlashButton *button = static_cast<FlashButton *>(m_unk_5C[index]);
    float smallestScale = 0.5f;
    float halfWidth = g_ScreenW / 2;
    float distance = abs(x - g_ScreenW / 2);
    float scale = (distance * 0.5f + (halfWidth - distance)) / halfWidth;
    scale = std::max(scale, smallestScale);

    button->m_unk_14.SetPosition(x, g_ScreenH / 2);
    button->m_unk_14.SetScaleAndRotation(scale, scale, 0.0f);
}
}

namespace Menus {
void LevelsState::InitButtons()
{
    for (int index = 0; index != m_unk_10C.size(); ++index) {
        m_unk_5C.push_back(new FlashButton(m_unk_10C[index].c_str(), BUTTON_FIRST_LEVEL + index, NULL, -1, false, false));
    }

    m_unk_5C.push_back(new FlashButton("btn_arrow_lvls_left", BUTTON_ARROW_LEFT, NULL, -1, false, false));
    m_unk_5C.push_back(new FlashButton("btn_arrow_lvls_right", BUTTON_ARROW_RIGHT, NULL, -1, false, false));
    m_unk_5C.push_back(new FlashButton("btn_back", BUTTON_BACK, "txt_back", 84, false, false));
    m_unk_5C.push_back(new FlashButton("btn_unlock", BUTTON_UNLOCK, "txt_unlock_level", 800, false, false));
    m_unk_5C.push_back(new RotateJoystick());
}
}

namespace Menus {
void LevelsState::LostFocus()
{
    MenuState::LostFocus();
    GetFlashEventManager()->RemoveAllObjects();
    GetFlashEventManager()->SetHandler(NULL);
}
}

namespace Menus {
void LevelsState::HandleMouseMoveEvent(const SEventInfo &event)
{
    if (event.m_unk_20 == BUTTON_SPLASH)
        return;

    if (m_unk_A4 != -1) {
        if (m_unk_5C[m_unk_A4]->m_unk_8 == event.m_unk_20)
            return;

        if (m_unk_5C[m_unk_A4]->m_unk_4 == FlashEventableObject::E_STATE_8)
            m_unk_5C[m_unk_A4]->SetState(FlashEventableObject::E_STATE_0);
        m_unk_A4 = -1;
    }

    int index = 0;
    for (std::vector<FlashEventableObject *>::iterator it = m_unk_5C.begin(); it != m_unk_5C.end(); ++it, ++index) {
        if ((*it)->m_unk_8 == event.m_unk_20) {
            m_unk_A4 = index;
            break;
        }
    }

    if (m_unk_A4 != -1) {
        m_unk_5C[m_unk_A4]->SetState(FlashEventableObject::E_STATE_8);
        VoxSoundManager::GetInstance()->Play("sfx_tap_continue", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
    }
}
}

namespace Menus {
void LevelsState::UpdateButtonPositions()
{
    int nearest = GetNearestLevel(this);
    for (int i = nearest - 2; i != nearest + 3; ++i) {
        if (i < 0 || i > static_cast<int>(m_unk_5C.size()) - (OTHER_BUTTON_COUNT + 1))
            continue;
        SetButtonPosition(i, g_ScreenW / 2 - m_unk_C8 + i * m_unk_C4);
    }

    TakeBounds();
}
}

namespace Menus {
void LevelsState::UpdateLockedLevels()
{
    for (int i = 0; i < m_unk_118.size(); ++i)
        FlashManager::GetInstance()->SetVisible(m_unk_118[i].c_str(), !CGameProgress::GetInstance()->m_unk_8[i], false);
}
}

namespace Menus {
void LevelsState::GotFocus()
{
    MenuState::GotFocus();

    FlashManager *flash = FlashManager::GetInstance();
    m_unk_C8 = 0;
    m_eventInfo.m_unk_C = EVENT_NOTHING;
    m_unk_F8 = false;
    m_unk_FC = 0;
    m_unk_100 = 0;
    m_unk_104 = 0;
    m_unk_108 = BUTTON_NONE;
    FlashManager::GetInstance()->SetVisible("mc_logo", false, false);

    for (int i = 0; i < m_unk_5C.size(); ++i)
        GetFlashEventManager()->Add(m_unk_5C[i]);

    float scale = Application::GetInstance()->m_unk_88 == LANGUAGE_5 || Application::GetInstance()->m_unk_88 == LANGUAGE_9 ? 0.8f : 1.0f;
    char text[1024];
    GXCharToChar(text, GetString(23), false);
    flash->SetTextScaled("txt_level01", text, false, scale);
    GXCharToChar(text, GetString(24), false);
    flash->SetTextScaled("txt_level02", text, false, scale);
    GXCharToChar(text, GetString(25), false);
    flash->SetTextScaled("txt_level03", text, false, Application::GetInstance()->m_unk_88 == LANGUAGE_9 ? 0.7f : scale);
    GXCharToChar(text, GetString(26), false);
    flash->SetTextScaled("txt_level04", text, false, scale);
    GXCharToChar(text, GetString(27), false);
    flash->SetTextWithCorrection("txt_level05", text, false, -28.0f, scale);
    GXCharToChar(text, GetString(28), false);
    flash->SetTextScaled("txt_level06", text, false, scale);
    GXCharToChar(text, GetString(29), false);
    flash->SetTextScaled("txt_level07", text, false, scale);
    GXCharToChar(text, GetString(30), false);
    flash->SetTextScaled("txt_level08", text, false, scale);
    GXCharToChar(text, GetString(31), false);
    flash->SetTextScaled("txt_level09", text, false, scale);
    GXCharToChar(text, GetString(32), false);
    flash->SetTextScaled("txt_level10", text, false, scale);
    GXCharToChar(text, GetString(33), false);
    flash->SetTextScaled("txt_level11", text, false, scale);
    GXCharToChar(text, GetString(34), false);
    flash->SetTextScaled("txt_level12", text, false, scale);

    FlashManager::GetInstance()->SetVisible("levels_highilght", false, false);
    GetFlashEventManager()->SetHandler(this);
    UpdateLockedLevels();
    GetFlashEventManager()->GetObject(BUTTON_UNLOCK)->SetVisible(false);
    CGameSettings::GetInstance()->m_unk_4 = false;
}
}

namespace Menus {
void LevelsState::StartLevel(int level)
{
    LevelInfo *levelInfo = GetLevelInfoSP(level);
    if (!levelInfo->m_mapPath[0])
        return;

    if (!CGameProgress::GetInstance()->m_unk_8[level])
        return;

    LostFocus();

    VoxSoundManager::GetInstance()->Play("sfx_menu_confirm_level", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);

    GS_Loading *loading = new GS_Loading();
    loading->m_unk_18.assign(GetLevelInfoSP(level)->m_mapPath);

    Application::GetInstance()->DeleteSaveGame();

    CGameProgress::GetInstance()->m_unk_0 = level;
    CGameProgress::GetInstance()->m_unk_4 = 0;
    CGameProgress::GetInstance()->Save();
    CGameProgress::GetInstance()->m_trophyManager.OnSpLevelStart();
    CGameProgress::GetInstance()->m_upgradesManager.m_armorManager->ActivateArmor(true);

    FlashManager::GetInstance()->PopAll();
    Application::GetInstance()->m_gxStateStack.ClearStateStack();
    Application::GetInstance()->m_gxStateStack.PushState(loading);
}
}

namespace Menus {
void LevelsState::Update()
{
    int deltaTime = CBulletTime::GetInstance()->GetTimeDelta();

    if (m_eventInfo.m_unk_C == EVENT_RELEASE) {
        int target = m_unk_104 * m_unk_C4;
        float step = abs(target - m_unk_C8) * 4.5f * (deltaTime / 1000.0f) + 0.5f;
        if (target > m_unk_C8) {
            m_unk_C8 += static_cast<int>(step + 0.5f);
            if (m_unk_C8 > target)
                m_unk_C8 = target;
        } else {
            m_unk_C8 -= static_cast<int>(step + 0.5f);
            if (m_unk_C8 < target)
                m_unk_C8 = target;
        }
    }

    MenuState::Update();

    if (!m_unk_124)
        UpdateButtonPositions();

    if (m_unk_124) {
        gameswf::character *highlight = FlashManager::GetInstance()->FindElement("levels_highilght");
        if (highlight && highlight->get_play_state() == 1) {
            m_unk_124 = false;
            if (m_unk_128 > -1)
                StartLevel(m_unk_128);
        }
    }
}
}

namespace Menus {
void LevelsState::HandleEvent(const SEventInfo &event)
{
    if (MenuState::m_eventInfo.m_unk_4 == 0)
        MenuState::m_eventInfo = event;
    MenuState::m_eventInfo.m_unk_4 = 0;

    switch (event.m_unk_C) {
    case EVENT_PRESS:
        if (m_eventInfo.m_unk_C == EVENT_RELEASE || m_eventInfo.m_unk_C < 0) {
            m_unk_FC = event.m_unk_18;
            m_unk_108 = event.m_unk_20;
        }
        if (m_eventInfo.m_unk_C == EVENT_PRESS && m_eventInfo.m_unk_20 != BUTTON_BACK && event.m_unk_20 != BUTTON_BACK) {
            m_unk_C8 = m_unk_C8 + m_eventInfo.m_unk_18 - event.m_unk_18;
            if (abs(m_eventInfo.m_unk_18 - event.m_unk_18) > m_unk_F4)
                m_unk_F8 = true;
        }
        m_eventInfo = event;
        break;

    case EVENT_DRAG:
        m_eventInfo = event;
        break;

    case EVENT_RELEASE:
        m_unk_100 = event.m_unk_18;
        UpdateLevelIndexAfterRelease();
        m_eventInfo = event;

        switch (event.m_unk_20) {
        case BUTTON_SPLASH:
        case BUTTON_FIRST_LEVEL ... BUTTON_LAST_LEVEL: {
            int nearest = GetNearestLevel(this);
            int distance = abs(nearest * m_unk_C4 - m_unk_C8);
            if (!m_unk_F8 && event.m_unk_20 != BUTTON_SPLASH && distance < m_unk_F4 && nearest == event.m_unk_20 - BUTTON_FIRST_LEVEL) {
                m_unk_128 = nearest;
                if (CGameProgress::GetInstance()->m_unk_8[m_unk_128]) {
                    GetFlashEventManager()->GetObject(BUTTON_BACK)->SetState(FlashEventableObject::E_STATE_4);
                    int x;
                    int y;
                    static_cast<FlashButton *>(GetFlashEventManager()->GetObject(event.m_unk_20))->GetPos(x, y);
                    FlashManager::GetInstance()->SetVisible("levels_highilght", true, false);
                    FlashManager::GetInstance()->SetPosition("levels_highilght", x, y);
                    FlashManager::GetInstance()->GotoFrame("levels_highilght", "start", true);
                    m_unk_124 = true;
                }
            }
            m_unk_F8 = false;
            break;
        }

        case BUTTON_UNLOCK:
            FlashManager::GetInstance()->SetVisible("levels_highilght", false, false);
            FLASH_DBG(8, "UNLOCK_LEVELS");
            for (int i = 0; i < LEVEL_COUNT; ++i)
                CGameProgress::GetInstance()->m_unk_8[i] = !CGameProgress::GetInstance()->m_unk_8[i];
            VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
            CGameProgress::GetInstance()->m_unk_8[0] = true;
            UpdateLockedLevels();
            break;

        case BUTTON_ARROW_LEFT:
            FocusLeftControl();
            VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
            break;

        case BUTTON_ARROW_RIGHT:
            FocusRightControl();
            VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
            break;

        case BUTTON_BACK:
            if (m_unk_108 == BUTTON_BACK) {
                FLASH_DBG(8, "BACK");
                VoxSoundManager::GetInstance()->Play("sfx_menu_back", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
                FlashManager::GetInstance()->PopMenu(false);
            }
            break;
        }
        break;
    }
}
}

namespace Menus {
LevelsState::~LevelsState()
{
}
}

namespace Menus {
LevelsState::LevelsState()
    : MenuState("LevelsMenu")
    , m_unk_C4((g_ScreenW * 3) / 7)
    , m_unk_F4(4)
    , m_unk_F8(false)
    , m_unk_104(0)
    , m_unk_108(-1)
    , m_unk_124(false)
    , m_unk_128(-1)
{
    m_unk_90.push_back(3);

    char buttonName[16];
    char lockedButtonName[20];
    std::vector<std::string> &buttonNames = m_unk_10C;
    std::vector<std::string> &lockedButtonNames = m_unk_118;
    for (int level = 0; level < LEVEL_COUNT; ++level) {
        if (level <= 8) {
            sprintf(buttonName, "btn_level0%d", level + 1);
            sprintf(lockedButtonName, "btn_level0%d_lock", level + 1);
        } else {
            sprintf(buttonName, "btn_level%d", level + 1);
            sprintf(lockedButtonName, "btn_level%d_lock", level + 1);
        }

        buttonNames.push_back(std::string(buttonName));
        lockedButtonNames.push_back(std::string(lockedButtonName));
    }

    m_eventInfo.m_unk_C = EVENT_NOTHING;
    InitButtons();
}
}
