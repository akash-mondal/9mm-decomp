#include "Menus/MainMenuControls.h"
#include "game/CGameSettings.h"
#include "game/FlashEventManager.h"
#include "game/FlashSliderCopSt.h"

#include <stdio.h>

extern FlashEventManager *fn_0017768d();

namespace Menus {

void MainMenuControls::UpdateFocusedSlider(int, int sensitivity, int value)
{
    SetSensitivity(sensitivity, value);
}

void MainMenuControls::SetSensitivity(int firstValue, int secondValue)
{
    m_flashSliderCopSt->SetPos(firstValue, secondValue);

    float sensitivity = m_flashSliderCopSt->FloatValue();
    if (sensitivity < 0.05f)
        sensitivity = 0.05f;

    if (!CGameSettings::Singleton)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 53, "../../src/GameSettings.h");
    CGameSettings::Singleton->m_unk_54 = sensitivity;
}

MainMenuControls::~MainMenuControls()
{
}

void MainMenuControls::LostFocus()
{
    MenuState::LostFocus();
    fn_0017768d()->RemoveAllObjects();
    fn_0017768d()->SetHandler(0);
}

void MainMenuControls::Update()
{
    MenuState::Update();
}

bool MainMenuControls::Notify(const MenuWidget *, int)
{
    return true;
}

}
