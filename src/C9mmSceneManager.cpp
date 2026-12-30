#include "game/C9mmSceneManager.h"
#include "glitch/collada/CCameraSceneNode.h"
#include "functions.h"
#include "globals.h"
#include "game/CLevel.h"
#include "glitch/scene/ISceneNode.h"
#include "glitch/IReferenceCounted.h"
#include "glitch/scene/SViewFrustum.h"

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

bool glitch::scene::SViewFrustum::intersects3(const glitch::core::aabbox3df &aabbox3df2) const
{
    if (m_unk_6C.MinEdge.X <= aabbox3df2.MaxEdge.X && m_unk_6C.MinEdge.Y <= aabbox3df2.MaxEdge.Y && m_unk_6C.MinEdge.Z <= aabbox3df2.MaxEdge.Z && aabbox3df2.MinEdge.X <= m_unk_6C.MaxEdge.X && aabbox3df2.MinEdge.Y <= m_unk_6C.MaxEdge.Y && aabbox3df2.MinEdge.Z <= m_unk_6C.MaxEdge.Z) {
        return intersectsWithoutBoxTest3(aabbox3df2);
    }
    return 0;
}
