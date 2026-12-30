#include "glitch/ps/PSConstants.h"
#include "game/CZoneSceneNode.h"
#include "game/C9mmSceneManager.h"
#include "glitch/scene/CSceneManager.h"



DEFINED_IN_HEADER(CZoneSceneNode::~CZoneSceneNode() {})

CZoneSceneNode::CZoneSceneNode(
    int id, std::vector<glitch::scene::SViewFrustum> *frustums)
    : glitch::scene::CEmptySceneNode(id)
    , m_zoneViewFrustums(frustums)
{
}

bool CZoneSceneNode::onRegisterSceneNode()
{
    static_cast<C9mmSceneManager *>(m_sceneManager)->m_zoneViewFrustums =
        m_zoneViewFrustums;
    glitch::scene::ISceneNode::onRegisterSceneNode();
    return true;
}
