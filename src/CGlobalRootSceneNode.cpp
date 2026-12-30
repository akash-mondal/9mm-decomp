#include "glitch/ps/PSConstants.h"
#include "game/CGlobalRootSceneNode.h"
#include "game/C9mmSceneManager.h"
#include "glitch/scene/CCameraSceneNode.h"

DEFINED_IN_HEADER(CGlobalRootSceneNode::~CGlobalRootSceneNode() {})

CGlobalRootSceneNode::CGlobalRootSceneNode(int id)
    : glitch::scene::CEmptySceneNode(id)
{
    m_unk_130.resize(1);
}

bool CGlobalRootSceneNode::onRegisterSceneNode()
{
    const glitch::scene::SViewFrustum &frustum =
        m_sceneManager->m_cameraSceneNode->getViewFrustum();
    memcpy(&m_unk_130[0], &frustum, sizeof(glitch::scene::SViewFrustum));
    static_cast<C9mmSceneManager *>(m_sceneManager)->m_zoneViewFrustums =
        &m_unk_130;
    glitch::scene::ISceneNode::onRegisterSceneNode();
    return true;
}
