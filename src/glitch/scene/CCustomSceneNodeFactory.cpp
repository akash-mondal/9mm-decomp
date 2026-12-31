#include "glitch/ps/PSConstants.h"
#include "glitch/scene/CCustomSceneNodeFactory.h"
#include "glitch/scene/CCameraSceneNode.h"
#include "glitch/scene/CDefaultSceneNodeFactory.h"
#include "glitch/scene/ISceneNode.h"
#include "functions.h"
#include "globals.h"
#include "glitch/gui/ICursorControl.h"
#include "glitch/io/IFileSystem.h"
#include "glitch/scene/CSceneManager.h"



glitch::scene::CCustomSceneNodeFactory::~CCustomSceneNodeFactory()
{
}

glitch::scene::CCustomSceneNodeFactory::CCustomSceneNodeFactory(glitch::scene::CSceneManager *sceneManager, glitch::gui::ICursorControl *cursorControl, const boost::intrusive_ptr<glitch::io::IFileSystem> &intrusive_ptr2)
    : glitch::scene::CDefaultSceneNodeFactory(sceneManager, cursorControl, intrusive_ptr2)
{
}

glitch::scene::CCameraSceneNode *glitch::scene::CCustomSceneNodeFactory::addSceneNode(glitch::scene::E_SCENE_NODE_TYPE e_SCENE_NODE_TYPE, glitch::scene::ISceneNode *sceneNode)
{
    return static_cast<glitch::scene::CCameraSceneNode *>(
        glitch::scene::CDefaultSceneNodeFactory::addSceneNode(e_SCENE_NODE_TYPE, sceneNode));
}

DEFINED_IN_HEADER(glitch::scene::CDefaultSceneNodeFactory::~CDefaultSceneNodeFactory()
{
})
