#include "glitch/ps/PSConstants.h"
#include "game/FlashSwitchButtonCopSt.h"
#include "game/Application.h"
#include "game/CStrings.h"
#include "game/FlashManager.h"
#include "glitch/core/rect.h"

void GXCharToChar(char *, const char *, bool);

FlashSwitchButtonCopSt::~FlashSwitchButtonCopSt()
{
}

void FlashSwitchButtonCopSt::OnStateChange(FlashEventableObject::eState)
{
    switch (m_unk_4) {
    case E_STATE_1:
        FlashManager::GetInstance()->GotoFrame(m_unk_2C.c_str(), "disabled", true);
        break;
    case E_STATE_0:
        FlashManager::GetInstance()->GotoFrame(m_unk_2C.c_str(), "activated", true);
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

void FlashSwitchButtonCopSt::PrepSwitcher()
{
    if (m_unk_4 != E_STATE_4) {
        SetSwitcherText(m_unk_10 ^ 1);
        FlashManager::GetInstance()->SetVisible(m_unk_2C.c_str(), true, false);
        FlashManager::GetInstance()->SetVisible(m_unk_30.c_str(), true, true);
    }
}

void FlashSwitchButtonCopSt::SetSwitcherText(bool isOn)
{
    int labelId = isOn ? m_unk_34 : m_unk_38;
    m_unk_10 = !isOn;

    std::string text;
    char buf[1024];

    CStrings *s1 = Application::GetInstance()->m_unk_44;
    GXCharToChar(buf, s1->m_unk_0 + s1->m_unk_4[labelId], true);
    text = buf;

    if (m_unk_3C) {
        int stateId = isOn ? 0x271 : 0x272;
        CStrings *s2 = Application::GetInstance()->m_unk_44;
        GXCharToChar(buf, s2->m_unk_0 + s2->m_unk_4[stateId], true);
        const char *sep = (Application::GetInstance()->m_unk_88 == 1) ? " : " : ": ";
        text += sep;
        text += buf;
    }

    bool flag = (Application::GetInstance()->m_unk_88 == 9);
    FlashManager::GetInstance()->SetText(m_unk_30.c_str(), text.c_str(), false, flag);
}

void FlashSwitchButtonCopSt::Update()
{
    if (!m_unk_10)
    {
        switch (m_unk_4)
        {
        case E_STATE_1:
            FlashManager::GetInstance()->SetVisible(m_unk_14.c_str(), true, false);
            FlashManager::GetInstance()->SetVisible(m_unk_18.c_str(), false, false);
            break;
        case E_STATE_0:
            FlashManager::GetInstance()->SetVisible(m_unk_14.c_str(), true, false);
            FlashManager::GetInstance()->SetVisible(m_unk_18.c_str(), false, false);
            break;
        case E_STATE_2:
        case E_STATE_8:
            FlashManager::GetInstance()->SetVisible(m_unk_14.c_str(), true, false);
            FlashManager::GetInstance()->SetVisible(m_unk_18.c_str(), false, false);
            break;
        case E_STATE_3:
            FlashManager::GetInstance()->SetVisible(m_unk_14.c_str(), true, false);
            FlashManager::GetInstance()->SetVisible(m_unk_18.c_str(), false, false);
            m_unk_4 = E_STATE_0;
            break;
        case E_STATE_4:
            FlashManager::GetInstance()->SetVisible(m_unk_14.c_str(), false, false);
            FlashManager::GetInstance()->SetVisible(m_unk_18.c_str(), false, false);
            break;
        }
    }
    else
    {
        switch (m_unk_4)
        {
        case E_STATE_4:
            FlashManager::GetInstance()->SetVisible(m_unk_14.c_str(), false, false);
            FlashManager::GetInstance()->SetVisible(m_unk_18.c_str(), false, false);
            break;
        case E_STATE_1:
            FlashManager::GetInstance()->SetVisible(m_unk_18.c_str(), true, false);
            FlashManager::GetInstance()->SetVisible(m_unk_14.c_str(), false, false);
            break;
        case E_STATE_0:
            FlashManager::GetInstance()->SetVisible(m_unk_18.c_str(), true, false);
            FlashManager::GetInstance()->SetVisible(m_unk_14.c_str(), false, false);
            break;
        case E_STATE_2:
        case E_STATE_8:
            FlashManager::GetInstance()->SetVisible(m_unk_18.c_str(), true, false);
            FlashManager::GetInstance()->SetVisible(m_unk_14.c_str(), false, false);
            break;
        case E_STATE_3:
            FlashManager::GetInstance()->SetVisible(m_unk_18.c_str(), true, false);
            FlashManager::GetInstance()->SetVisible(m_unk_14.c_str(), false, false);
            m_unk_4 = E_STATE_0;
            break;
        }
    }
}

void FlashSwitchButtonCopSt::SetVisible(bool visible, bool setState)
{
    FlashManager::GetInstance()->SetVisible(m_unk_2C.c_str(), visible, false);
    FlashManager::GetInstance()->SetVisible(m_unk_30.c_str(), visible, false);

    if (setState) {
        if (visible)
            SetState(E_STATE_0);
        else
            SetState(E_STATE_4);
    }
}

// place unknown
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
    m_unk_2C.assign(firstString);
    m_unk_30.assign(secondString);

    glitch::core::recti bounds;
    bounds.UpperLeftCorner.X = 0;
    bounds.UpperLeftCorner.Y = 0;
    bounds.LowerRightCorner.X = 0;
    bounds.LowerRightCorner.Y = 0;
    FlashManager::GetInstance()->GetBounds(bounds, m_unk_2C.c_str());
    FlashSwitchButton::SetBounds((bounds.UpperLeftCorner.X + bounds.LowerRightCorner.X) / 2,
                                 (bounds.UpperLeftCorner.Y + bounds.LowerRightCorner.Y) / 2,
                                 bounds.LowerRightCorner.X - bounds.UpperLeftCorner.X,
                                 bounds.LowerRightCorner.Y - bounds.UpperLeftCorner.Y,
                                 false);

    m_unk_34 = firstValue;
    m_unk_38 = secondValue;
    m_unk_3C = flag;
    m_unk_C = 0xb;
}
