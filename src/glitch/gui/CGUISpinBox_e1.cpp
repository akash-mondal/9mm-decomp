#include "glitch/gui/CGUISpinBox.h"
#include "functions.h"
#include "globals.h"
#include "glitch/gui/IGUIEditBox.h"

void glitch::gui::CGUISpinBox::setStepSize(float value)
{
    m_stepSize = value;
}

float glitch::gui::CGUISpinBox::getMax() const
{
    return m_max;
}

float glitch::gui::CGUISpinBox::getMin() const
{
    return m_min;
}

void glitch::gui::CGUISpinBox::setRange(float value, float value2)
{
    m_min = value;
    m_max = value2;
    verifyValueRange();
}

glitch::gui::IGUIEditBox *glitch::gui::CGUISpinBox::getEditBox() const
{
    return reinterpret_cast<glitch::gui::IGUIEditBox *>(m_unk_BC);
}

float glitch::gui::CGUISpinBox::getStepSize() const
{
    return m_stepSize;
}
