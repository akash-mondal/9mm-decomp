#include "game/LensFlareSceneNode.h"
#include "glitch/core/dimension2d.h"
#include "glitch/core/vector3d.h"
#include "glitch/scene/CBillboardSceneNode.h"
#include "glitch/scene/CCameraSceneNode.h"
#include "glitch/scene/CSceneManager.h"
#include "glitch/video/CMaterial.h"
#include "glitch/video/CMaterialRenderer.h"
#include "glitch/video/SColor.h"
#include <cmath>

LensFlareSceneNode::LensFlareSceneNode(int type)
    : glitch::scene::ISceneNode(
          type,
          glitch::core::vector3df(0.0f, 0.0f, 0.0f),
          glitch::core::quaternion{0.0f, 0.0f, 0.0f, 1.0f},
          glitch::core::vector3df(1.0f, 1.0f, 1.0f))
{
}

LensFlareSceneNode::~LensFlareSceneNode()
{
    for (unsigned int i = 0; i < m_unk_13C.size(); ++i) {
        if (m_unk_13C[i]) {
            m_unk_13C[i]->remove();
            m_unk_13C[i]->drop();
        }
    }
    m_unk_13C.clear();
    m_unk_148.clear();
    m_unk_154.clear();
}

void LensFlareSceneNode::render(void *)
{
    glitch::scene::CSceneManager *sceneManager = m_sceneManager;
    if (!sceneManager->m_cameraSceneNode) {
        return;
    }
    if (!sceneManager->m_unk_14) {
        return;
    }

    glitch::core::vector3df cameraPos = sceneManager->m_cameraSceneNode->getAbsolutePosition();
    glitch::core::vector3df camPos;
    camPos.X = cameraPos.X;
    camPos.Y = cameraPos.Y;
    camPos.Z = cameraPos.Z;
    glitch::core::vector3df nodePos = getAbsolutePosition();

    float diffZ = camPos.Z - nodePos.Z;
    float diffY = camPos.Y - nodePos.Y;
    float diffX = camPos.X - nodePos.X;
    float dist = sqrtf(diffX * diffX + diffY * diffY + diffZ * diffZ);

    const glitch::core::vector3df &target = sceneManager->m_cameraSceneNode->getTarget();
    glitch::core::vector3df camDir(
        target.X - camPos.X,
        target.Y - camPos.Y,
        target.Z - camPos.Z);
    camDir.normalize();

    glitch::core::vector3df flareVec;
    const glitch::core::vector3df currentPos = getAbsolutePosition();
    flareVec = glitch::core::vector3df(
        (dist * camDir.X + camPos.X) - currentPos.X,
        (dist * camDir.Y + camPos.Y) - currentPos.Y,
        (dist * camDir.Z + camPos.Z) - currentPos.Z);
    float flareDist = sqrtf(
        flareVec.X * flareVec.X +
        flareVec.Y * flareVec.Y +
        flareVec.Z * flareVec.Z);
    flareVec.normalize();

    for (unsigned int i = 0; i < m_unk_13C.size(); ++i) {
        float offset = flareDist * m_unk_154[i];
        glitch::core::vector3df billPos(
            offset * flareVec.X,
            offset * flareVec.Y,
            offset * flareVec.Z);
        m_unk_13C[i]->setPosition(billPos);
    }
}

void LensFlareSceneNode::onAnimate(unsigned int timeMs)
{
    if (!m_unk_124 && m_sceneManager->m_cameraSceneNode) {
        setPosition(m_initialPos + m_sceneManager->m_cameraSceneNode->getAbsolutePosition());
    }
    glitch::scene::ISceneNode::onAnimate(timeMs);
}

void LensFlareSceneNode::SetScale(float scale)
{
    m_unk_128 = scale;
    for (int i = 0; i < static_cast<int>(m_unk_13C.size()); ++i) {
        const float size = m_unk_148[i] * m_unk_128;
        m_unk_13C[i]->setSize(glitch::core::dimension2df(size, size));
    }
}

bool LensFlareSceneNode::onRegisterSceneNode()
{
    const bool visible = (m_unk_108 & 1) != 0;
    if (visible) {
        m_sceneManager->registerNodeForRendering(
            this, m_unk_130[0], reinterpret_cast<void *>(1),
            static_cast<glitch::scene::E_SCENE_NODE_RENDER_PASS>(8), NULL, 0x400);
    }
    m_unk_13C[0]->setVisible(visible);
    for (int i = 1; i < static_cast<int>(m_unk_13C.size()); ++i) {
        m_unk_13C[i]->setVisible(m_unk_12C > 0);
    }
    return true;
}

void LensFlareSceneNode::SetAlpha(unsigned char alpha)
{
    m_unk_12C = alpha;
    for (int i = 1; i < static_cast<int>(m_unk_13C.size()); ++i) {
        m_unk_13C[i]->setColor(glitch::video::SColor(alpha, 255, 255, 255));
    }
}

boost::intrusive_ptr<glitch::video::CMaterial> LensFlareSceneNode::getMaterial(unsigned int i) const
{
    return m_unk_130[i];
}

const glitch::core::aabbox3df &LensFlareSceneNode::getBoundingBox() const
{
    return m_unk_13C[0]->getBoundingBox();
}

void LensFlareSceneNode::SetInitialPos(glitch::core::vector3df pos)
{
    m_initialPos = pos;
}

void LensFlareSceneNode::SetFixed(bool fixed)
{
    m_unk_124 = fixed;
    setPosition(m_initialPos);
}
