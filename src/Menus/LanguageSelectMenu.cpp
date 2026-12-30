#include "Menus/LanguageSelectMenu.h"
#include "game/CGameSettings.h"
#include "game/FlashButton.h"
#include "game/FlashEventableObject.h"
#include "game/FlashEventManager.h"
#include "game/FlashManager.h"
#include "glitch/core/position2d.h"

extern FlashEventManager *fn_0017c56b();

namespace Menus {

bool LanguageSelectMenu::Notify(const MenuWidget *, int)
{
    return true;
}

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

void LanguageSelectMenu::FocusRightControl()
{
    int next;
    if (m_unk_A4 > 9) {
        next = m_unk_A8;
    } else {
        switch (m_unk_A4) {
        case -1:
            next = static_cast<unsigned char>(m_unk_C0) |
                   (static_cast<unsigned char>(m_unk_C1) << 8) |
                   (static_cast<unsigned char>(m_unk_C2) << 16) |
                   (static_cast<unsigned char>(m_unk_C3) << 24);
            break;
        case 0: next = m_unk_C8; break;
        case 1: next = m_unk_D0; break;
        case 2: next = m_unk_D8; break;
        case 3: next = m_unk_E0; break;
        case 4: next = m_unk_E8; break;
        case 5: next = m_unk_F0; break;
        case 6: next = m_unk_F8; break;
        case 7: next = m_unk_100; break;
        case 8: next = m_unk_108; break;
        case 9: next = m_unk_110; break;
        default: next = m_unk_A8; break;
        }
    }

    if (m_unk_C2 || next != 10)
        FocusButton(next);
}

void LanguageSelectMenu::FocusLeftControl()
{
    int next;
    if (m_unk_A4 > 9) {
        next = m_unk_A8;
    } else {
        switch (m_unk_A4) {
        case 0: next = m_unk_C4; break;
        case 1: next = m_unk_CC; break;
        case 2: next = m_unk_D4; break;
        case 3: next = m_unk_DC; break;
        case 4: next = m_unk_E4; break;
        case 5: next = m_unk_EC; break;
        case 6: next = m_unk_F4; break;
        case 7: next = m_unk_FC; break;
        case 8: next = m_unk_104; break;
        case 9: next = m_unk_10C; break;
        default: next = m_unk_A8; break;
        }
    }

    if (m_unk_C2 || next != 10)
        FocusButton(next);
}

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

void LanguageSelectMenu::ShowHighlight(int objectId)
{
    m_unk_C1 = true;

    FlashButton *button = static_cast<FlashButton *>(fn_0017c56b()->GetObject(0x124));
    FlashButton *object = static_cast<FlashButton *>(fn_0017c56b()->GetObject(objectId));
    button->SetPos(object->GetPos().X, object->GetPos().Y, true);
    button->SetVisible(true);
    FlashManager::GetInstance()->GotoFrame("language_highlight", "start", true);
}

LanguageSelectMenu::~LanguageSelectMenu()
{
}

LanguageSelectMenu::LanguageSelectMenu()
    : MenuState("LanguageSelectMenu")
{
}

void LanguageSelectMenu::LostFocus()
{
    MenuState::LostFocus();
    fn_0017c56b()->RemoveAllObjects();
    fn_0017c56b()->SetHandler(0);

    if (!CGameSettings::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 53,
               "../../src/GameSettings.h");
    }

    if (CGameSettings::Singleton->m_unk_8 == 0 && m_unk_C1)
        CGameSettings::Singleton->m_unk_8 = 2;
}

}
