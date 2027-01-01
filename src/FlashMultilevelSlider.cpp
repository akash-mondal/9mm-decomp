#include "glitch/ps/PSConstants.h"
#include "game/FlashMultilevelSlider.h"
#include "game/Application.h"
#include "game/CStrings.h"
#include "glitch/core/rect.h"
#include <cmath>

void GXCharToChar(char *, const char *, bool);

FlashMultilevelSlider::~FlashMultilevelSlider()
{
}

void FlashMultilevelSlider::Update()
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

void FlashMultilevelSlider::UpdateSliderText()
{
    char text[1024];
    int textId = m_unk_9C;
    CStrings *strings = Application::GetInstance()->m_unk_44;
    const char *source = strings->m_unk_0 + strings->m_unk_4[textId];

    GXCharToChar(text, source, true);
    m_unk_74.SetText(text, false);
    m_unk_74.SetVisible(true);
}

void FlashMultilevelSlider::SetPos(int x, int y)
{
    if (m_unk_A0 > 0)
        SetCurrentLevel(GetNearestLevel(x));
}

void FlashMultilevelSlider::SetLevelCount(int count)
{
    if (count < 1)
        count = 1;

    m_unk_A0 = count;
    UpdateLevels();
    SetCurrentLevel(0);
}

void FlashMultilevelSlider::SetCurrentLevel(int level)
{
    if (level < 0)
        m_currentLevel = 0;
    else if (level >= m_unk_A0)
        m_currentLevel = m_unk_A0 - 1;
    else
        m_currentLevel = level;

    m_unk_70 = (int)((m_unk_A8[m_currentLevel] - m_bounds.UpperLeftCorner.X) / (m_bounds.LowerRightCorner.X - m_bounds.UpperLeftCorner.X) * 100.0f);
    UpdateSliderPosition();
}

void FlashMultilevelSlider::UpdateSliderPosition()
{
    if (m_bounds.UpperLeftCorner.X != m_bounds.LowerRightCorner.X)
        m_unk_20.SetPosition((int)(m_bounds.UpperLeftCorner.X + FloatValue() * (m_bounds.LowerRightCorner.X - m_bounds.UpperLeftCorner.X)), (m_bounds.UpperLeftCorner.Y + m_bounds.LowerRightCorner.Y) / 2);
}

void FlashMultilevelSlider::UpdateLevels()
{
    m_unk_A8.clear();
    m_unk_A8.resize(m_unk_A0, 0.0f);

    int step = (m_bounds.LowerRightCorner.X - m_bounds.UpperLeftCorner.X) / (m_unk_A0 - 1 < 1 ? 1 : m_unk_A0 - 1);
    int left = m_bounds.UpperLeftCorner.X;
    for (int i = 0; i < m_unk_A0; ++i)
        m_unk_A8[i] = left + i * step;
}

int FlashMultilevelSlider::GetNearestLevel(int position) const
{
    const float &halfStep = (m_bounds.LowerRightCorner.X - m_bounds.UpperLeftCorner.X) / (m_unk_A0 - 1 < 1 ? 1 : m_unk_A0 - 1) * 0.5f;
    int nearest = 0;
    int bestDistance = 9999;
    for (int i = 0; i < m_unk_A0; ++i)
    {
        int distance = (int)std::fabs(m_unk_A8[i] - position);
        if (distance < bestDistance)
        {
            nearest = i;
            bestDistance = distance;
        }
        if (halfStep >= bestDistance) {
            break;
        }
    }
    return nearest;
}


int FlashMultilevelSlider::GetCurrentLevel() const
{
    return m_currentLevel;
}

// place unknown
FlashMultilevelSlider::FlashMultilevelSlider(const char *characterName,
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
    bounds.UpperLeftCorner.X = 0;
    bounds.UpperLeftCorner.Y = 0;
    bounds.LowerRightCorner.X = 0;
    bounds.LowerRightCorner.Y = 0;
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
