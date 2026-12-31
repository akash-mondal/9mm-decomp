// CCustomGlitchFactory.cpp
#include "game/CCustomGlitchFactory.h"
#include "game/C9mmSceneManager.h"
#include "game/CCustomFileSystem.h"

boost::intrusive_ptr<glitch::io::IFileSystem> CCustomGlitchFactory::createFileSystem()
{
    return new CCustomFileSystem();
}

glitch::scene::CSceneManager *CCustomGlitchFactory::createSceneManager(glitch::video::IVideoDriver *driver, const boost::intrusive_ptr<glitch::io::IFileSystem> &fileSystem,
                                                                       glitch::gui::ICursorControl *cursorControl, glitch::gui::IGUIEnvironment *guiEnvironment)
{
    return new C9mmSceneManager(driver, fileSystem, cursorControl, 0, guiEnvironment);
}
