#include "Menus/MainMenuDisplay.h"
#include "game/Application.h"
#include "game/CGameSettings.h"
#include "game/CStrings.h"
#include "game/FlashButton.h"
#include "game/FlashEventManager.h"
#include "game/FlashManager.h"
#include "game/FlashMultilevelSlider.h"
#include "game/FlashSliderCopSt.h"
#include "game/FlashSwitchButton.h"
#include "game/FlashSwitchButtonCopSt.h"

extern void GXCharToChar(char *, const char *, bool);
extern int S_GetTime();
extern int GetCurrentResolutionIndex();
extern unsigned int GetCurrentGameResolution();
extern unsigned int *GetSupportedResolutions(int &);
extern FlashEventManager *fn_0009d69b();

template <>
void std::vector<int>::push_back(const int &) __attribute__((noinline));
template <>
void std::vector<FlashEventableObject *>::push_back(
    FlashEventableObject *const &) __attribute__((noinline));

namespace Menus {

inline __attribute__((used, noinline)) MainMenuDisplay::~MainMenuDisplay()
{
}

MainMenuDisplay::MainMenuDisplay()
    : MenuState("MainMenuDisplay")
{
    m_flashMultilevelSlider = 0;
    m_unk_90.push_back(0x14);

    m_flashSliderCopSt = new FlashSliderCopSt(
        "btn_brightness_slider", "btn_brightness_slider_bg",
        "txt_brightness_label", 0x128, 0, 0x54d);
    m_unk_5C.push_back(m_flashSliderCopSt);

    m_flashSwitchButtonCopSt = new FlashSwitchButtonCopSt(
        false, 0x129, "btn_fullscreen_switchon", "btn_fullscreen_switchoff",
        "btn_fullscreen_switch_bg", "txt_fullscreen", 0x548, 0x549, false);
    m_unk_5C.push_back(m_flashSwitchButtonCopSt);

    int resolutionCount = 0;
    unsigned int *resolutions = GetSupportedResolutions(resolutionCount);
    if (resolutions)
        delete[] resolutions;

    m_flashMultilevelSlider = new FlashMultilevelSlider(
        "btn_resolution_slider", "btn_resolution_slider_bg",
        "txt_resolution_slider", 0x12d, 0, 0x58a, resolutionCount);
    m_unk_5C.push_back(m_flashMultilevelSlider);

    m_unk_E0 = new FlashButton("btn_change_res", 0x12e, "txt_change_res", 0x53, false, false);
    m_unk_5C.push_back(m_unk_E0);

    m_unk_D0 = new FlashButton("btn_back", 0x104, "txt_back", 0x54, false, false);
    m_unk_5C.push_back(m_unk_D0);

    m_unk_E5 = false;
}

void MainMenuDisplay::Update()
{
    bool *fullscreen = *reinterpret_cast<bool **>(0x514950);
    m_flashSwitchButtonCopSt->On(*fullscreen);
    m_flashSwitchButtonCopSt->SetSwitcherText(*fullscreen);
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

    FlashManager::GetInstance()->SetText("txt_screenresnum_label", reinterpret_cast<const char *>(0x44e404), false);
    FlashManager::GetInstance()->SetText("txt_screenresnum_label", reinterpret_cast<const char *>(0x44e404), false);
    FlashManager::GetInstance()->SetText("txt_screenresnum_label2", buffer, false);
    FlashManager::GetInstance()->SetVisible("txt_screenresnum_label2", true, false);
}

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

    FlashManager::GetInstance()->SetText("txt_screenresnum_label", reinterpret_cast<const char *>(0x44e404), false);
    FlashManager::GetInstance()->SetText("txt_screenresnum_label2", reinterpret_cast<const char *>(0x44e404), false);
    FlashManager::GetInstance()->SetText("txt_screenresnum_label2", buffer, false);
    FlashManager::GetInstance()->SetVisible("txt_screenresnum_label2", true, false);
    FlashManager::GetInstance()->SetVisible("btn_resolution_left", false, false);
    FlashManager::GetInstance()->SetVisible("btn_resolution_right", false, false);

    int resolutionIndex = GetCurrentResolutionIndex();
    m_flashMultilevelSlider->SetCurrentLevel(resolutionIndex);
    m_unk_E4 = false;

    m_flashSwitchButtonCopSt->On(**reinterpret_cast<bool **>(0x514950));
    m_flashSwitchButtonCopSt->PrepSwitcher();

    FlashManager::GetInstance()->SetVisible("btn_quality_switchon", false, false);
    FlashManager::GetInstance()->SetVisible("btn_quality_switchoff", false, false);
    FlashManager::GetInstance()->SetVisible("btn_quality_switch_bg", false, false);
    FlashManager::GetInstance()->SetVisible("txt_high_quality", false, false);

    if (Application::GetInstance()->m_unk_B7) {
        if (!CGameSettings::Singleton) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x35, "../../src/GameSettings.h");
        }
        m_flashSliderCopSt->SetValue(static_cast<int>(100.0f * CGameSettings::Singleton->m_unk_70));
        m_flashSliderCopSt->UpdateSliderText();
        m_flashSliderCopSt->UpdateSliderPosition();
    }

    m_unk_E8 = S_GetTime();
    fn_0009d69b()->SetHandler(this);
}

}
