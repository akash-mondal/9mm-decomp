#include "glitch/collada/CColladaFactory.h"
#include "glitch/collada/CBillboardSceneNode.h"
#include "glitch/collada/CColladaDatabase.h"
#include "glitch/collada/SNode.h"
#include "glitch/collada/CSceneNodeAnimator.h"
#include "glitch/collada/SLibraryAnimationClips.h"
#include "glitch/collada/CRootSceneNode.h"
#include "glitch/collada/CLightSceneNode.h"
#include "glitch/collada/SLight.h"
#include "functions.h"
#include "globals.h"

glitch::collada::CSceneNodeAnimator *glitch::collada::CColladaFactory::createAnimator(const glitch::collada::CColladaDatabase &colladaDatabase, glitch::collada::SLibraryAnimationClips *libraryAnimationClips)
{
    glitch::collada::CSceneNodeAnimator *sceneNodeAnimator = new glitch::collada::CSceneNodeAnimator(colladaDatabase, *libraryAnimationClips);
    return sceneNodeAnimator;
}

glitch::collada::CLightSceneNode *glitch::collada::CColladaFactory::createLight(const glitch::collada::CColladaDatabase &colladaDatabase, glitch::collada::SLight *light)
{
    glitch::collada::CLightSceneNode *lightSceneNode = new glitch::collada::CLightSceneNode(colladaDatabase, *light);
    return lightSceneNode;
}

glitch::collada::CBillboardSceneNode *glitch::collada::CColladaFactory::createBillboard(const glitch::collada::CColladaDatabase &colladaDatabase, glitch::collada::SNode *node)
{
    glitch::collada::CBillboardSceneNode *billboardSceneNode = new glitch::collada::CBillboardSceneNode(colladaDatabase, node);
    return billboardSceneNode;
}

glitch::collada::CRootSceneNode *glitch::collada::CColladaFactory::createScene(const glitch::collada::CColladaDatabase &colladaDatabase)
{
    glitch::collada::CRootSceneNode *rootSceneNode = new glitch::collada::CRootSceneNode(colladaDatabase);
    return rootSceneNode;
}
