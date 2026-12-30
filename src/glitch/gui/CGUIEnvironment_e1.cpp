#include "glitch/gui/CGUIEnvironment.h"
#include "glitch/gui/IGUIElement.h"
#include "glitch/IEventReceiver.h"
#include "functions.h"
#include "globals.h"
#include "glitch/io/IReadFile.h"
#include "glitch/video/IVideoDriver.h"
#include "glitch/IOSOperator.h"
#include "glitch/gui/IGUISkin.h"
#include "glitch/io/IFileSystem.h"

bool glitch::gui::CGUIEnvironment::getTTFont(const char *text, unsigned int value)
{
    return 0;
}

bool glitch::gui::CGUIEnvironment::getTTFont(glitch::io::IReadFile *readFile, unsigned int value)
{
    return 0;
}

bool glitch::gui::CGUIEnvironment::removeTTFontFace(const char *text)
{
    return 1;
}

glitch::io::IFileSystem *glitch::gui::CGUIEnvironment::getFileSystem() const
{
    return reinterpret_cast<const glitch::io::IFileSystem *>(&m_fileSystem);
}
