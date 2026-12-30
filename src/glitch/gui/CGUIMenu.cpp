#include "glitch/gui/CGUIMenu.h"
#include "glitch/gui/CGUIContextMenu.h"
#include "functions.h"
#include "globals.h"

glitch::core::recti glitch::gui::CGUIMenu::getRect(const glitch::gui::CGUIContextMenu::SItem &a_item, const glitch::core::recti &recti2) const
{
    return getHRect(a_item, recti2);
}
