#include "game/CBulletSceneNode.h"
#include "glitch/ISharedMemoryBlockHeader.h"
#include "glitch/scene/CSceneManager.h"
#include "glitch/video/CMaterial.h"
#include "glitch/video/CMaterialRenderer.h"
#include "glitch/video/ITexture.h"
#include "glitch/video/detail/IMaterialParameters.h"

typedef glitch::video::detail::IMaterialParameters<
    glitch::video::CMaterial,
    glitch::ISharedMemoryBlockHeader<glitch::video::CMaterial>
> CMaterialParameters;

unsigned int CBulletSceneNode::getMaterialCount() const
{
    return 1;
}

boost::intrusive_ptr<glitch::video::CMaterial> CBulletSceneNode::getMaterial(unsigned int) const
{
    return m_unk_130;
}

bool CBulletSceneNode::onRegisterSceneNode()
{
    m_sceneManager->registerNodeForRendering(
        this,
        m_unk_130,
        reinterpret_cast<void *>(1),
        static_cast<glitch::scene::E_SCENE_NODE_RENDER_PASS>(3),
        nullptr,
        0x7fffffff);

    return glitch::scene::ISceneNode::onRegisterSceneNode();
}

void CBulletSceneNode::onAnimate(unsigned int timeMs)
{
    glitch::scene::ISceneNode::onAnimate(timeMs);
}

void CBulletSceneNode::setDirection(const glitch::core::vector3df &direction)
{
    m_unk_150 = direction;
    m_boundingBox.MaxEdge = glitch::core::vector3df(0.0f, 0.0f, 0.0f);
    m_boundingBox.MinEdge = glitch::core::vector3df(0.0f, 0.0f, 0.0f);

    if (0.0f < direction.X)
        m_boundingBox.MaxEdge.X = direction.X;
    if (m_boundingBox.MaxEdge.Y < direction.Y)
        m_boundingBox.MaxEdge.Y = direction.Y;
    if (m_boundingBox.MaxEdge.Z < direction.Z)
        m_boundingBox.MaxEdge.Z = direction.Z;

    if (direction.X < m_boundingBox.MinEdge.X)
        m_boundingBox.MinEdge.X = direction.X;
    if (direction.Y < m_boundingBox.MinEdge.Y)
        m_boundingBox.MinEdge.Y = direction.Y;
    if (direction.Z < m_boundingBox.MinEdge.Z)
        m_boundingBox.MinEdge.Z = direction.Z;

    m_boundingBox.MinEdge.X -= m_unk_14C;
    m_boundingBox.MinEdge.Y -= m_unk_14C;
    m_boundingBox.MinEdge.Z -= m_unk_14C;
    m_unk_108 |= 0x100;
}

void CBulletSceneNode::initNode(const boost::intrusive_ptr<glitch::video::ITexture> &texture, int a2, int a3)
{
    CMaterialParameters *parameters = reinterpret_cast<CMaterialParameters *>(m_unk_130.get());
    unsigned short parameterId = parameters->m_materialRenderer->getParameterID(
        glitch::video::ESPT_TEXTURE, 0);
    parameters->setParameterCvt(parameterId, 0, texture);

    m_unk_14C = static_cast<float>(a2);
    m_unk_148 = static_cast<float>(a3);
}

glitch::scene::E_SCENE_NODE_TYPE CBulletSceneNode::getType() const
{
    return glitch::scene::ESNT_BULLET;
}

const glitch::core::aabbox3df &CBulletSceneNode::getBoundingBox() const
{
    return m_boundingBox;
}
