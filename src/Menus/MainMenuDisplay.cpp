#include "glitch/ps/PSConstants.h"

#include "Menus/MainMenuDisplay.h"

#include "Menus/IgmDisplay.h"

#include "Menus/MainMenuConfirm.h"

#include "game/Application.h"

#include "game/CGameSettings.h"

#include "game/CLevel.h"

#include "game/CStrings.h"

#include "game/FlashButton.h"

#include "game/FlashEventManager.h"

#include "game/FlashManager.h"

#include "game/FlashMultilevelSlider.h"

#include "game/FlashSliderCopSt.h"

#include "game/FlashSwitchButton.h"

#include "game/FlashSwitchButtonCopSt.h"

#include "game/GS_FlashMainMenu.h"

#include "game/MenuWidget.h"

#include "game/VoxSoundManager.h"

#include "game/gxStateStack.h"

#include "glitch/core/vector3d.h"

#include <cstdio>

void FLASH_DBG(int, char *, ...);

void GXCharToChar(char *, const char *, bool);

int S_GetTime();

unsigned int GetCurrentGameResolution();

unsigned int *GetSupportedResolutions(int &);

void ChangeGameResolution(int);

void SetBlackScreen(bool);

extern bool is9mmFullscreen;

extern bool needToggleFullscreen;

extern bool storeResolutionValue;

extern bool g_00518e3b;

enum
{
    MENU_KEY_BACK = 11,

    EVENT_PRESS = 0,
    EVENT_CLICK = 2,

    BUTTON_IGM_BACK = 20,
    SLIDER_IGM_BRIGHTNESS = 27,
    BUTTON_IGM_FULLSCREEN = 28,

    BUTTON_BACK = 260,
    SLIDER_BRIGHTNESS = 296,
    BUTTON_FULLSCREEN = 297,
    SLIDER_RESOLUTION = 301,
    BUTTON_CHANGE_RESOLUTION = 302,

    STATE_DRAGGED = 10,
    FULLSCREEN_SWITCH_DELAY = 650,
    CONFIRM_KEEP_RESOLUTION = 32,

    STRING_BACK = 84,
    SLIDER_TEXT_BRIGHTNESS = 84,
    STRING_FULLSCREEN_ON = 1352,
    STRING_FULLSCREEN_OFF = 1353
};

static FlashEventManager *GetFlashEventManager()
{
    return FlashManager::GetInstance()->GetEvManager();
}

int GetCurrentResolutionIndex();

namespace Menus {
bool MainMenuDisplay::Notify(const MenuWidget *, int)
{
    return true;
}
}

namespace Menus {
bool IgmDisplay::Notify(const MenuWidget *, int)
{
    return true;
}
}

namespace Menus {
void IgmDisplay::Update()
{
    MenuState::Update();
    m_flashSwitchButtonCopSt->On(is9mmFullscreen);
    m_flashSwitchButtonCopSt->SetSwitcherText(is9mmFullscreen);
}
}

namespace Menus {
void MainMenuDisplay::LostFocus()
{
    MenuState::LostFocus();
    GetFlashEventManager()->RemoveAllObjects();
    GetFlashEventManager()->SetHandler(NULL);
}
}

namespace Menus {
IgmDisplay::~IgmDisplay()
{
}
}

namespace Menus {
MainMenuDisplay::~MainMenuDisplay()
{
}
}

namespace Menus {
IgmDisplay::IgmDisplay()
    : MenuState("IgmDisplay")
{
    m_unk_90.push_back(MENU_KEY_BACK);

    m_flashSliderCopSt = new FlashSliderCopSt("btn_brightness_slider", "btn_brightness_slider_bg", "txt_brightness",
                                              SLIDER_IGM_BRIGHTNESS, 0, SLIDER_TEXT_BRIGHTNESS);
    m_unk_5C.push_back(m_flashSliderCopSt);

    m_flashSwitchButtonCopSt = new FlashSwitchButtonCopSt(false, BUTTON_IGM_FULLSCREEN, "btn_fullscreen_switchon", "btn_fullscreen_switchoff",
                                                          "btn_fullscreen_switch_bg", "txt_fullscreen",
                                                          STRING_FULLSCREEN_ON, STRING_FULLSCREEN_OFF, false);
    m_unk_5C.push_back(m_flashSwitchButtonCopSt);

    m_flashButton = new FlashButton("btn_igmback", BUTTON_IGM_BACK, "txt_back", STRING_BACK, false, false);
    m_unk_5C.push_back(m_flashButton);
}
}

int GetCurrentResolutionIndex()
{
    int count = 0;
    unsigned int *resolutions = GetSupportedResolutions(count);
    unsigned int current = GetCurrentGameResolution();

    int index = -1;
    while (index < count) {
        ++index;
        if (resolutions[index] == current)
            break;
    }
    delete[] resolutions;
    return index;
}

namespace Menus {
MainMenuDisplay::MainMenuDisplay()
    : MenuState("MainMenuDisplay")
{
    m_flashMultilevelSlider = 0;
    m_unk_90.push_back(0x14);

    m_flashSliderCopSt = new FlashSliderCopSt(
        "btn_brightness_slider", "btn_brightness_slider_bg",
        "txt_brightness_label", SLIDER_BRIGHTNESS, 0, 0x54d);
    m_unk_5C.push_back(m_flashSliderCopSt);

    m_flashSwitchButtonCopSt = new FlashSwitchButtonCopSt(
        false, BUTTON_FULLSCREEN, "btn_fullscreen_switchon", "btn_fullscreen_switchoff",
        "btn_fullscreen_switch_bg", "txt_fullscreen", 0x548, 0x549, false);
    m_unk_5C.push_back(m_flashSwitchButtonCopSt);

    int resolutionCount = 0;
    unsigned int *resolutions = GetSupportedResolutions(resolutionCount);
    if (resolutions)
        delete[] resolutions;

    m_flashMultilevelSlider = new FlashMultilevelSlider(
        "btn_resolution_slider", "btn_resolution_slider_bg",
        "txt_resolution_slider", SLIDER_RESOLUTION, 0, 0x58a, resolutionCount);
    m_unk_5C.push_back(m_flashMultilevelSlider);

    m_unk_E0 = new FlashButton("btn_change_res", BUTTON_CHANGE_RESOLUTION, "txt_change_res", 0x53, false, false);
    m_unk_5C.push_back(m_unk_E0);

    m_unk_D0 = new FlashButton("btn_back", BUTTON_BACK, "txt_back", 0x54, false, false);
    m_unk_5C.push_back(m_unk_D0);

    m_unk_E5 = false;
}
}

namespace Menus {
void IgmDisplay::LostFocus()
{
    MenuState::LostFocus();
    FlashManager::GetInstance()->SetVisible("widgetIGM", false, false);
    GetFlashEventManager()->RemoveAllObjects();
    GetFlashEventManager()->SetHandler(0);
}
}

namespace Menus {
void MainMenuDisplay::Update()
{
    m_flashSwitchButtonCopSt->On(is9mmFullscreen);
    m_flashSwitchButtonCopSt->SetSwitcherText(is9mmFullscreen);
    MenuState::Update();

    if (!m_unk_E4)
        return;

    m_unk_E4 = false;
    int level = m_flashMultilevelSlider->GetCurrentLevel();
    int resolutionCount = 0;
    unsigned int *resolutions = GetSupportedResolutions(resolutionCount);
    char buffer[128];
    sprintf(buffer, "%d x %d", resolutions[level] >> 16, resolutions[level] & 0xffff);
    if (resolutions)
        delete[] resolutions;

    FlashManager::GetInstance()->SetText("txt_screenresnum_label", "", false);
    FlashManager::GetInstance()->SetText("txt_screenresnum_label", "", false);
    FlashManager::GetInstance()->SetText("txt_screenresnum_label2", buffer, false);
    FlashManager::GetInstance()->SetVisible("txt_screenresnum_label2", true, false);
}
}

namespace Menus {
void MainMenuDisplay::GotFocus()
{
    MenuState::GotFocus();

    char buffer[128];
    CStrings *strings = Application::GetInstance()->m_unk_44;
    GXCharToChar(buffer, strings->m_unk_0 + strings->m_unk_4[0x1540 / 4], false);
    FlashManager::GetInstance()->SetText("txt_title_display", buffer, false);
    FlashManager::GetInstance()->SetVisible("txt_title_display", true, false);

    if (!Application::GetInstance()->m_unk_B7) {
        m_flashSliderCopSt->SetState(4);
        FlashManager::GetInstance()->SetVisible("txt_brightness_label", false, false);
        FlashManager::GetInstance()->SetVisible("btn_brightness_slider", false, false);
        FlashManager::GetInstance()->SetVisible("btn_brightness_slider_bg", false, false);
    }

    strings = Application::GetInstance()->m_unk_44;
    GXCharToChar(buffer, strings->m_unk_0 + strings->m_unk_4[0x1628 / 4], false);
    FlashManager::GetInstance()->SetText("txt_screenres_label", buffer, false);
    FlashManager::GetInstance()->SetVisible("txt_screenres_label", true, false);

    unsigned int resolution = GetCurrentGameResolution();
    sprintf(buffer, "%d x %d", resolution >> 16, resolution & 0xffff);

    FlashManager::GetInstance()->SetText("txt_screenresnum_label", "", false);
    FlashManager::GetInstance()->SetText("txt_screenresnum_label2", "", false);
    FlashManager::GetInstance()->SetText("txt_screenresnum_label2", buffer, false);
    FlashManager::GetInstance()->SetVisible("txt_screenresnum_label2", true, false);
    FlashManager::GetInstance()->SetVisible("btn_resolution_left", false, false);
    FlashManager::GetInstance()->SetVisible("btn_resolution_right", false, false);

    int resolutionIndex = GetCurrentResolutionIndex();
    m_flashMultilevelSlider->SetCurrentLevel(resolutionIndex);
    m_unk_E4 = false;

    m_flashSwitchButtonCopSt->On(is9mmFullscreen);
    m_flashSwitchButtonCopSt->PrepSwitcher();

    FlashManager::GetInstance()->SetVisible("btn_quality_switchon", false, false);
    FlashManager::GetInstance()->SetVisible("btn_quality_switchoff", false, false);
    FlashManager::GetInstance()->SetVisible("btn_quality_switch_bg", false, false);
    FlashManager::GetInstance()->SetVisible("txt_high_quality", false, false);

    if (Application::GetInstance()->m_unk_B7) {
        m_flashSliderCopSt->SetValue(static_cast<int>(100.0f * CGameSettings::GetInstance()->m_unk_70));
        m_flashSliderCopSt->UpdateSliderText();
        m_flashSliderCopSt->UpdateSliderPosition();
    }

    m_unk_E8 = S_GetTime();
    GetFlashEventManager()->SetHandler(this);
}
}

namespace Menus {
void IgmDisplay::SetBrightness(int firstValue, int secondValue)
{
    m_flashSliderCopSt->SetPos(firstValue, secondValue);

    CGameSettings::GetInstance()->m_unk_70 = m_flashSliderCopSt->FloatValue();

    CLevel::GetLevel()->StartPostEffect(10);

    CLevel::GetLevel()->SetEffectBrightnessParams(CGameSettings::GetInstance()->m_unk_70);

    m_flashSliderCopSt->UpdateSliderText();

    FLASH_DBG(8, "brightness: %f", CGameSettings::GetInstance()->m_unk_70);
}
}

namespace Menus {
void IgmDisplay::GotFocus()
{
    MenuState::GotFocus();
    FlashManager::GetInstance()->SetVisible("widgetIGM", true, false);

    char buffer[128];
    CStrings *strings = Application::GetInstance()->m_unk_44;
    GXCharToChar(buffer, strings->m_unk_0 + strings->m_unk_4[0x1540 / 4], false);
    FlashManager::GetInstance()->SetText("txt_title_display", buffer, false);
    FlashManager::GetInstance()->SetVisible("txt_title_display", true, false);

    if (Application::GetInstance()->m_unk_B7) {
        strings = Application::GetInstance()->m_unk_44;
        GXCharToChar(buffer, strings->m_unk_0 + strings->m_unk_4[0x1534 / 4], false);
        FlashManager::GetInstance()->SetText("txt_brightness_label", buffer, false);
        FlashManager::GetInstance()->SetVisible("txt_brightness_label", true, false);
    } else {
        m_flashSliderCopSt->SetState(4);
        FlashManager::GetInstance()->SetVisible("txt_brightness_label", false, false);
        FlashManager::GetInstance()->SetVisible("btn_brightness_slider", false, false);
        FlashManager::GetInstance()->SetVisible("btn_brightness_slider_bg", false, false);
    }

    m_flashSwitchButtonCopSt->On(is9mmFullscreen);
    m_flashSwitchButtonCopSt->PrepSwitcher();

    if (Application::GetInstance()->m_unk_B7) {
        m_flashSliderCopSt->SetValue(static_cast<int>(100.0f * CGameSettings::GetInstance()->m_unk_70));
        m_flashSliderCopSt->UpdateSliderText();
        m_flashSliderCopSt->UpdateSliderPosition();
    }

    m_unk_D4 = S_GetTime();
    GetFlashEventManager()->SetHandler(this);
}
}

namespace Menus {
void MainMenuDisplay::SetBrightness(int x, int y)
{
    m_flashSliderCopSt->SetPos(x, y);
    CGameSettings::GetInstance()->m_unk_70 = m_flashSliderCopSt->FloatValue();
    m_flashSliderCopSt->UpdateSliderText();
    FLASH_DBG(8, "brightness: %f", CGameSettings::GetInstance()->m_unk_70);
}
}

namespace Menus {
void IgmDisplay::UpdateFocusedSlider(int id, int firstValue, int secondValue)
{
    if (id != SLIDER_IGM_BRIGHTNESS) {
        return;
    }

    SetBrightness(firstValue, secondValue);

    VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
}
}

namespace Menus {
void IgmDisplay::HandleEvent(const SEventInfo &event)
{
    if (m_eventInfo.m_unk_4 == 0 && event.m_unk_C == EVENT_CLICK)
        m_eventInfo = event;
    m_eventInfo.m_unk_4 = 0;

    if (event.m_unk_C == EVENT_PRESS) {
        if (event.m_unk_20 == SLIDER_IGM_BRIGHTNESS) {
            if (event.m_weaponSwitcher->m_unk_C == STATE_DRAGGED)
                SetBrightness(event.m_unk_18, event.m_unk_1C);
            if (!m_unk_D0) {
                m_unk_D0 = true;
                m_flashButton->SetEnable(false);
                m_unk_B8 = true;
            }
        }
    } else if (event.m_unk_C == EVENT_CLICK) {
        if (m_unk_D0) {
            m_unk_D0 = false;
            m_flashButton->SetEnable(true);
            m_unk_B8 = false;
            m_unk_BC = -1;
            if (event.m_unk_20 == SLIDER_IGM_BRIGHTNESS) {
                VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
                SetBrightness(event.m_unk_18, event.m_unk_1C);
            }
        } else {
            switch (event.m_unk_20) {
            case BUTTON_IGM_BACK:
                VoxSoundManager::GetInstance()->Play("sfx_dealer_int_wrong_answer", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
                FlashManager::GetInstance()->PopMenu(false);
                break;
            case BUTTON_IGM_FULLSCREEN: {
                VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
                int now = S_GetTime();
                if (now - m_unk_D4 > FULLSCREEN_SWITCH_DELAY) {
                    m_unk_D4 = now;
                    needToggleFullscreen = true;
                }
                break;
            }
            }
        }
    }
}
}

namespace Menus {
void MainMenuDisplay::UpdateFocusedSlider(int id, int x, int y)
{
    if (id == SLIDER_BRIGHTNESS) {
        SetBrightness(x, y);
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
    } else if (id == SLIDER_RESOLUTION) {
        m_flashMultilevelSlider->SetCurrentLevel(x);
        m_unk_E4 = true;
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
    }
}
}

namespace Menus {
void MainMenuDisplay::HandleEvent(const SEventInfo &event)
{
    if (m_eventInfo.m_unk_4 == 0 && event.m_unk_C == EVENT_CLICK)
        m_eventInfo = event;
    m_eventInfo.m_unk_4 = 0;

    if (event.m_unk_C == EVENT_PRESS) {
        if (event.m_unk_20 == SLIDER_BRIGHTNESS) {
            if (event.m_weaponSwitcher->m_unk_C == STATE_DRAGGED)
                SetBrightness(event.m_unk_18, event.m_unk_1C);
            if (!m_unk_E5) {
                m_unk_E5 = true;
                m_unk_D0->SetEnable(false);
                m_flashSwitchButtonCopSt->SetEnable(false);
                m_flashMultilevelSlider->SetEnable(false);
                m_unk_B8 = true;
            }
        } else if (event.m_unk_20 == SLIDER_RESOLUTION) {
            m_flashMultilevelSlider->SetPos(event.m_unk_18, event.m_unk_1C);
            m_unk_E4 = true;
            if (!m_unk_E5) {
                m_unk_E5 = true;
                m_unk_D0->SetEnable(false);
                m_flashSwitchButtonCopSt->SetEnable(false);
                m_flashSliderCopSt->SetEnable(false);
                m_unk_B8 = true;
            }
        }
    } else if (event.m_unk_C == EVENT_CLICK) {
        if (m_unk_E5) {
            m_unk_E5 = false;
            m_unk_D0->SetEnable(true);
            m_flashSwitchButtonCopSt->SetEnable(true);
            m_flashMultilevelSlider->SetEnable(true);
            m_flashSliderCopSt->SetEnable(true);
            m_unk_B8 = false;
            m_unk_BC = -1;
            switch (event.m_unk_20) {
            case SLIDER_BRIGHTNESS:
                VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
                SetBrightness(event.m_unk_18, event.m_unk_1C);
                break;
            case SLIDER_RESOLUTION:
                VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
                m_flashMultilevelSlider->SetPos(event.m_unk_18, event.m_unk_1C);
                break;
            }
        } else {
            switch (event.m_unk_20) {
            case BUTTON_BACK:
                VoxSoundManager::GetInstance()->Play("sfx_menu_back", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
                FlashManager::GetInstance()->PopMenu(false);
                break;
            case BUTTON_CHANGE_RESOLUTION: {
                VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
                int current = GetCurrentResolutionIndex();
                int selected = m_flashMultilevelSlider->GetCurrentLevel();
                if (current != selected) {
                    SetBlackScreen(true);
                    storeResolutionValue = false;
                    ChangeGameResolution(selected);
                    g_00518e3b = true;
                    Application::GetInstance()->m_gxStateStack.ClearStateStack();
                    Application::GetInstance()->m_gxStateStack.PushState(new GS_FlashMainMenu(true));
                    SetBlackScreen(false);
                    FlashManager::GetInstance()->PushMenu("MainMenuConfirm", false);
                    FlashManager::GetInstance()->ConfirmForActionMainMenu()->SetConfirmActionType(CONFIRM_KEEP_RESOLUTION);
                    FlashManager::GetInstance()->ConfirmForActionMainMenu()->ShowConfirmText();
                }
                break;
            }
            case BUTTON_FULLSCREEN: {
                VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
                int now = S_GetTime();
                if (now - m_unk_E8 > FULLSCREEN_SWITCH_DELAY) {
                    m_unk_E8 = now;
                    needToggleFullscreen = true;
                }
                break;
            }
            }
        }
    }
}
}
