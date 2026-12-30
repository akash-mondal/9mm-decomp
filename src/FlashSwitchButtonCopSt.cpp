#include "game/FlashSwitchButtonCopSt.h"
#include "game/FlashManager.h"
#include "glitch/core/rect.h"

extern char g_00528dc8[];

void FlashSwitchButtonCopSt::SetVisible(bool visible, bool setState)
{
    FlashManager::GetInstance()->SetVisible(m_unk_2C.c_str(), visible, false);
    FlashManager::GetInstance()->SetVisible(m_unk_30.c_str(), visible, false);

    if (setState)
        SetState(visible ? E_STATE_0 : E_STATE_4);
}

void FlashSwitchButtonCopSt::Update()
{
    if (!m_unk_10) {
        switch (m_unk_4) {
        case E_STATE_0:
        case E_STATE_1:
        case E_STATE_2:
        case E_STATE_8:
            FlashManager::GetInstance()->SetVisible(m_unk_14.c_str(), true, false);
            FlashManager::GetInstance()->SetVisible(m_unk_18.c_str(), false, false);
            return;
        case E_STATE_3:
            FlashManager::GetInstance()->SetVisible(m_unk_14.c_str(), true, false);
            FlashManager::GetInstance()->SetVisible(m_unk_18.c_str(), false, false);
            m_unk_4 = E_STATE_0;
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
    case E_STATE_0:
    case E_STATE_1:
    case E_STATE_2:
    case E_STATE_8:
        FlashManager::GetInstance()->SetVisible(m_unk_18.c_str(), true, false);
        FlashManager::GetInstance()->SetVisible(m_unk_14.c_str(), false, false);
        return;
    case E_STATE_3:
        FlashManager::GetInstance()->SetVisible(m_unk_18.c_str(), true, false);
        FlashManager::GetInstance()->SetVisible(m_unk_14.c_str(), false, false);
        m_unk_4 = E_STATE_0;
        return;
    case E_STATE_4:
        FlashManager::GetInstance()->SetVisible(m_unk_14.c_str(), false, false);
        FlashManager::GetInstance()->SetVisible(m_unk_18.c_str(), false, false);
        return;
    default:
        return;
    }
}

void FlashSwitchButtonCopSt::PrepSwitcher()
{
    if (m_unk_4 != E_STATE_4) {
        unsigned char value = *reinterpret_cast<const unsigned char *>(&m_unk_10);
        volatile bool switched;
        *reinterpret_cast<volatile unsigned char *>(&switched) = value ^ 1;
        SetSwitcherText(switched);
        FlashManager::GetInstance()->SetVisible(m_unk_2C.c_str(), true, false);
        FlashManager::GetInstance()->SetVisible(m_unk_30.c_str(), true, true);
    }
}

void FlashSwitchButtonCopSt::OnStateChange(FlashEventableObject::eState)
{
    switch (m_unk_4) {
    case E_STATE_0:
        FlashManager::GetInstance()->GotoFrame(m_unk_2C.c_str(), "activated", true);
        break;
    case E_STATE_1:
        FlashManager::GetInstance()->GotoFrame(m_unk_2C.c_str(), "disabled", true);
        break;
    case E_STATE_2:
    case E_STATE_8:
        FlashManager::GetInstance()->GotoFrame(m_unk_2C.c_str(), "pressed", true);
        break;
    case E_STATE_3:
        FlashManager::GetInstance()->GotoFrame(m_unk_2C.c_str(), "released", true);
        break;
    default:
        break;
    }

    PrepSwitcher();
}

FlashSwitchButtonCopSt::~FlashSwitchButtonCopSt()
{
}

FlashSwitchButtonCopSt::FlashSwitchButtonCopSt(bool on,
                                               int state,
                                               const char *firstCharacter,
                                               const char *firstBackground,
                                               const char *firstString,
                                               const char *secondString,
                                               int firstValue,
                                               int secondValue,
                                               bool flag)
    : FlashSwitchButton(on, state, firstCharacter, firstBackground)
{
    *reinterpret_cast<void **>(this) = &g_00528dc8;
    m_unk_2C.assign(firstString);
    m_unk_30.assign(secondString);

    glitch::core::recti bounds;
    bounds.m_unk_0 = 0;
    bounds.m_unk_4 = 0;
    bounds.m_unk_8 = 0;
    bounds.m_unk_C = 0;
    FlashManager::GetInstance()->GetBounds(bounds, m_unk_2C.c_str());
    FlashSwitchButton::SetBounds((bounds.m_unk_0 + bounds.m_unk_8) / 2,
                                 (bounds.m_unk_4 + bounds.m_unk_C) / 2,
                                 bounds.m_unk_8 - bounds.m_unk_0,
                                 bounds.m_unk_C - bounds.m_unk_4,
                                 false);

    m_unk_34 = firstValue;
    m_unk_38 = secondValue;
    m_unk_3C = flag;
    m_unk_C = 0xb;
}
