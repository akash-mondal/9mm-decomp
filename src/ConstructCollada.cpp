#include "glitch/ps/PSConstants.h"
#include "glitch/IDevice.h"
#include "glitch/collada/CColladaDatabase.h"
#include "game/CCustomColladaFactory.h"
#include "functions.h"
#include "globals.h"

extern CCustomColladaFactory g_customColladaFactory;

glitch::scene::ISceneNode *ConstructColladaScene(const char *fileName)
{
    return glitch::collada::CColladaDatabase::constructScene(g_device->m_nullDriver, fileName, &g_customColladaFactory);
}

glitch::collada::CSceneNodeAnimator *ConstructColladaAnimator(const char *fileName)
{
    return glitch::collada::CColladaDatabase::constructAnimator(fileName, &g_customColladaFactory);
}
