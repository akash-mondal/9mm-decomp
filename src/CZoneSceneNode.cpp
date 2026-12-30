#include "game/CZoneSceneNode.h"
#include "game/C9mmSceneManager.h"
#include "glitch/scene/CSceneManager.h"

extern "C" void __cxa_pure_virtual()
{
}

bool CZoneSceneNode::onRegisterSceneNode()
{
    static_cast<C9mmSceneManager *>(m_sceneManager)->m_zoneViewFrustums =
        m_zoneViewFrustums;
    glitch::scene::ISceneNode::onRegisterSceneNode();
    return true;
}

CZoneSceneNode::CZoneSceneNode(
    int id, std::vector<glitch::scene::SViewFrustum> *frustums)
    : glitch::scene::CEmptySceneNode(id)
    , m_zoneViewFrustums(frustums)
{
}

CZoneSceneNode::~CZoneSceneNode()
{
}
