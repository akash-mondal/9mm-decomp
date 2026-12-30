#include "game/CCustomColladaFactory.h"
#include "game/CCustomCameraSceneNode.h"
#include "glitch/collada/CColladaFactory.h"
#include "glitch/collada/CColladaDatabase.h"
#include "glitch/collada/SGeometry.h"
#include "glitch/collada/CRootSceneNode.h"
#include "glitch/collada/SEffect.h"
#include "glitch/video/IVideoDriver.h"
#include "functions.h"
#include "globals.h"
#include "glitch/collada/SEffectList.h"
#include "glitch/collada/CCoronasSceneNode.h"
#include "glitch/collada/SCoronas.h"
#include "glitch/collada/SForce.h"
#include "glitch/collada/particle_system/CDeflectorForceSceneNode.h"
#include "glitch/collada/particle_system/CGravityForceSceneNode.h"
#include "glitch/collada/particle_system/CWindForceSceneNode.h"

CCustomColladaFactory g_customColladaFactory;

DEFINED_IN_HEADER(CCustomColladaFactory::~CCustomColladaFactory() {})

bool glitch::collada::CColladaFactory::createMaterialRenderer(const glitch::collada::CColladaDatabase &colladaDatabase, glitch::video::IVideoDriver *videoDriver, glitch::collada::SEffect *a_effect, glitch::collada::CRootSceneNode *rootSceneNode)
{
    return 0;
}

glitch::collada::CCameraSceneNode *CCustomColladaFactory::createCameraNode(
    const glitch::collada::CColladaDatabase &database,
    glitch::collada::SCamera *camera)
{
    return new CCustomCameraSceneNode(database, *camera);
}
