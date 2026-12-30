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
#include "glitch/ps/GNPSParticle.h"
#include "glitch/ps/PForce.h"
#include "glitch/ps/SParticle.h"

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

void glitch::collada::CColladaFactory::getAdditionalEffects(const glitch::collada::CColladaDatabase &colladaDatabase, glitch::collada::SEffect *a_effect, glitch::collada::SEffectList &effectList)
{
}

glitch::collada::CCoronasSceneNode *glitch::collada::CColladaFactory::createCoronas(const glitch::collada::CColladaDatabase &colladaDatabase, glitch::video::IVideoDriver *videoDriver, glitch::collada::SCoronas *coronas, glitch::collada::CRootSceneNode *rootSceneNode)
{
    glitch::collada::CCoronasSceneNode *coronasSceneNode = new glitch::collada::CCoronasSceneNode(colladaDatabase, videoDriver, *coronas, rootSceneNode);
    return coronasSceneNode;
}

glitch::collada::particle_system::CDeflectorForceSceneNode *glitch::collada::CColladaFactory::createParticleSystemDeflectorForce(const glitch::collada::CColladaDatabase &colladaDatabase, glitch::collada::SForce *force)
{
    glitch::collada::particle_system::CDeflectorForceSceneNode *deflectorForceSceneNode = new glitch::collada::particle_system::CDeflectorForceSceneNode(colladaDatabase, *force);
    return deflectorForceSceneNode;
}

glitch::collada::particle_system::CGravityForceSceneNode *glitch::collada::CColladaFactory::createParticleSystemGravityForce(const glitch::collada::CColladaDatabase &colladaDatabase, glitch::collada::SForce *force)
{
    glitch::collada::particle_system::CGravityForceSceneNode *gravityForceSceneNode = new glitch::collada::particle_system::CGravityForceSceneNode(colladaDatabase, *force);
    return gravityForceSceneNode;
}

glitch::collada::particle_system::CWindForceSceneNode *glitch::collada::CColladaFactory::createParticleSystemWindForce(const glitch::collada::CColladaDatabase &colladaDatabase, glitch::collada::SForce *force)
{
    glitch::collada::particle_system::CWindForceSceneNode *windForceSceneNode = new glitch::collada::particle_system::CWindForceSceneNode(colladaDatabase, *force);
    return windForceSceneNode;
}

template<> glitch::ps::PForce<glitch::ps::SParticle>::~PForce()
{
}

template<> glitch::ps::PForce<glitch::ps::GNPSParticle>::~PForce()
{
}
