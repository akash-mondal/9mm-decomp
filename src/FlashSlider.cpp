#include "glitch/ps/PSConstants.h"
#include "game/FlashSlider.h"
#include "glitch/core/position2d.h"
#include "glitch/core/rect.h"



void FlashSlider::Move(int, int)
{
}

void FlashSlider::SetBounds(const glitch::core::recti &bounds)
{
    m_bounds.UpperLeftCorner.X = bounds.UpperLeftCorner.X;
    m_bounds.UpperLeftCorner.Y = bounds.UpperLeftCorner.Y;
    m_bounds.LowerRightCorner.X = bounds.LowerRightCorner.X;
    m_bounds.LowerRightCorner.Y = bounds.LowerRightCorner.Y;

    if (static_cast<unsigned int>(m_unk_70) <= 100u) {
        int x = static_cast<int>(static_cast<float>(m_bounds.UpperLeftCorner.X) +
                                 static_cast<float>(m_unk_70) * 0.01f *
                                     static_cast<float>(m_bounds.LowerRightCorner.X - m_bounds.UpperLeftCorner.X));
        int y = (m_bounds.UpperLeftCorner.Y + m_bounds.LowerRightCorner.Y) / 2;
        SetPos(x, y);
    }
}

void FlashSlider::SetPos(int x, int y)
{
    if (m_bounds.UpperLeftCorner.X < x && x < m_bounds.LowerRightCorner.X) {
        m_unk_20.SetPosition(x, (m_bounds.UpperLeftCorner.Y + m_bounds.LowerRightCorner.Y) / 2);
        m_unk_70 = static_cast<int>(static_cast<float>(x - m_bounds.UpperLeftCorner.X) /
                                    static_cast<float>(m_bounds.LowerRightCorner.X - m_bounds.UpperLeftCorner.X) * 100.0f);
    }
}

glitch::core::position2d<int> FlashSlider::GetPos() const
{
    return glitch::core::position2d<int>((m_bounds.UpperLeftCorner.X + m_bounds.LowerRightCorner.X) / 2,
                                          (m_bounds.UpperLeftCorner.Y + m_bounds.LowerRightCorner.Y) / 2);
}

void FlashSlider::SetValue(int value)
{
    m_unk_70 = glitch::core::clamp(value, 0, 100);
    m_unk_48.SetVisible(true);
    if (m_bounds.UpperLeftCorner.X != m_bounds.LowerRightCorner.X)
        SetPos((int)(m_bounds.UpperLeftCorner.X + m_unk_70 * 0.01f * (m_bounds.LowerRightCorner.X - m_bounds.UpperLeftCorner.X)), (m_bounds.UpperLeftCorner.Y + m_bounds.LowerRightCorner.Y) / 2);
}

void FlashSlider::Update()
{
    m_unk_20.SetVisible(IsValueValid());
}

glitch::core::recti FlashSlider::GetBounds() const
{
    return m_bounds;
}

bool FlashSlider::IsPointIn(int x, int y) const
{
    glitch::core::recti bounds = GetBounds();
    glitch::core::recti handle;
    m_unk_20.GetBounds(handle);
    int halfWidth = (handle.LowerRightCorner.X - handle.UpperLeftCorner.X) / 2;
    bounds.UpperLeftCorner.X -= halfWidth;
    bounds.LowerRightCorner.X += halfWidth;
    return bounds.isPointInside(glitch::core::position2d<int>(x, y));
}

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

FlashCharacter &FlashSlider::GetCharacter()
{
    return m_unk_20;
}

FlashCharacter &FlashSlider::GetCharacterBG()
{
    return m_unk_48;
}

bool FlashSlider::IsValueValid() const
{
    return static_cast<unsigned int>(m_unk_70) <= 100u;
}

float FlashSlider::FloatValue() const
{
    return static_cast<float>(m_unk_70) * 0.01f;
}
