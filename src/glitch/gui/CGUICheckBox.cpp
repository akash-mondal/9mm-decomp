#include "glitch/gui/CGUICheckBox.h"
#include "functions.h"
#include "globals.h"

bool glitch::gui::CGUICheckBox::isChecked() const
{
    return m_unk_BD;
}

void glitch::gui::CGUICheckBox::setChecked(bool value)
{
    m_unk_BD = value;
}
