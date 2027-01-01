#include "glitch/ps/PSConstants.h"
#include "game/FlashButton.h"
#include "game/Application.h"
#include "game/CStrings.h"
#include "game/FlashManager.h"
#include "game/SEventInfo.h"
#include "glitch/core/position2d.h"

void GXCharToChar(char *, const char *, bool);

bool FlashButton::IsFlashButtonInstance() const
{
    return true;
}

void FlashButton::SetText(int textId)
{
    char text[512];

    if (!m_unk_3C.initialized())
    {
        std::string name(m_unk_14.GetName());
        name.append(".txt");
        m_unk_3C = name.c_str();
    }

    m_unk_74 = textId;

    CStrings *strings = Application::GetInstance()->m_unk_44;
    GXCharToChar(text, strings->m_unk_0 + strings->m_unk_4[textId], false);
    m_unk_3C.SetText(text, true);
}

FlashButton::FlashButton(const char *name, int state, const char *textName,
                         int textId, bool textEnabled, bool enabled)
    : m_unk_14(name, false),
      m_unk_3C(textName, textEnabled),
      m_bounds(0, 0, 0, 0),
      m_unk_74(textId),
      m_unk_78(enabled),
      m_unk_79(false)
{
    m_unk_8 = state;
    m_unk_4 = E_STATE_1;

    switch (state)
    {
    case 1:
    case 2:
    case 11:
    case 13:
    case 15:
    case 16:
    case 17:
        m_unk_4 = E_STATE_4;
        break;

    default:
        m_unk_4 = E_STATE_0;
        static_cast<FlashEventableObject *>(this)->OnStateChange(E_STATE_1);
        break;
    }

    m_unk_C = 0;
    m_unk_14.GetBounds(m_bounds);
}

void FlashButton::Update()
{
    if (m_unk_4 == 5)
    {
        LocalizeButton();
        if (!m_unk_14.IsPlaying())
            SetState(E_STATE_0);
    }
}

glitch::core::position2d<int> FlashButton::GetPos() const
{
    glitch::core::position2d<int> pos;
    m_unk_14.GetPosition(pos.X, pos.Y);
    return pos;
}

void FlashButton::SetPos(int x, int y, bool updateBounds)
{
    SetPos(x, y);
    if (m_unk_8 == 0xf)
        FlashManager::GetInstance()->SetPosition("hint_sprint", x, y);

    if (updateBounds)
        m_unk_14.GetBounds(m_bounds);
}

void FlashButton::SetBounds(glitch::core::recti *bounds, int x, int y)
{
    const int height = bounds->LowerRightCorner.Y - bounds->UpperLeftCorner.Y;
    const int width = bounds->LowerRightCorner.X - bounds->UpperLeftCorner.X;
    const int halfWidth = width / 2;
    bounds->UpperLeftCorner.X = x - halfWidth;
    const int halfHeight = height / 2;
    bounds->UpperLeftCorner.Y = y - halfHeight;
    bounds->LowerRightCorner.X = x + halfWidth;
    bounds->LowerRightCorner.Y = y + halfHeight;
}

FlashButton::~FlashButton()
{
}

void FlashButton::SetBounds(const glitch::core::recti &bounds)
{
    m_bounds = bounds;
}

void FlashButton::SetPos(int x, int y)
{
    int width = m_bounds.LowerRightCorner.X - m_bounds.UpperLeftCorner.X;
    int height = m_bounds.LowerRightCorner.Y - m_bounds.UpperLeftCorner.Y;
    m_bounds.UpperLeftCorner.X = x;
    m_bounds.UpperLeftCorner.Y = y;
    m_bounds.LowerRightCorner.X = x + width;
    m_bounds.LowerRightCorner.Y = y + height;
    m_unk_14.SetPosition(x, y);

    if (m_unk_8 == 15)
        FlashManager::GetInstance()->SetPosition("hint_sprint", x, y);
}

void FlashButton::GetPos(int &x, int &y) const
{
    m_unk_14.GetPosition(x, y);
}

void FlashButton::SetEnable(bool enabled)
{
    if (enabled)
        SetState(E_STATE_0);
    else
        SetState(E_STATE_1);
    m_unk_14.SetEnabled(enabled);
}

void FlashButton::OnStateChange(FlashEventableObject::eState state)
{
    HandleStateChange(state);
    LocalizeButton();
}

void FlashButton::HandleStateChange(FlashEventableObject::eState state)
{
    switch (m_unk_4) {
    case E_STATE_4:
        m_unk_14.SetVisible(false);
        return;
    case E_STATE_1:
        m_unk_14.SetVisible(true);
        m_unk_14.GotoFrame("disabled", true);
        break;
    case E_STATE_0:
        m_unk_14.SetVisible(true);
        m_unk_14.GotoFrame("activated", true);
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

void FlashButton::LocalizeButton()
{
    if (m_unk_74 != -1 && m_unk_3C.initialized())
    {
        Application *application = Application::GetInstance();
        CStrings *strings = application->m_unk_44;
        char text[512];
        GXCharToChar(text, strings->m_unk_0 + strings->m_unk_4[m_unk_74], false);
        m_unk_3C.invalidate();

        int language = application->m_unk_88;
        bool scaled = true;
        if (language != 5)
            scaled = language == 6 ? m_unk_78 : language == 9;
        m_unk_3C.SetText(text, false, scaled);
    }
}

bool FlashButton::AnimationPlaying()
{
    return m_unk_14.IsPlaying();
}

bool FlashButton::IsPointIn(int x, int y) const
{
    return m_bounds.isPointInside(glitch::core::position2d<int>(x, y));
}

glitch::core::recti &FlashButton::GetBounds()
{
    return m_bounds;
}

bool FlashButton::IsButtonPressed(void *eventInfo)
{
    if (eventInfo == 0)
        return false;
    return reinterpret_cast<SEventInfo *>(eventInfo)->m_unk_4 == 2;
}

void FlashButton::Move(int, int)
{
}

void FlashButton::SetVisible(bool visible)
{
    if (visible)
        SetState(E_STATE_0);
    else
        SetState(E_STATE_4);
}

void FlashButton::FillCache()
{
}

void FlashButton::SetBounds(int x, int y, int width, int height, bool updateCharacter)
{
    const int halfWidth = width / 2;
    m_bounds.UpperLeftCorner.X = x - halfWidth;
    const int halfHeight = height / 2;
    m_bounds.UpperLeftCorner.Y = y - halfHeight;
    m_bounds.LowerRightCorner.X = x + halfWidth;
    m_bounds.LowerRightCorner.Y = y + halfHeight;

    if (updateCharacter)
        m_unk_14.SetPosition(x, y);
}
