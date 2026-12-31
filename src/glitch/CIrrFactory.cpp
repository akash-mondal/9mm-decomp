// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "glitch/CIrrFactory.h"
#include "glitch/gui/CGUIEnvironment.h"
#include "glitch/io/CFileSystem.h"
#include "glitch/scene/CSceneManager.h"
#include "glitch/ps/PSHalf.h"
#include "functions.h"
#include "globals.h"

namespace glitch {

CIrrFactory *CIrrFactory::s_instance[2];

CIrrFactory *CIrrFactory::getInstance()
{
    if (s_instance[0])
        return s_instance[0];

    static CIrrFactory inst;
    return &inst;
}

CIrrFactory::~CIrrFactory()
{
}

boost::intrusive_ptr<io::IFileSystem> CIrrFactory::createFileSystem()
{
    return new io::CFileSystem();
}

scene::CSceneManager *CIrrFactory::createSceneManager(video::IVideoDriver *driver, const boost::intrusive_ptr<io::IFileSystem> &fileSystem, gui::ICursorControl *cursorControl,
                                                      gui::IGUIEnvironment *guiEnvironment)
{
    return new scene::CSceneManager(driver, fileSystem, cursorControl, 0, guiEnvironment);
}

gui::CGUIEnvironment *CIrrFactory::createGUIEnvironment(const boost::intrusive_ptr<io::IFileSystem> &fileSystem, video::IVideoDriver *driver, IOSOperator *osOperator)
{
    return new gui::CGUIEnvironment(fileSystem, driver, osOperator);
}

CIrrFactory::CIrrFactory()
{
    s_instance[0] = this;
}

}
