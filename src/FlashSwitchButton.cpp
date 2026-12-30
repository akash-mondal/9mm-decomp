#include "game/FlashSwitchButton.h"
#include "functions.h"
#include "globals.h"
#include "game/FlashManager.h"
#include "glitch/core/position2d.h"

void FlashSwitchButton::Move(int value, int value2)
{
}

void FlashSwitchButton::On(bool enabled)
{
    m_unk_10 = !enabled;
}

bool FlashSwitchButton::IsOn() const
{
    return static_cast<bool>(m_unk_10 ^ 1);
}

FlashSwitchButton::~FlashSwitchButton()
{
}

void FlashSwitchButton::SetBounds(int value, int value2, int value3, int value4, bool enabled)
{
    m_bounds.m_unk_0 = value - value3 / 2;
    m_bounds.m_unk_4 = value2 - value4 / 2;
    m_bounds.m_unk_8 = value3 / 2 + value;
    m_bounds.m_unk_C = value4 / 2 + value2;
    if (enabled) {
        char *text = const_cast<char *>(m_unk_14.c_str());
        FlashManager::GetInstance()->SetPosition(text, value, value2);
        char *text2 = const_cast<char *>(m_unk_18.c_str());
        FlashManager::GetInstance()->SetPosition(text2, value, value2);
    }
}

void FlashSwitchButton::SetPos(int value, int value2)
{
    char *text = const_cast<char *>(m_unk_14.c_str());
    FlashManager::GetInstance()->SetPosition(text, value, value2);
    text = const_cast<char *>(m_unk_18.c_str());
    FlashManager::GetInstance()->SetPosition(text, value, value2);
    SetBounds(value, value2, m_bounds.m_unk_8 - m_bounds.m_unk_0, m_bounds.m_unk_C - m_bounds.m_unk_4, 0);
}

glitch::core::position2d<int> FlashSwitchButton::GetPos() const
{
    glitch::core::position2d<int> result;
    result.X = 0;
    result.Y = 0;
    int number = m_bounds.m_unk_0;
    result.X = (m_bounds.m_unk_8 - number) / 2 + number;
    result.Y = (m_bounds.m_unk_C - m_bounds.m_unk_4) / 2 + m_bounds.m_unk_0;
    return result;
}
