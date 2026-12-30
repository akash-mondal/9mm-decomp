#include "Menus/IgmDisplay.h"
#include "game/CGameSettings.h"
#include "game/CLevel.h"
#include "game/FlashEventManager.h"
#include "game/FlashManager.h"
#include "game/FlashSliderCopSt.h"
#include "game/FlashSwitchButton.h"
#include "game/FlashSwitchButtonCopSt.h"
#include "game/VoxSoundManager.h"
#include "glitch/core/vector3d.h"
#include "game/MenuState.h"
#include "functions.h"
#include "globals.h"

extern FlashEventManager *fn_0009d69b();
extern bool *g_00514950;
extern void fn_00443bc4(int, char *, ...);

namespace Menus {

bool IgmDisplay::Notify(const MenuWidget *, int)
{
    return true;
}

IgmDisplay::~IgmDisplay()
{
}

IgmDisplay::IgmDisplay()
    : MenuState("IgmDisplay")
{
}

void IgmDisplay::LostFocus()
{
    MenuState::LostFocus();
    FlashManager::GetInstance()->SetVisible("widgetIGM", false, false);
    fn_0009d69b()->RemoveAllObjects();
    fn_0009d69b()->SetHandler(0);
}

void IgmDisplay::SetBrightness(int firstValue, int secondValue)
{
    m_flashSliderCopSt->SetPos(firstValue, secondValue);

    if (!CGameSettings::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 53, "../../src/GameSettings.h");
    }
    CGameSettings::Singleton->m_unk_70 = m_flashSliderCopSt->FloatValue();

    CLevel::GetLevel()->StartPostEffect(10);

    if (!CGameSettings::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 53, "../../src/GameSettings.h");
    }
    CLevel::GetLevel()->SetEffectBrightnessParams(CGameSettings::Singleton->m_unk_70);

    m_flashSliderCopSt->UpdateSliderText();

    if (!CGameSettings::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 53, "../../src/GameSettings.h");
    }
    fn_00443bc4(8, "brightness: %f", CGameSettings::Singleton->m_unk_70);
}

void IgmDisplay::UpdateFocusedSlider(int id, int firstValue, int secondValue)
{
    if (id != 0x1b) {
        return;
    }

    SetBrightness(firstValue, secondValue);
    glitch::core::vector3df soundPosition = { 0.0f, 0.0f, 0.0f };

    if (!VoxSoundManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 61,
               "../../src/IO/Audio/VoxSoundManager.h");
    }
    VoxSoundManager::Singleton->Play("sfx_menu_confirm", soundPosition, 0, false);
}

}

void Menus::IgmDisplay::Update()
{
    MenuState::Update();
    bool *ok = &is9mmFullscreen;
    m_flashSwitchButtonCopSt->On(is9mmFullscreen);
    m_flashSwitchButtonCopSt->SetSwitcherText(*ok);
}
