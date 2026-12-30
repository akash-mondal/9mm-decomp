#include "game/C9mmSceneManager.h"
#include "glitch/collada/CCameraSceneNode.h"
#include "functions.h"
#include "globals.h"
#include "game/CLevel.h"
#include "glitch/scene/ISceneNode.h"
#include "glitch/IReferenceCounted.h"

void C9mmSceneManager::switchToCinematicCamera(glitch::collada::CCameraSceneNode *cameraSceneNode)
{
    setActiveCamera(cameraSceneNode);
    m_unk_1AB = 1;
}

void C9mmSceneManager::switchToNormalCamera()
{
    CLevel::GetLevel()->m_gameCamera->ActivateFromCurrentCamera();
    glitch::scene::ISceneNode *sceneNode = CLevel::GetLevel()->m_gameCamera->GetSceneNode();
    sceneNode->setVisible(1);
    m_unk_1AB = 0;
}

C9mmSceneManager::~C9mmSceneManager()
{
    reinterpret_cast<glitch::IReferenceCounted *>(reinterpret_cast<int>(m_globalRootSceneNode) + *reinterpret_cast<int *>(*reinterpret_cast<int *>(m_globalRootSceneNode) + -0xc))->drop();
}
