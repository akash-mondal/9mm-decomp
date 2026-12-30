#include "game/CCylinderSceneNode.h"
#include "game/CLevel.h"
#include "glitch/core/vector3d.h"
#include "glitch/scene/CSceneManager.h"
#include "glitch/video/CMaterial.h"
#include "glitch/video/CVertexStreams.h"
#include "glitch/video/IBuffer.h"

void CCylinderSceneNode::UpdateVertexBuffer()
{
    glitch::core::aabbox3df boundingBox;
    const float radius = m_unk_138;
    const float negativeRadius = -radius;
    boundingBox.MinEdge = glitch::core::vector3df(negativeRadius, negativeRadius, -0.0f);
    boundingBox.MaxEdge = glitch::core::vector3df(radius, radius, m_unk_13C);
    setBoundingBox(boundingBox);
}

int CCylinderSceneNode::getMaterialCount()
{
    return 2;
}

boost::intrusive_ptr<glitch::video::CMaterial> CCylinderSceneNode::getMaterial(unsigned int materialIndex) const
{
    if (materialIndex == 0)
        return m_unk_160;
    return m_unk_164;
}

CCylinderSceneNode::CCylinderSceneNode(int type)
    : glitch::scene::ISceneNode(
          type,
          glitch::core::vector3df(0.0f, 0.0f, 0.0f),
          glitch::core::quaternion{0.0f, 0.0f, 0.0f, 1.0f},
          glitch::core::vector3df(1.0f, 1.0f, 1.0f))
{
    m_boundingBox.MinEdge = glitch::core::vector3df(-1.0f, -1.0f, -1.0f);
    m_boundingBox.MaxEdge = glitch::core::vector3df(1.0f, 1.0f, 1.0f);
    m_unk_184 = -1;
    m_unk_188 = -1;
    m_unk_18C = -1;
}

bool CCylinderSceneNode::onRegisterSceneNode()
{
    if (!CLevel::s_bDebugCol)
        return false;

    const glitch::scene::E_SCENE_NODE_RENDER_PASS pass =
        static_cast<glitch::scene::E_SCENE_NODE_RENDER_PASS>(3);

    if (m_unk_17C > 0) {
        m_sceneManager->registerNodeForRendering(
            this, getMaterial(0), reinterpret_cast<void *>(1), pass, nullptr, 0x7fffffff);
    }
    if (m_unk_180 > 0) {
        m_sceneManager->registerNodeForRendering(
            this, getMaterial(1), reinterpret_cast<void *>(2), pass, nullptr, 0x7fffffff);
    }

    return glitch::scene::ISceneNode::onRegisterSceneNode();
}

void CCylinderSceneNode::EnableClosed(bool closed)
{
    m_unk_134 = closed;
    GenerateCylinderIndices();
    UpdateVertexBuffer();
}

void CCylinderSceneNode::SetNoSectorsEnabled(int sectors)
{
    if (sectors < 0)
        sectors = 0;
    if (sectors > m_unk_140)
        sectors = m_unk_140;

    m_unk_144 = sectors;
    GenerateCylinderIndices();
    UpdateVertexBuffer();
}

void CCylinderSceneNode::SetSectorsFaceType(int faceType)
{
    m_unk_130 = faceType;
    GenerateCylinderIndices();
    UpdateVertexBuffer();
}

void CCylinderSceneNode::SetBottomFaceType(int faceType)
{
    m_unk_12C = faceType;
    GenerateCylinderIndices();
    UpdateVertexBuffer();
}

void CCylinderSceneNode::SetTopFaceType(int faceType)
{
    m_unk_128 = faceType;
    GenerateCylinderIndices();
    UpdateVertexBuffer();
}

void CCylinderSceneNode::ChangeNoSectors(int sectors)
{
    m_unk_140 = sectors;
    if (sectors < m_unk_144)
        m_unk_144 = sectors;

    m_unk_184 = -1;
    m_unk_188 = -1;
    m_unk_18C = -1;
    GenerateCylinderVertices();
    GenerateCylinderIndices();
    UpdateVertexBuffer();
}

void CCylinderSceneNode::ChangeHeight(float height)
{
    m_unk_13C = height;
    GenerateCylinderVertices();
    UpdateVertexBuffer();
}

void CCylinderSceneNode::ChangeRadius(float radius)
{
    m_unk_138 = radius;
    GenerateCylinderVertices();
    UpdateVertexBuffer();
}

void CCylinderSceneNode::ChangeOddFacesColor(const glitch::video::SColor &color)
{
    m_unk_124 = color;
    GenerateCylinderVertices();
    GenerateCylinderIndices();
    UpdateVertexBuffer();
}
