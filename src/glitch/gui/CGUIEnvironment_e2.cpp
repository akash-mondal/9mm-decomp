#include "glitch/gui/CGUIEnvironment.h"
#include "glitch/io/IReadFile.h"
#include "functions.h"
#include "globals.h"
#include "glitch/gui/IGUIElementFactory.h"

bool glitch::gui::CGUIEnvironment::removeTTFontFace(glitch::io::IReadFile *readFile)
{
    return 1;
}

bool glitch::gui::CGUIEnvironment::removeTTFont(const char *text, unsigned int value)
{
    return 1;
}

bool glitch::gui::CGUIEnvironment::removeTTFont(glitch::io::IReadFile *readFile, unsigned int value)
{
    return 1;
}

void glitch::gui::CGUIEnvironment::registerGUIElementFactory(glitch::gui::IGUIElementFactory *guiElementFactory)
{
    if (guiElementFactory) {
        guiElementFactory->m_refCounter = guiElementFactory->m_refCounter + 1;
        m_unk_D0.push_back(guiElementFactory);
    }
}
