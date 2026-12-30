#include "glitch/CIrrFactory.h"
#include "functions.h"
#include "globals.h"
#include "glitch/IOSOperator.h"
#include "glitch/gui/CGUIEnvironment.h"
#include "glitch/io/IFileSystem.h"
#include "glitch/video/IVideoDriver.h"
#include "glitch/gui/ICursorControl.h"
#include "glitch/gui/IGUIEnvironment.h"
#include "glitch/scene/CSceneManager.h"

glitch::CIrrFactory::~CIrrFactory()
{
}

glitch::scene::CSceneManager *glitch::CIrrFactory::createSceneManager(glitch::video::IVideoDriver *videoDriver, const boost::intrusive_ptr<glitch::io::IFileSystem> &intrusive_ptr2, glitch::gui::ICursorControl *cursorControl, glitch::gui::IGUIEnvironment *guiEnvironment)
{
    glitch::scene::CSceneManager *sceneManager = new glitch::scene::CSceneManager(videoDriver, intrusive_ptr2, cursorControl, 0, guiEnvironment);
    return sceneManager;
}

glitch::gui::CGUIEnvironment *glitch::CIrrFactory::createGUIEnvironment(const boost::intrusive_ptr<glitch::io::IFileSystem> &intrusive_ptr2, glitch::video::IVideoDriver *videoDriver, glitch::IOSOperator *osOperator)
{
    glitch::gui::CGUIEnvironment *guiEnvironment = new glitch::gui::CGUIEnvironment(intrusive_ptr2, videoDriver, osOperator);
    return guiEnvironment;
}
