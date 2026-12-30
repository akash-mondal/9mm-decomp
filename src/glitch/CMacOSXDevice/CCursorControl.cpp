#include "functions.h"
#include "globals.h"
#include "glitch/core/position2d.h"

bool glitch::CMacOSXDevice::CCursorControl::isVisible() const
{
    return m_isVisible;
}

void glitch::CMacOSXDevice::CCursorControl::setVisible(bool value)
{
    m_isVisible = value;
    m_macOSXDevice->setCursorVisible(value);
}

void glitch::CMacOSXDevice::CCursorControl::setPosition(float value, float value2)
{
    setPosition(static_cast<int>(static_cast<float>(m_unk_10.Width) * value), static_cast<int>(static_cast<float>(m_unk_10.Height) * value2));
}

void glitch::CMacOSXDevice::CCursorControl::setReferenceRect(glitch::core::recti *value)
{
    if (value) {
        m_unk_20.m_unk_0 = value->m_unk_0;
        m_unk_20.m_unk_4 = value->m_unk_4;
        m_unk_20.m_unk_8 = value->m_unk_8;
        int number = value->m_unk_C;
        m_unk_20.m_unk_C = number;
        m_unk_35 = 1;
        unsigned int number2 = number - m_unk_20.m_unk_4;
        if (number2 == 0 || number2 & 1) {
            m_unk_20.m_unk_C = number + 1;
        }
        int number3 = m_unk_20.m_unk_8;
        unsigned int number4 = number3 - m_unk_20.m_unk_0;
        if (number4 == 0 || number4 & 1) {
            m_unk_20.m_unk_8 = number3 + 1;
        }
    } else {
        m_unk_35 = 0;
    }
}

void glitch::CMacOSXDevice::CCursorControl::setPosition(const glitch::core::position2d<int> &a1)
{
    if (m_unk_8 != a1.X || m_unk_C != a1.Y) {
        setPosition(a1.X, a1.Y);
    }
}

void glitch::CMacOSXDevice::CCursorControl::setPosition(const glitch::core::position2d<float> &a1)
{
    setPosition(a1.X, a1.Y);
}
