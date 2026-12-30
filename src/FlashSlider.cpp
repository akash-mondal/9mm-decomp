#include "game/FlashSlider.h"

#include "glitch/core/position2d.h"
#include "glitch/core/rect.h"

FlashSlider::FlashSlider(const char *character, const char *background, int shape, int value)
    : m_bounds(0, 0, 0, 0)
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
    glitch::core::recti bounds = GetBounds();
    glitch::core::recti handle;
    m_unk_20.GetBounds(handle);
    int halfWidth = (handle.m_unk_8 - handle.m_unk_0) / 2;
    bounds.m_unk_0 -= halfWidth;
    bounds.m_unk_8 += halfWidth;
    return bounds.isPointInside(glitch::core::position2d<int>(x, y));
}

glitch::core::recti FlashSlider::GetBounds() const
{
    return m_bounds;
}

void FlashSlider::Update()
{
    m_unk_20.SetVisible(IsValueValid());
}

void FlashSlider::SetValue(int value)
{
    m_unk_70 = glitch::core::clamp(value, 0, 100);
    m_unk_48.SetVisible(true);
    if (m_bounds.m_unk_0 != m_bounds.m_unk_8)
        SetPos((int)(m_bounds.m_unk_0 + m_unk_70 * 0.01f * (m_bounds.m_unk_8 - m_bounds.m_unk_0)), (m_bounds.m_unk_4 + m_bounds.m_unk_C) / 2);
}

glitch::core::position2d<int> FlashSlider::GetPos() const
{
    return glitch::core::position2d<int>((m_bounds.m_unk_0 + m_bounds.m_unk_8) / 2,
                                          (m_bounds.m_unk_4 + m_bounds.m_unk_C) / 2);
}

void FlashSlider::SetPos(int x, int y)
{
    if (m_bounds.m_unk_0 < x && x < m_bounds.m_unk_8) {
        m_unk_20.SetPosition(x, (m_bounds.m_unk_4 + m_bounds.m_unk_C) / 2);
        m_unk_70 = static_cast<int>(static_cast<float>(x - m_bounds.m_unk_0) /
                                    static_cast<float>(m_bounds.m_unk_8 - m_bounds.m_unk_0) * 100.0f);
    }
}

void FlashSlider::SetBounds(const glitch::core::recti &bounds)
{
    m_bounds.m_unk_0 = bounds.m_unk_0;
    m_bounds.m_unk_4 = bounds.m_unk_4;
    m_bounds.m_unk_8 = bounds.m_unk_8;
    m_bounds.m_unk_C = bounds.m_unk_C;

    if (static_cast<unsigned int>(m_unk_70) <= 100u) {
        int x = static_cast<int>(static_cast<float>(m_bounds.m_unk_0) +
                                 static_cast<float>(m_unk_70) * 0.01f *
                                     static_cast<float>(m_bounds.m_unk_8 - m_bounds.m_unk_0));
        int y = (m_bounds.m_unk_4 + m_bounds.m_unk_C) / 2;
        SetPos(x, y);
    }
}

void FlashSlider::Move(int, int)
{
}
