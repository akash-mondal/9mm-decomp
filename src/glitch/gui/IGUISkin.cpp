#include "glitch/gui/IGUISkin.h"
#include "functions.h"
#include "globals.h"

glitch::gui::EGUI_SKIN_TYPE glitch::gui::IGUISkin::getType() const
{
    return static_cast<glitch::gui::EGUI_SKIN_TYPE>(3);
}

glitch::gui::IGUISkin::~IGUISkin()
{
}
