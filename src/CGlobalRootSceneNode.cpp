#include "glitch/ps/PSConstants.h"
#include "game/CGlobalRootSceneNode.h"
#include "game/C9mmSceneManager.h"
#include "glitch/scene/CCameraSceneNode.h"
#include "glitch/scene/SViewFrustum.h"

namespace glitch { namespace scene {

SViewFrustum::SViewFrustum()
{
}

SViewFrustum::SViewFrustum(const SViewFrustum &other)
    : m_unk_0(other.m_unk_0),
      m_unk_C(other.m_unk_C),
      m_unk_1C(other.m_unk_1C),
      m_unk_2C(other.m_unk_2C),
      m_unk_3C(other.m_unk_3C),
      m_unk_4C(other.m_unk_4C),
      m_unk_5C(other.m_unk_5C),
      m_unk_6C(other.m_unk_6C),
      m_unk_84(other.m_unk_84, core::matrix4::EM4CONST_COPY),
      m_unk_C8(other.m_unk_C8, core::matrix4::EM4CONST_COPY),
      m_unk_10C(other.m_unk_10C, core::matrix4::EM4CONST_COPY),
      m_unk_150(other.m_unk_150, core::matrix4::EM4CONST_COPY),
      m_unk_194(other.m_unk_194, core::matrix4::EM4CONST_COPY),
      m_unk_1D8(other.m_unk_1D8, core::matrix4::EM4CONST_COPY)
{
}

}}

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
