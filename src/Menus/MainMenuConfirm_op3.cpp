#include "Menus/MainMenuConfirm.h"
#include "game/FlashButton.h"

namespace Menus {

enum ConfirmTextId { TEXT_CONFIRM = 0x88, TEXT_CANCEL = 0x89, TEXT_TYPE_30_CONFIRM = 0x31c, TEXT_TYPE_30_CANCEL = 0x54 };

// The screen has a pair of buttons (confirm D0, cancel D4) and a single one (DC): the type decides which are shown.
void MainMenuConfirm::SetConfirmActionType(int type)
{
    m_unk_CC = type;

    int confirmText = TEXT_CONFIRM;
    int cancelText = TEXT_CANCEL;
    if (type == 30) {
        confirmText = TEXT_TYPE_30_CONFIRM;
        cancelText = TEXT_TYPE_30_CANCEL;
    }
    m_unk_D0->SetText(confirmText);
    m_unk_D4->SetText(cancelText);

    FocusButton(0);
    m_unk_D0->SetVisible(false);
    m_unk_D4->SetVisible(false);
    m_unk_DC->SetVisible(false);
    m_unk_D8->SetVisible(false);

    switch (m_unk_CC) {
    case 8: case 9: case 10: case 11: case 12: case 13:
    case 15: case 16: case 17: case 18: case 19: case 20:
    case 21: case 22: case 23: case 24: case 25: case 29:
        m_unk_DC->SetVisible(true);
        FocusButton(3);
        break;

    case 14:
        m_unk_D0->SetVisible(true);
        m_unk_D4->SetVisible(true);
        m_unk_DC->SetVisible(false);
        break;

    case 5:
    case 6:
    case 26:
        m_unk_D0->SetVisible(false);
        m_unk_D4->SetVisible(false);
        break;

    case 27:
    case 28:
    case 30:
    case 31:
    case 32:
        m_unk_D0->SetVisible(true);
        m_unk_D4->SetVisible(true);
        break;
    }
}

}
