#include "Menus/IgmUnlockAssaultRiflesMenu.h"
#include "game/MenuWidget.h"
#include "functions.h"
#include "globals.h"
#include "game/Application.h"
#include "game/MenuState.h"

bool Menus::IgmUnlockAssaultRiflesMenu::Notify(const MenuWidget *menuWidget, int value)
{
    return 1;
}

Menus::IgmUnlockAssaultRiflesMenu::~IgmUnlockAssaultRiflesMenu()
{
}

void Menus::IgmUnlockAssaultRiflesMenu::Update()
{
    MenuState::Update();
    if (!m_unk_C1) {
        return;
    }
    int number = m_unk_C4;
    number += Application::GetInstance()->m_unk_74;
    m_unk_C4 = number;
    if (number > 299) {
        UpdateButtonPositions();
    }
}
