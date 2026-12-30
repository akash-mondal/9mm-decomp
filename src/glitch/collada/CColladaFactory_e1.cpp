#include "glitch/collada/CColladaFactory.h"
#include "glitch/collada/CColladaDatabase.h"
#include "glitch/collada/SGeometry.h"
#include "glitch/collada/CRootSceneNode.h"
#include "glitch/collada/SEffect.h"
#include "glitch/video/IVideoDriver.h"
#include "functions.h"
#include "globals.h"

bool glitch::collada::CColladaFactory::isSharingMeshBuffers(const glitch::collada::CColladaDatabase &colladaDatabase, glitch::collada::SGeometry *geometry)
{
    return 1;
}

bool glitch::collada::CColladaFactory::createMaterialRenderer(const glitch::collada::CColladaDatabase &colladaDatabase, glitch::video::IVideoDriver *videoDriver, glitch::collada::SEffect *a_effect, glitch::collada::CRootSceneNode *rootSceneNode)
{
    return 0;
}

glitch::collada::CColladaFactory::~CColladaFactory()
{
}
