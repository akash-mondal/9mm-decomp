#include "Menus/CustomizeGamepad.h"
#include "game/CGameSettings.h"
#include "game/EvKeyboard.h"
#include "game/FlashCharacter.h"
#include "game/FlashEventManager.h"
#include "game/FlashManager.h"
#include "functions.h"
#include "globals.h"

extern "C" FlashEventManager *fn_000a900b();

namespace Menus {

bool CustomizeGamepad::Notify(const MenuWidget *, int)
{
    return false;
}

void CustomizeGamepad::FocusUpperControl()
{
    unsigned int button = static_cast<unsigned int>(m_unk_A4);

    if ((button >= 1 && button <= 4) || (button >= 6 && button <= 9)) {
        FocusButton(button - 1);
    } else if (button == 0 || button == 5) {
        FocusButton(10);
    } else if (button == 12) {
        FocusButton(9);
    } else if (button == 13) {
        FocusButton(4);
    }
}

void CustomizeGamepad::FocusLowerControl()
{
    unsigned int button = static_cast<unsigned int>(m_unk_A4);

    if (button <= 3) {
        FocusButton(button + 1);
    } else if (button >= 5 && button <= 8) {
        FocusButton(button + 1);
    } else if (button == 4) {
        FocusButton(13);
    } else if (button == 9) {
        FocusButton(12);
    } else if (button == 10 || button == 11) {
        FocusButton(5);
    }
}

void CustomizeGamepad::FocusRightControl()
{
    unsigned int button = static_cast<unsigned int>(m_unk_A4);

    if (button <= 4) {
        FocusButton(button + 5);
    } else if (button >= 5 && button <= 9) {
        FocusButton(button - 5);
    } else if (button == 10) {
        FocusButton(11);
    } else if (button == 11) {
        FocusButton(10);
    } else if (button == 12) {
        FocusButton(13);
    } else if (button == 13) {
        FocusButton(12);
    }
}

void CustomizeGamepad::FocusLeftControl()
{
    FocusRightControl();
}

void CustomizeGamepad::HandleKeyboardEvent(EvKeyboard *event)
{
    if (!m_unk_134)
        MenuState::HandleKeyboardEvent(event);
}

void CustomizeGamepad::UpdateButtonsImages()
{
    for (int index = 0; index < 16; ++index) {
        FlashCharacter *character = m_unk_E4[index];
        if (character)
            character->SetPosition(-1000, -1000);
    }

    UpdateButtonImage(0);
    for (int index = 1; index < 10; ++index)
        UpdateButtonImage(index);
}

void CustomizeGamepad::Update()
{
    MenuState::Update();
}

CustomizeGamepad::~CustomizeGamepad()
{
}

bool CustomizeGamepad::IsValidButton(int button) const
{
    if (!CGameSettings::Singleton)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 53,
               "../../src/GameSettings.h");

    int id = CGameSettings::Singleton->GetBtnIDfromCurrentGamepad(button);
    return static_cast<unsigned int>(id) - 8U >= 2U;
}

void CustomizeGamepad::Save()
{
    if (!CGameSettings::Singleton)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 53,
               "../../src/GameSettings.h");

    CGameSettings *settings = CGameSettings::Singleton;
    settings->m_unk_52C = m_unk_F8[0];
    settings->m_unk_530 = m_unk_F8[1];
    settings->m_unk_534 = m_unk_F8[2];
    settings->m_unk_538 = m_unk_F8[3];
    settings->m_unk_53C = m_unk_F8[4];
    settings->m_unk_540 = m_unk_F8[5];
    settings->m_unk_544 = m_unk_F8[6];
    settings->m_unk_548 = m_unk_F8[7];
    settings->m_unk_54C = m_unk_F8[8];
    settings->m_unk_550 = m_unk_F8[9];
    settings->m_unk_554 = m_unk_F8[10];
    settings->m_unk_558 = m_unk_F8[11];
    settings->m_unk_55C = m_unk_F8[12];
    settings->m_unk_560 = m_unk_F8[13];
    settings->m_unk_564 = m_unk_F8[14];
}

void CustomizeGamepad::LostFocus()
{
    MenuState::LostFocus();
    FlashManager::GetInstance()->m_unk_284 = false;

    if (m_unk_F0 == 0x22)
        FlashManager::GetInstance()->SetVisible("widgetIGM", false, false);

    FlashManager::GetInstance()->SetVisible("txt_default", false, false);
    FlashManager::GetInstance()->SetVisible("btn_default", false, false);
    Save();
    fn_000a900b()->RemoveAllObjects();
    fn_000a900b()->SetHandler(0);
}

}

void Menus::CustomizeGamepad::UpdateButtonImage(int value)
{
    int number;
    int number2;
    if (value != -1) {
        m_unk_D8[value]->GetPosition(number, number2);
        if (m_unk_F8[value] != -1) {
            m_unk_E4[m_unk_F8[value]]->SetPosition(number, number2);
        }
    }
}
