#include "game/FlashMultilevelSlider.h"
#include "game/Application.h"
#include "game/CStrings.h"
#include "glitch/core/rect.h"
#include <cmath>

void GXCharToChar(char *, const char *, bool);

int FlashMultilevelSlider::GetCurrentLevel() const
{
    return m_currentLevel;
}

int FlashMultilevelSlider::GetNearestLevel(int position) const
{
    int count = m_unk_A0;
    int divisor = count > 1 ? count - 1 : 1;
    float halfStep = (float)((m_unk_18 - m_unk_10) / divisor) * 0.5f;
    int nearest = 0;
    int bestDistance = 9999;

    for (int i = 0; i < count; ++i)
    {
        int distance = (int)std::fabs(m_unk_A8[i] - (float)position);
        if (distance < bestDistance)
        {
            bestDistance = distance;
            nearest = i;
        }

        if ((float)bestDistance <= halfStep)
            break;
    }

    return nearest;
}

__attribute__((optnone)) void FlashMultilevelSlider::UpdateLevels()
{
    m_unk_A8.clear();
    m_unk_A8.resize(m_unk_A0, 0.0f);

    int divisor = m_unk_A0 > 1 ? m_unk_A0 - 1 : 1;
    int step = (m_unk_18 - m_unk_10) / divisor;
    int position = m_unk_10;

    for (int i = 0; i < m_unk_A0; ++i, position += step)
        m_unk_A8[i] = (float)position;
}

__attribute__((noinline)) void FlashMultilevelSlider::UpdateSliderPosition()
{
    if (m_unk_10 == m_unk_18)
        return;

    int y = (m_unk_14 + m_unk_1C) / 2;
    float value = FloatValue();
    int x = (int)((float)m_unk_10 + (float)(m_unk_18 - m_unk_10) * value);
    m_unk_20.SetPosition(x, y);
}

void FlashMultilevelSlider::SetCurrentLevel(int level)
{
    if (level < 0)
        m_currentLevel = 0;
    else if (level < m_unk_A0)
        m_currentLevel = level;
    else
        m_currentLevel = m_unk_A0 - 1;

    m_unk_70 = (int)((m_unk_A8[m_currentLevel] - (float)m_unk_10) /
                     (float)(m_unk_18 - m_unk_10) * 100.0f);
    UpdateSliderPosition();
}

void FlashMultilevelSlider::SetLevelCount(int count)
{
    if (count < 1)
        count = 1;

    m_unk_A0 = count;
    UpdateLevels();
    SetCurrentLevel(0);
}

void FlashMultilevelSlider::SetPos(int x, int y)
{
    if (m_unk_A0 > 0)
        SetCurrentLevel(GetNearestLevel(x));
}

__attribute__((noinline)) void FlashMultilevelSlider::UpdateSliderText()
{
    char text[1024];
    CStrings *strings = Application::GetInstance()->m_unk_44;
    const char *source = strings->m_unk_0 + strings->m_unk_4[m_unk_9C];

    GXCharToChar(text, source, true);
    m_unk_74.SetText(text, false);
    m_unk_74.SetVisible(true);
}

void FlashMultilevelSlider::Update()
{
    if (!IsValueValid())
    {
        m_unk_20.SetVisible(false);
        m_unk_48.SetVisible(true);
    }
    else
    {
        switch (m_unk_4)
        {
        case FlashEventableObject::E_STATE_0:
            m_unk_20.SetVisible(true);
            m_unk_20.GotoFrame("activated", false);
            break;
        case FlashEventableObject::E_STATE_1:
            m_unk_20.SetVisible(true);
            m_unk_20.GotoFrame("disabled", false);
            break;
        case FlashEventableObject::E_STATE_2:
        case FlashEventableObject::E_STATE_8:
            m_unk_20.GotoFrame("pressed", false);
            break;
        case FlashEventableObject::E_STATE_3:
            m_unk_20.GotoFrame("activated", false);
            break;
        case FlashEventableObject::E_STATE_4:
            m_unk_20.SetVisible(false);
            break;
        default:
            break;
        }
    }

}

FlashMultilevelSlider::~FlashMultilevelSlider()
{
}

__attribute__((optnone)) FlashMultilevelSlider::FlashMultilevelSlider(const char *characterName,
                                             const char *backgroundName,
                                             const char *valueName,
                                             int minValue,
                                             int maxValue,
                                             int textId,
                                             int levelCount)
    : FlashSlider(characterName, backgroundName, minValue, maxValue)
{
    m_unk_74 = valueName;
    m_unk_9C = textId;
    m_unk_70 = 1;
    if (1 <= maxValue)
        m_unk_70 = maxValue;
    UpdateSliderPosition();

    glitch::core::recti bounds;
    bounds.m_unk_0 = 0;
    bounds.m_unk_4 = 0;
    bounds.m_unk_8 = 0;
    bounds.m_unk_C = 0;
    m_unk_48.GetBounds(bounds);
    SetBounds(bounds);
    UpdateSliderText();

    if (IsValueValid())
    {
        m_unk_20.SetVisible(true);
        m_unk_48.SetVisible(true);
    }

    SetLevelCount(levelCount);
    m_unk_C = 0x11;
}
