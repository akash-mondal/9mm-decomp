#include "glitch/ps/PSConstants.h"
#include "game/FlashSliderCopSt.h"
#include "game/Application.h"
#include "game/CStrings.h"
#include "glitch/core/rect.h"

void GXCharToChar(char *, const char *, bool);

FlashSliderCopSt::FlashSliderCopSt(const char *handle, const char *background, const char *label, int id, int value, int labelId)
    : FlashSlider(handle, background, id, value)
{
    m_unk_74 = label;
    m_unk_9C = labelId;
    m_unk_70 = value < 1 ? 1 : value;
    UpdateSliderPosition();

    glitch::core::recti bounds;
    m_unk_48.GetBounds(bounds);
    SetBounds(bounds);
    UpdateSliderText();
    if (IsValueValid())
    {
        m_unk_20.SetVisible(true);
        m_unk_48.SetVisible(true);
    }
    m_unk_C = 10;
}

void FlashSliderCopSt::UpdateSliderPosition()
{
    if (m_bounds.UpperLeftCorner.X != m_bounds.LowerRightCorner.X)
        m_unk_20.SetPosition((int)(m_bounds.UpperLeftCorner.X + FloatValue() * (m_bounds.LowerRightCorner.X - m_bounds.UpperLeftCorner.X)), (m_bounds.UpperLeftCorner.Y + m_bounds.LowerRightCorner.Y) / 2);
}

void FlashSliderCopSt::SetPos(int x, int y)
{
    if (x < m_bounds.UpperLeftCorner.X)
        x = m_bounds.UpperLeftCorner.X;
    if (x > m_bounds.LowerRightCorner.X)
        x = m_bounds.LowerRightCorner.X;

    m_unk_20.SetPosition(x, (m_bounds.UpperLeftCorner.Y + m_bounds.LowerRightCorner.Y) / 2);

    float value = static_cast<float>(x - m_bounds.UpperLeftCorner.X) /
                  static_cast<float>(m_bounds.LowerRightCorner.X - m_bounds.UpperLeftCorner.X) * 100.0f;
    m_unk_70 = static_cast<int>(value);
    if (value <= 5.0f)
        m_unk_70 = 0;
    else if (value >= 95.0f)
        m_unk_70 = 100;
}

FlashSliderCopSt::~FlashSliderCopSt()
{
}

void FlashSliderCopSt::Update()
{
    if (IsValueValid())
    {
        switch (m_unk_4)
        {
        case FlashEventableObject::E_STATE_4:
            m_unk_20.SetVisible(false);
            break;
        case FlashEventableObject::E_STATE_1:
            m_unk_20.SetVisible(true);
            m_unk_20.GotoFrame("disabled", false);
            break;
        case FlashEventableObject::E_STATE_0:
            m_unk_20.SetVisible(true);
            m_unk_20.GotoFrame("activated", false);
            break;
        case FlashEventableObject::E_STATE_2:
        case FlashEventableObject::E_STATE_8:
            m_unk_20.GotoFrame("pressed", false);
            break;
        case FlashEventableObject::E_STATE_3:
            m_unk_20.GotoFrame("activated", false);
            break;
        default:
            break;
        }
    }
    else
    {
        m_unk_20.SetVisible(false);
        m_unk_48.SetVisible(true);
    }
}

void FlashSliderCopSt::UpdateSliderText()
{
    char text[1024];
    int textId = m_unk_9C;
    CStrings *strings = Application::GetInstance()->m_unk_44;
    const char *source = strings->m_unk_0 + strings->m_unk_4[textId];

    GXCharToChar(text, source, true);
    m_unk_74.SetText(text, false);
    m_unk_74.SetVisible(true);
}
