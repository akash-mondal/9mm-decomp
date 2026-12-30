#include "game/CPlaneSceneNode.h"
#include "game/CLevel.h"
#include "glitch/scene/CSceneManager.h"
#include "glitch/video/CMaterial.h"
#include "glitch/video/IBuffer.h"
#include "glitch/video/detail/SMapBufferBase.h"

typedef glitch::video::detail::SMapBufferBase<
    glitch::video::E_BUFFER_MAP_ACCESS,
    static_cast<glitch::video::E_BUFFER_MAP_ACCESS>(4)>
    MapBufferWrite;

static const glitch::video::E_BUFFER_MAP_ACCESS kMapWrite =
    static_cast<glitch::video::E_BUFFER_MAP_ACCESS>(4);

void CPlaneSceneNode::UpdateVertexBuffer()
{
    glitch::core::aabbox3df boundingBox;
    const float halfHeight = m_unk_118.Y * 0.5f;
    const float halfWidth = m_unk_118.X * 0.5f;
    boundingBox.MinEdge = glitch::core::vector3df(-halfWidth, -halfHeight, -0.5f);
    boundingBox.MaxEdge = glitch::core::vector3df(halfWidth, halfHeight, 0.5f);
    setBoundingBox(boundingBox);
}

bool CPlaneSceneNode::getMaterialCount()
{
    return true;
}

boost::intrusive_ptr<glitch::video::CMaterial> CPlaneSceneNode::getMaterial(unsigned int) const
{
    return m_gameObject.c[3] != 0xff ? m_unk_144 : m_unk_140;
}

CPlaneSceneNode::CPlaneSceneNode(int type)
    : glitch::scene::ISceneNode(
          type,
          glitch::core::vector3df(0.0f, 0.0f, 0.0f),
          glitch::core::quaternion{0.0f, 0.0f, 0.0f, 1.0f},
          glitch::core::vector3df(1.0f, 1.0f, 1.0f))
{
    m_unk_118 = glitch::core::vector2df(0.0f, 0.0f);
    m_boundingBox.MinEdge = glitch::core::vector3df(-1.0f, -1.0f, -1.0f);
    m_boundingBox.MaxEdge = glitch::core::vector3df(1.0f, 1.0f, 1.0f);
}

bool CPlaneSceneNode::onRegisterSceneNode()
{
    if (!CLevel::s_bDebugCol)
        return false;

    m_sceneManager->registerNodeForRendering(
        this,
        getMaterial(0),
        reinterpret_cast<void *>(1),
        static_cast<glitch::scene::E_SCENE_NODE_RENDER_PASS>(3),
        NULL,
        0x7fffffff);

    return glitch::scene::ISceneNode::onRegisterSceneNode();
}

void CPlaneSceneNode::GenerateBoxIndices()
{
    m_unk_15C = 0;

    MapBufferWrite indexMap(m_unk_150, kMapWrite);
    unsigned short *indices = reinterpret_cast<unsigned short *>(indexMap.m_vertex);

    if (m_unk_124 == 0 || m_unk_124 == 2) {
        int count = m_unk_15C;
        indices[count + 0] = 0;
        indices[count + 1] = 1;
        indices[count + 2] = 2;
        indices[count + 3] = 2;
        indices[count + 4] = 3;
        indices[count + 5] = 0;
        m_unk_15C = count + 6;
    }

    if (m_unk_124 == 1 || m_unk_124 == 2) {
        int count = m_unk_15C;
        indices[count + 0] = 0;
        indices[count + 1] = 2;
        indices[count + 2] = 1;
        indices[count + 3] = 2;
        indices[count + 4] = 0;
        indices[count + 5] = 3;
        m_unk_15C = count + 6;
    }

    indexMap.reset(boost::intrusive_ptr<glitch::video::IBuffer>(), kMapWrite);
}

void CPlaneSceneNode::SetFaceType(int faceType)
{
    m_unk_124 = faceType;
    GenerateBoxIndices();
}

void CPlaneSceneNode::ChangeColor(const glitch::video::SColor &color)
{
    m_gameObject = color;
    GenerateBoxVertices();
    UpdateVertexBuffer();
}

void CPlaneSceneNode::ChangeSize(const glitch::core::vector2df &size)
{
    m_unk_118 = size;
    GenerateBoxVertices();
    UpdateVertexBuffer();
}

glitch::scene::E_SCENE_NODE_TYPE CPlaneSceneNode::getType() const
{
    return glitch::scene::ESNT_PLANE;
}

const glitch::core::aabbox3df &CPlaneSceneNode::getBoundingBox() const
{
    return m_boundingBox;
}
