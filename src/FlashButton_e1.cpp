#include "game/FlashButton.h"
#include "game/Application.h"
#include "game/CStrings.h"
#include "game/FlashManager.h"
#include "game/SEventInfo.h"

extern void GXCharToChar(char *, const char *, bool);

typedef void (FlashCharacter::*RawSetText)(const char *, bool, unsigned char);

void FlashButton::SetBounds(const glitch::core::recti &bounds)
{
    m_bounds = bounds;
}

void FlashButton::FillCache()
{
}

void FlashButton::SetVisible(bool visible)
{
    if (visible)
        SetState(E_STATE_0);
    else
        SetState(E_STATE_4);
}

void FlashButton::Move(int, int)
{
}

bool FlashButton::IsButtonPressed(void *eventInfo)
{
    if (eventInfo == 0)
        return false;
    return reinterpret_cast<SEventInfo *>(eventInfo)->m_unk_4 == 2;
}

glitch::core::recti &FlashButton::GetBounds()
{
    return m_bounds;
}

bool FlashButton::IsPointIn(int x, int y) const
{
    return m_bounds.m_unk_0 <= x && m_bounds.m_unk_4 <= y &&
           x <= m_bounds.m_unk_8 && y <= m_bounds.m_unk_C;
}

bool FlashButton::AnimationPlaying()
{
    return m_unk_14.IsPlaying();
}

void FlashButton::LocalizeButton()
{
    if (m_unk_74 != -1 && m_unk_3C.initialized()) {
        Application *app = Application::GetInstance();
        CStrings *strings = app->m_unk_44;
        char text[512];

        GXCharToChar(text, strings->m_unk_0 + strings->m_unk_4[m_unk_74], false);
        m_unk_3C.invalidate();

        int appState = app->m_unk_88;
        unsigned char play = 1;
        if (appState != 5)
            play = appState == 6 ? m_unk_78 : appState == 9;
        (m_unk_3C.*reinterpret_cast<RawSetText>(
            static_cast<void (FlashCharacter::*)(const char *, bool, bool)>(&FlashCharacter::SetText)))(
            text, false, play);
    }
}

void FlashButton::HandleStateChange(FlashEventableObject::eState state)
{
    switch (m_unk_4) {
    case E_STATE_4:
        m_unk_14.SetVisible(false);
        return;
    case E_STATE_0:
        m_unk_14.SetVisible(true);
        m_unk_14.GotoFrame("activated", true);
        break;
    case E_STATE_1:
        m_unk_14.SetVisible(true);
        m_unk_14.GotoFrame("disabled", true);
        break;
    case E_STATE_2:
        m_unk_14.SetVisible(true);
        m_unk_14.GotoFrame("pressed", true);
        break;
    case E_STATE_3:
        m_unk_14.SetVisible(true);
        m_unk_14.GotoFrame("released", true);
        SetState(E_STATE_5);
        return;
    case E_STATE_8:
        m_unk_14.GotoFrame("pressed", true);
        break;
    default:
        return;
    }
}

void FlashButton::OnStateChange(FlashEventableObject::eState state)
{
    HandleStateChange(state);
    LocalizeButton();
}

void FlashButton::SetEnable(bool enabled)
{
    if (enabled)
        SetState(E_STATE_0);
    else
        SetState(E_STATE_1);
    m_unk_14.SetEnabled(enabled);
}

void FlashButton::GetPos(int &x, int &y) const
{
    m_unk_14.GetPosition(x, y);
}

void FlashButton::SetPos(int x, int y)
{
    int oldX = m_bounds.m_unk_0;
    int oldY = m_bounds.m_unk_4;

    m_bounds.m_unk_0 = x;
    m_bounds.m_unk_4 = y;
    m_bounds.m_unk_8 = m_bounds.m_unk_8 - oldX + x;
    m_bounds.m_unk_C = m_bounds.m_unk_C - oldY + y;
    m_unk_14.SetPosition(x, y);

    if (m_unk_8 == 0xf)
        FlashManager::GetInstance()->SetPosition("hint_sprint", x, y);
}
