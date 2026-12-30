#include "glitch/gui/CGUIEnvironment.h"
#include "functions.h"
#include "globals.h"

unsigned int glitch::gui::CGUIEnvironment::getRegisteredGUIElementFactoryCount() const
{
    return (reinterpret_cast<int>(&*m_unk_D0.end()) - reinterpret_cast<int>(&*m_unk_D0.begin())) >> 2;
}
