#include "game/FlashSwitchButton.h"
#include "game/FlashManager.h"

void FlashSwitchButton::Update()
{
    if (!m_unk_10) {
        switch (m_unk_4) {
        case E_STATE_1:
            FlashManager::GetInstance()->SetVisible(m_unk_14.c_str(), true, false);
            FlashManager::GetInstance()->GotoFrame(m_unk_14.c_str(), "disabled", true);
            FlashManager::GetInstance()->SetVisible(m_unk_18.c_str(), false, false);
            return;
        case E_STATE_0:
            FlashManager::GetInstance()->SetVisible(m_unk_14.c_str(), true, false);
            FlashManager::GetInstance()->GotoFrame(m_unk_14.c_str(), "activated", true);
            FlashManager::GetInstance()->SetVisible(m_unk_18.c_str(), false, false);
            return;
        case E_STATE_2:
            FlashManager::GetInstance()->SetVisible(m_unk_14.c_str(), true, false);
            FlashManager::GetInstance()->GotoFrame(m_unk_14.c_str(), "pressed", true);
            FlashManager::GetInstance()->SetVisible(m_unk_18.c_str(), false, false);
            return;
        case E_STATE_3:
            FlashManager::GetInstance()->SetVisible(m_unk_14.c_str(), true, false);
            FlashManager::GetInstance()->GotoFrame(m_unk_14.c_str(), "released", true);
            FlashManager::GetInstance()->SetVisible(m_unk_18.c_str(), false, false);
            m_unk_4 = E_STATE_0;
            m_unk_10 = !m_unk_10;
            return;
        case E_STATE_4:
            FlashManager::GetInstance()->SetVisible(m_unk_14.c_str(), false, false);
            FlashManager::GetInstance()->SetVisible(m_unk_18.c_str(), false, false);
            return;
        default:
            return;
        }
    }

    switch (m_unk_4) {
    case E_STATE_4:
        FlashManager::GetInstance()->SetVisible(m_unk_14.c_str(), false, false);
        FlashManager::GetInstance()->SetVisible(m_unk_18.c_str(), false, false);
        return;
    case E_STATE_1:
        FlashManager::GetInstance()->SetVisible(m_unk_18.c_str(), true, false);
        FlashManager::GetInstance()->GotoFrame(m_unk_18.c_str(), "disabled", true);
        FlashManager::GetInstance()->SetVisible(m_unk_14.c_str(), false, false);
        return;
    case E_STATE_0:
        FlashManager::GetInstance()->SetVisible(m_unk_18.c_str(), true, false);
        FlashManager::GetInstance()->GotoFrame(m_unk_18.c_str(), "activated", true);
        FlashManager::GetInstance()->SetVisible(m_unk_14.c_str(), false, false);
        return;
    case E_STATE_2:
        FlashManager::GetInstance()->SetVisible(m_unk_18.c_str(), true, false);
        FlashManager::GetInstance()->GotoFrame(m_unk_18.c_str(), "pressed", true);
        FlashManager::GetInstance()->SetVisible(m_unk_14.c_str(), false, false);
        return;
    case E_STATE_3:
        FlashManager::GetInstance()->SetVisible(m_unk_18.c_str(), true, false);
        FlashManager::GetInstance()->GotoFrame(m_unk_18.c_str(), "released", true);
        FlashManager::GetInstance()->SetVisible(m_unk_14.c_str(), false, false);
        m_unk_4 = E_STATE_0;
        m_unk_10 = !m_unk_10;
        return;
    default:
        return;
    }
}
