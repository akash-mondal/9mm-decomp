#include "game/FlashSlider.h"

#include "glitch/core/position2d.h"
#include "glitch/core/rect.h"

FlashSlider::FlashSlider(const char *character, const char *background, int shape, int value)
    : FlashEventableObject(), m_unk_10(0), m_unk_14(0), m_unk_18(0), m_unk_1C(0)
{
    m_unk_8 = shape;
    m_unk_20 = character;
    m_unk_48 = background;
    m_unk_70 = value;
    m_unk_C = 6;
    if (static_cast<unsigned int>(value) > 100u)
        m_unk_48.SetVisible(false);
}

FlashSlider::~FlashSlider()
{
}

float FlashSlider::FloatValue() const
{
    return static_cast<float>(m_unk_70) * 0.01f;
}

bool FlashSlider::IsValueValid() const
{
    return static_cast<unsigned int>(m_unk_70) <= 100u;
}

FlashCharacter &FlashSlider::GetCharacterBG()
{
    return m_unk_48;
}

FlashCharacter &FlashSlider::GetCharacter()
{
    return m_unk_20;
}

bool FlashSlider::IsPointIn(int x, int y) const
{
    glitch::core::recti characterBounds(0, 0, 0, 0);
    m_unk_20.GetBounds(characterBounds);

    int halfWidth = (characterBounds.m_unk_8 - characterBounds.m_unk_0) / 2;
    return m_unk_10 - halfWidth <= x &&
           m_unk_14 <= y &&
           x <= halfWidth + m_unk_18 &&
           y <= m_unk_1C;
}

glitch::core::recti FlashSlider::GetBounds() const
{
    return glitch::core::recti(m_unk_10, m_unk_14, m_unk_18, m_unk_1C);
}

void FlashSlider::Update()
{
    m_unk_20.SetVisible(IsValueValid());
}

void FlashSlider::SetValue(int value)
{
    if (value < 0)
        value = 0;
    if (value > 100)
        value = 100;

    m_unk_70 = value;
    m_unk_48.SetVisible(true);

    int left = m_unk_10;
    if (left != m_unk_18) {
        int x = static_cast<int>(static_cast<float>(left) +
                                 static_cast<float>(value) * 0.01f *
                                     static_cast<float>(m_unk_18 - left));
        int y = (m_unk_14 + m_unk_1C) / 2;
        SetPos(x, y);
    }
}

glitch::core::position2d<int> FlashSlider::GetPos() const
{
    return glitch::core::position2d<int>((m_unk_10 + m_unk_18) / 2,
                                          (m_unk_14 + m_unk_1C) / 2);
}

void FlashSlider::SetPos(int x, int y)
{
    if (m_unk_10 < x && x < m_unk_18) {
        m_unk_20.SetPosition(x, (m_unk_14 + m_unk_1C) / 2);
        m_unk_70 = static_cast<int>(static_cast<float>(x - m_unk_10) /
                                    static_cast<float>(m_unk_18 - m_unk_10) * 100.0f);
    }
}

void FlashSlider::SetBounds(const glitch::core::recti &bounds)
{
    m_unk_10 = bounds.m_unk_0;
    m_unk_14 = bounds.m_unk_4;
    m_unk_18 = bounds.m_unk_8;
    m_unk_1C = bounds.m_unk_C;

    if (static_cast<unsigned int>(m_unk_70) <= 100u) {
        int x = static_cast<int>(static_cast<float>(m_unk_10) +
                                 static_cast<float>(m_unk_70) * 0.01f *
                                     static_cast<float>(m_unk_18 - m_unk_10));
        int y = (m_unk_14 + m_unk_1C) / 2;
        SetPos(x, y);
    }
}
