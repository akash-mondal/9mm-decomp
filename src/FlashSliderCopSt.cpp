#include "game/FlashSliderCopSt.h"
#include "game/Application.h"
#include "game/CStrings.h"
#include "glitch/core/rect.h"

void GXCharToChar(char *, const char *, bool);

void FlashSliderCopSt::UpdateSliderPosition()
{
    int left = m_unk_10;
    if (m_unk_18 == left)
        return;

    int y = (m_unk_14 + m_unk_1C) / 2;
    float value = FloatValue();
    int x = static_cast<int>(static_cast<float>(left) +
                             static_cast<float>(m_unk_18 - m_unk_10) * value);
    m_unk_20.SetPosition(x, y);
}

void FlashSliderCopSt::SetPos(int x, int y)
{
    if (x < m_unk_10)
        x = m_unk_10;
    if (x > m_unk_18)
        x = m_unk_18;

    m_unk_20.SetPosition(x, (m_unk_14 + m_unk_1C) / 2);

    float value = static_cast<float>(x - m_unk_10) /
                  static_cast<float>(m_unk_18 - m_unk_10) * 100.0f;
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
