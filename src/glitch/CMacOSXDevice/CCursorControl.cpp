#include "functions.h"
#include "globals.h"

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
