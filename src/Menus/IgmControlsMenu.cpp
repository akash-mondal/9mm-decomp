#include "Menus/IgmControlsMenu.h"
#include "game/FlashEventManager.h"
#include "game/FlashManager.h"
#include "game/FlashSliderCopSt.h"
#include "game/CGameSettings.h"

#include <stdio.h>

static FlashEventManager *GetFlashEventManager()
{
    return FlashManager::GetInstance()->GetEvManager();
}

namespace Menus {

bool IgmControlsMenu::Notify(const MenuWidget*, int)
{
    return false;
}

void IgmControlsMenu::Update()
{
    MenuState::Update();
}

IgmControlsMenu::~IgmControlsMenu()
{
}

IgmControlsMenu::IgmControlsMenu()
    : MenuState("widgetIGM")
{
}

void IgmControlsMenu::LostFocus()
{
    MenuState::LostFocus();
    FlashManager *manager = FlashManager::GetInstance();
    manager->SetVisible("widgetIGM", false, false);
    FlashEventManager *eventManager = GetFlashEventManager();
    eventManager->RemoveAllObjects();

    eventManager = GetFlashEventManager();
    eventManager->SetHandler(NULL);
}

void IgmControlsMenu::SetSensitivity(int first, int second)
{
    m_flashSliderCopSt->SetPos(first, second);
    float sensitivity = m_flashSliderCopSt->FloatValue();
    if (sensitivity < 0.05f)
        sensitivity = 0.05f;

    if (CGameSettings::Singleton == 0)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 53, "../../src/GameSettings.h");
    CGameSettings::Singleton->m_unk_54 = sensitivity;
}

void IgmControlsMenu::UpdateFocusedSlider(int, int first, int second)
{
    SetSensitivity(first, second);
}

}
