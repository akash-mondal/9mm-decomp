#include "game/CPlaneSceneNode.h"
#include "game/CLevel.h"
#include "glitch/scene/CSceneManager.h"
#include "glitch/video/CMaterial.h"
#include "glitch/video/IBuffer.h"
#include "glitch/video/detail/SMapBufferBase.h"
#include "glitch/video/CMaterialRendererManager.h"
#include "glitch/video/CMaterialVertexAttributeMap.h"
#include "glitch/video/CPrimitiveStream.h"
#include "glitch/video/CVertexStreams.h"
#include "glitch/video/IVideoDriver.h"
#include "glitch/video/SVertexStreamData.h"
#include "functions.h"
#include "globals.h"

typedef glitch::video::detail::SMapBufferBase<
    glitch::video::E_BUFFER_MAP_ACCESS,
    static_cast<glitch::video::E_BUFFER_MAP_ACCESS>(4)>
    MapBufferWrite;
static const glitch::video::E_BUFFER_MAP_ACCESS kMapWrite =
    static_cast<glitch::video::E_BUFFER_MAP_ACCESS>(4);
struct PlaneVertex {
    float x;
    float y;
    float z;
    unsigned int color;
};

const glitch::core::aabbox3df &CPlaneSceneNode::getBoundingBox() const
{
    return m_boundingBox;
}

glitch::scene::E_SCENE_NODE_TYPE CPlaneSceneNode::getType() const
{
    return glitch::scene::ESNT_PLANE;
}

void CPlaneSceneNode::Init()
{
    boost::intrusive_ptr<glitch::video::CMaterial> material0 =
        m_sceneManager->m_unk_14->m_unk_B4->getMaterialInstance(
            static_cast<glitch::video::E_MATERIAL_TYPE>(0), true);
    m_unk_140 = material0;

    boost::intrusive_ptr<glitch::video::CMaterial> material1 =
        m_sceneManager->m_unk_14->m_unk_B4->getMaterialInstance(
            static_cast<glitch::video::E_MATERIAL_TYPE>(1), true);
    m_unk_144 = material1;

    m_unk_148 = glitch::video::CVertexStreams::allocate(0, 0x40000).get();
    m_unk_14C = m_sceneManager->m_unk_14->createBuffer(
        static_cast<glitch::video::E_BUFFER_TYPE>(0),
        static_cast<glitch::video::E_BUFFER_USAGE>(4),
        0,
        NULL,
        true);

    glitch::video::SVertexStreamData posStream;
    posStream.m_referenceCounted = m_unk_14C;
    posStream.m_buffer = 0;
    posStream.m_unk_8 = static_cast<glitch::video::E_VERTEX_ATTRIBUTE_VALUE_TYPE>(6);
    posStream.m_unk_C = 3;
    posStream.m_unk_E = 0x10;
    m_unk_148->setStream(&m_unk_148->m_unk_14, posStream, false);

    glitch::video::SVertexStreamData colStream;
    colStream.m_referenceCounted = m_unk_14C;
    colStream.m_buffer = 0xc;
    colStream.m_unk_8 = static_cast<glitch::video::E_VERTEX_ATTRIBUTE_VALUE_TYPE>(1);
    colStream.m_unk_C = 4;
    colStream.m_unk_E = 0x10;
    m_unk_148->setStream(&m_unk_148->m_unk_24, colStream, false);

    m_unk_148->m_data = 4;
    m_unk_14C->reset(0x40, new char[0x40], true);

    m_unk_150 = m_sceneManager->m_unk_14->createBuffer(
        static_cast<glitch::video::E_BUFFER_TYPE>(1),
        static_cast<glitch::video::E_BUFFER_USAGE>(4),
        0x18,
        new char[0x18],
        true);

    m_unk_154 = glitch::video::CMaterialVertexAttributeMap::allocate(
        m_unk_140->m_unk_4, m_unk_148);
    m_unk_158 = glitch::video::CMaterialVertexAttributeMap::allocate(
        m_unk_144->m_unk_4, m_unk_148);

    m_automaticCulling = static_cast<glitch::scene::E_CULLING_TYPE>(2);
    m_unk_118 = glitch::core::vector2df(50.0f, 50.0f);
    m_gameObject = glitch::video::SColor(255, 0, 0, 255);

    GenerateBoxVertices();
    GenerateBoxIndices();
    UpdateVertexBuffer();
}

void CPlaneSceneNode::ChangeSize(const glitch::core::vector2df &size)
{
    m_unk_118 = size;
    GenerateBoxVertices();
    UpdateVertexBuffer();
}

void CPlaneSceneNode::ChangeColor(const glitch::video::SColor &color)
{
    m_gameObject = color;
    GenerateBoxVertices();
    UpdateVertexBuffer();
}

void CPlaneSceneNode::GenerateBoxVertices()
{
    float halfWidth = m_unk_118.X * 0.5f;
    float halfHeight = m_unk_118.Y * 0.5f;

    MapBufferWrite vertexMap(m_unk_14C, kMapWrite);
    PlaneVertex *vertices = reinterpret_cast<PlaneVertex *>(vertexMap.m_vertex);

    vertices[0].y = -halfHeight;
    vertices[0].x = -halfWidth;
    vertices[0].z = 0.0f;
    vertices[0].color = m_gameObject.raw();

    vertices[1].x = halfWidth;
    vertices[1].y = -halfHeight;
    vertices[1].z = 0.0f;
    vertices[1].color = m_gameObject.raw();

    vertices[2].x = halfWidth;
    vertices[2].y = halfHeight;
    vertices[2].z = 0.0f;
    vertices[2].color = m_gameObject.raw();

    vertices[3].x = -halfWidth;
    vertices[3].y = halfHeight;
    vertices[3].z = 0.0f;
    vertices[3].color = m_gameObject.raw();

    vertexMap.reset(boost::intrusive_ptr<glitch::video::IBuffer>(), kMapWrite);
    m_unk_14C.get()->bind(true);
    m_unk_148.get()->updateStates(false);
}

void CPlaneSceneNode::SetFaceType(int faceType)
{
    m_unk_124 = faceType;
    GenerateBoxIndices();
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

void CPlaneSceneNode::render(void *)
{
    glitch::video::IVideoDriver *driver = m_sceneManager->m_unk_14;
    if (!driver || m_unk_15C <= 0)
        return;

    driver->setMaterial(getMaterial(0), NULL);
    driver->setTransform(
        static_cast<glitch::video::E_TRANSFORMATION_STATE>(1),
        getAbsoluteTransformation());

    const unsigned long primitiveCount = m_unk_15C;
    glitch::video::CPrimitiveStream stream;
    stream.m_buffer = m_unk_150;
    stream.m_unk_4 = 0;
    stream.m_unk_8 = primitiveCount;
    stream.m_unk_C = 0;
    stream.m_unk_10 = 4;
    stream.m_unk_14 = 1;
    stream.m_unk_16 = 6;

    driver->draw(m_unk_148, stream, NULL);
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

boost::intrusive_ptr<glitch::video::CMaterial> CPlaneSceneNode::getMaterial(unsigned int) const
{
    return m_gameObject.Alpha != 0xff ? m_unk_144 : m_unk_140;
}

bool CPlaneSceneNode::getMaterialCount()
{
    return true;
}

void CPlaneSceneNode::UpdateVertexBuffer()
{
    glitch::core::aabbox3df boundingBox;
    const float halfHeight = m_unk_118.Y * 0.5f;
    const float halfWidth = m_unk_118.X * 0.5f;
    boundingBox.MinEdge = glitch::core::vector3df(-halfWidth, -halfHeight, -0.5f);
    boundingBox.MaxEdge = glitch::core::vector3df(halfWidth, halfHeight, 0.5f);
    setBoundingBox(boundingBox);
}


CPlaneSceneNode::~CPlaneSceneNode()
{
    m_unk_140 = NULL;
    m_unk_144 = NULL;
    m_unk_148 = NULL;
    m_unk_14C = NULL;
    m_unk_150 = NULL;
    m_unk_154 = NULL;
    m_unk_158 = NULL;
}

void CPlaneSceneNode::setBoundingBox(const glitch::core::aabbox3df &value)
{
    m_boundingBox.MinEdge.X = value.MinEdge.X;
    m_boundingBox.MinEdge.Y = value.MinEdge.Y;
    m_boundingBox.MinEdge.Z = value.MinEdge.Z;
    m_boundingBox.MaxEdge.X = value.MaxEdge.X;
    m_boundingBox.MaxEdge.Y = value.MaxEdge.Y;
    m_boundingBox.MaxEdge.Z = value.MaxEdge.Z;
}
