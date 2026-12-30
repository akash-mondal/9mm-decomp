#include "glitch/gui/CGUIComboBox.h"
#include "functions.h"
#include "globals.h"

int glitch::gui::CGUIComboBox::getSelected() const
{
    return m_selected;
}

unsigned int glitch::gui::CGUIComboBox::getItemCount() const
{
    return (reinterpret_cast<int>(&*m_unk_C8.end()) - reinterpret_cast<int>(&*m_unk_C8.begin())) >> 2;
}

void glitch::gui::CGUIComboBox::setTextAlignment(glitch::gui::EGUI_ALIGNMENT eGUI_ALIGNMENT, glitch::gui::EGUI_ALIGNMENT eGUI_ALIGNMENT2)
{
    m_hTextAlign = eGUI_ALIGNMENT;
    m_vTextAlign = eGUI_ALIGNMENT2;
    m_cguiStaticText->setTextAlignment(static_cast<glitch::gui::EGUI_ALIGNMENT>(eGUI_ALIGNMENT), static_cast<glitch::gui::EGUI_ALIGNMENT>(eGUI_ALIGNMENT2));
}
