#include "game/CPlaneSceneNode.h"
#include "glitch/scene/CSceneManager.h"
#include "glitch/video/CMaterial.h"
#include "glitch/video/CMaterialRendererManager.h"
#include "glitch/video/CMaterialVertexAttributeMap.h"
#include "glitch/video/CPrimitiveStream.h"
#include "glitch/video/CVertexStreams.h"
#include "glitch/video/IBuffer.h"
#include "glitch/video/IVideoDriver.h"
#include "glitch/video/SVertexStreamData.h"
#include "glitch/video/detail/SMapBufferBase.h"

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

void CPlaneSceneNode::GenerateBoxVertices()
{
    float halfWidth = m_unk_118.X * 0.5f;
    float halfHeight = m_unk_118.Y * 0.5f;

    MapBufferWrite vertexMap(m_unk_14C, kMapWrite);
    PlaneVertex *vertices = reinterpret_cast<PlaneVertex *>(vertexMap.m_vertex);

    vertices[0].y = -halfHeight;
    vertices[0].x = -halfWidth;
    vertices[0].z = 0.0f;
    vertices[0].color = *reinterpret_cast<unsigned int *>(m_gameObject.c);

    vertices[1].x = halfWidth;
    vertices[1].y = -halfHeight;
    vertices[1].z = 0.0f;
    vertices[1].color = *reinterpret_cast<unsigned int *>(m_gameObject.c);

    vertices[2].x = halfWidth;
    vertices[2].y = halfHeight;
    vertices[2].z = 0.0f;
    vertices[2].color = *reinterpret_cast<unsigned int *>(m_gameObject.c);

    vertices[3].x = -halfWidth;
    vertices[3].y = halfHeight;
    vertices[3].z = 0.0f;
    vertices[3].color = *reinterpret_cast<unsigned int *>(m_gameObject.c);

    vertexMap.reset(boost::intrusive_ptr<glitch::video::IBuffer>(), kMapWrite);
    m_unk_14C.get()->bind(true);
    m_unk_148.get()->updateStates(false);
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

