#include "glitch/gui/CGUIEnvironment.h"
#include "glitch/gui/IGUIElementFactory.h"
#include "functions.h"
#include "globals.h"

glitch::gui::IGUIElementFactory *glitch::gui::CGUIEnvironment::getGUIElementFactory(unsigned int value) const
{
    glitch::gui::IGUIElementFactory **guiElementFactory = &*m_unk_D0.begin();
    if (static_cast<unsigned int>((reinterpret_cast<int>(&*m_unk_D0.end()) - reinterpret_cast<int>(guiElementFactory)) >> 2) > value) {
        return guiElementFactory[value];
    }
    return 0;
}
