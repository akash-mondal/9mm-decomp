#include "game/CCustomColladaFactory.h"
#include "game/CCustomCameraSceneNode.h"

CCustomColladaFactory::~CCustomColladaFactory()
{
}

glitch::collada::CCameraSceneNode *CCustomColladaFactory::createCameraNode(
    const glitch::collada::CColladaDatabase &database,
    glitch::collada::SCamera *camera)
{
    return new CCustomCameraSceneNode(database, *camera);
}

CCustomColladaFactory g_customColladaFactory;
