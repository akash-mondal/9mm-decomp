#include "glitch/gui/CDefaultGUIElementFactory.h"
#include "functions.h"
#include "globals.h"

int glitch::gui::CDefaultGUIElementFactory::getCreatableGUIElementTypeCount() const
{
    return 0x16;
}

glitch::gui::EGUI_ELEMENT_TYPE glitch::gui::CDefaultGUIElementFactory::getCreateableGUIElementType(int value) const
{
    if (static_cast<unsigned int>(value) <= 0x15) {
        return static_cast<glitch::gui::EGUI_ELEMENT_TYPE>(value);
    }
    return static_cast<glitch::gui::EGUI_ELEMENT_TYPE>(0x17);
}
