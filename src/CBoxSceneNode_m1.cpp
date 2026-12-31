#include "game/CBoxSceneNode.h"
#include "game/CLevel.h"
#include "glitch/core/aabbox3d.h"
#include "glitch/scene/CSceneManager.h"
#include "glitch/video/CMaterial.h"
#include "glitch/video/CMaterialRendererManager.h"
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

struct BoxVertex {
    BoxVertex(float px, float py, float pz, unsigned int c) : x(px), y(py), z(pz), color(c) {}

    float x;
    float y;
    float z;
    unsigned int color;
};

static void WriteFaceIndices(unsigned short *&out, int &count, unsigned short base, int faceType)
{
    if (faceType <= 0) {
        return;
    }

    if (faceType == 2 || faceType == 3) {
        out[count + 0] = base;
        out[count + 1] = base + 2;
        out[count + 2] = base + 1;
        out[count + 3] = base + 2;
        out[count + 4] = base;
        out[count + 5] = base + 3;
        count += 6;
    }

    if (faceType == 1 || faceType == 3) {
        out[count + 0] = base;
        out[count + 1] = base + 1;
        out[count + 2] = base + 2;
        out[count + 3] = base + 2;
        out[count + 4] = base + 3;
        out[count + 5] = base;
        count += 6;
    }
}

void CBoxSceneNode::setBoundingBox(const glitch::core::aabbox3df &value)
{
    glitch::core::aabbox3df &box = m_boundingBox;
    box.MinEdge.X = value.MinEdge.X;
    box.MinEdge.Y = value.MinEdge.Y;
    box.MinEdge.Z = value.MinEdge.Z;
    box.MaxEdge.X = value.MaxEdge.X;
    box.MaxEdge.Y = value.MaxEdge.Y;
    box.MaxEdge.Z = value.MaxEdge.Z;
}

CBoxSceneNode::~CBoxSceneNode()
{
    m_unk_16C = NULL;
    m_unk_170 = NULL;
    m_unk_174 = NULL;
    m_unk_178 = NULL;
    m_unk_17C = NULL;
    m_unk_180 = NULL;
}

void CBoxSceneNode::Init(bool isTrigger)
{
    m_unk_18C = isTrigger;

    boost::intrusive_ptr<glitch::video::CMaterial> mat0 =
        m_sceneManager->m_unk_14->m_unk_B4->getMaterialInstance(
            static_cast<glitch::video::E_MATERIAL_TYPE>(0), true);
    m_unk_16C = mat0;

    boost::intrusive_ptr<glitch::video::CMaterial> mat1 =
        m_sceneManager->m_unk_14->m_unk_B4->getMaterialInstance(
            static_cast<glitch::video::E_MATERIAL_TYPE>(1), true);
    m_unk_170 = mat1;

    m_unk_174 = glitch::video::CVertexStreams::allocate(0, 0x40000);
    m_unk_178 = m_sceneManager->m_unk_14->createBuffer(
        static_cast<glitch::video::E_BUFFER_TYPE>(0),
        static_cast<glitch::video::E_BUFFER_USAGE>(4),
        0, NULL, true);

    m_unk_174->setStream(&m_unk_174->getStreams()[0],
        glitch::video::SVertexStreamData(m_unk_178, 0, static_cast<glitch::video::E_VERTEX_ATTRIBUTE_VALUE_TYPE>(6), 3, 0x10), false);

    m_unk_174->setStream(&m_unk_174->getStreams()[1],
        glitch::video::SVertexStreamData(m_unk_178, 0xc, static_cast<glitch::video::E_VERTEX_ATTRIBUTE_VALUE_TYPE>(1), 4, 0x10), false);

    m_unk_174->m_data = 24;
    m_unk_178->reset(0x180, new char[0x180], true);

    glitch::video::IVideoDriver *driver = m_sceneManager->m_unk_14;
    m_unk_17C = driver->createBuffer(
        static_cast<glitch::video::E_BUFFER_TYPE>(1),
        static_cast<glitch::video::E_BUFFER_USAGE>(4),
        0x90, new char[0x90], true);

    glitch::video::IVideoDriver *driver2 = m_sceneManager->m_unk_14;
    m_unk_180 = driver2->createBuffer(
        static_cast<glitch::video::E_BUFFER_TYPE>(1),
        static_cast<glitch::video::E_BUFFER_USAGE>(4),
        0x90, new char[0x90], true);

    m_automaticCulling = static_cast<glitch::scene::E_CULLING_TYPE>(2);
    m_unk_118 = glitch::core::vector3df(50.0f, 50.0f, 50.0f);

    for (int i = 0; i < 6; ++i) {
        glitch::video::SColor &color = m_unk_124[i];
        if (i < 2) {
            color.setAlpha(0xff);
            color.setBlue(0);
            color.setGreen(0xff);
            color.setRed(0xff);
        } else if (i & 1) {
            color.setAlpha(0xff);
            color.setBlue(0xff);
            color.setGreen(0);
            color.setRed(0);
        } else {
            color.setAlpha(0xff);
            color.setBlue(0);
            color.setGreen(0);
            color.setRed(0xff);
        }
        m_unk_13C[i] = 1;
    }

    GenerateBoxVertices();
    GenerateBoxIndices();
    UpdateVertexBuffer();
}

void CBoxSceneNode::GenerateBoxVertices()
{
    float halfX = m_unk_118.X * 0.5f;
    float halfY = m_unk_118.Y * 0.5f;
    float height = m_unk_118.Z;

    MapBufferWrite vertexMap(m_unk_178, kMapWrite);
    BoxVertex *verts = reinterpret_cast<BoxVertex *>(vertexMap.m_vertex);

    float minX = -halfX;
    float minY = -halfY;
    const unsigned int *colors = reinterpret_cast<const unsigned int *>(m_unk_124);

    // Top face (+Z)
    verts[0] = BoxVertex(minX, minY, height, colors[0]);
    verts[1] = BoxVertex(halfX, minY, height, colors[0]);
    verts[2] = BoxVertex(halfX, halfY, height, colors[0]);
    verts[3] = BoxVertex(minX, halfY, height, colors[0]);

    // Bottom face (Z = 0)
    verts[4] = BoxVertex(minX, minY, 0.0f, colors[1]);
    verts[5] = BoxVertex(minX, halfY, 0.0f, colors[1]);
    verts[6] = BoxVertex(halfX, halfY, 0.0f, colors[1]);
    verts[7] = BoxVertex(halfX, minY, 0.0f, colors[1]);

    // -X face
    verts[8] = BoxVertex(minX, minY, 0.0f, colors[2]);
    verts[9] = BoxVertex(minX, minY, height, colors[2]);
    verts[10] = BoxVertex(minX, halfY, height, colors[2]);
    verts[11] = BoxVertex(minX, halfY, 0.0f, colors[2]);

    // +Y face
    verts[12] = BoxVertex(minX, halfY, 0.0f, colors[3]);
    verts[13] = BoxVertex(minX, halfY, height, colors[3]);
    verts[14] = BoxVertex(halfX, halfY, height, colors[3]);
    verts[15] = BoxVertex(halfX, halfY, 0.0f, colors[3]);

    // +X face
    verts[16] = BoxVertex(halfX, minY, 0.0f, colors[4]);
    verts[17] = BoxVertex(halfX, halfY, 0.0f, colors[4]);
    verts[18] = BoxVertex(halfX, halfY, height, colors[4]);
    verts[19] = BoxVertex(halfX, minY, height, colors[4]);

    // -Y face
    verts[20] = BoxVertex(minX, minY, 0.0f, colors[5]);
    verts[21] = BoxVertex(halfX, minY, 0.0f, colors[5]);
    verts[22] = BoxVertex(halfX, minY, height, colors[5]);
    verts[23] = BoxVertex(minX, minY, height, colors[5]);

    vertexMap.reset(boost::intrusive_ptr<glitch::video::IBuffer>(), kMapWrite);
}

void CBoxSceneNode::GenerateBoxIndices()
{
    m_unk_184 = 0;
    m_unk_188 = 0;

    MapBufferWrite opaqueMap(m_unk_17C, kMapWrite);
    unsigned short *opaqueIndices = reinterpret_cast<unsigned short *>(opaqueMap.m_vertex);

    MapBufferWrite alphaMap(m_unk_180, kMapWrite);
    unsigned short *alphaIndices = reinterpret_cast<unsigned short *>(alphaMap.m_vertex);

    for (int face = 0; face < 6; ++face) {
        unsigned char alpha = static_cast<unsigned char>(m_unk_124[face].getAlpha());
        int &count = (alpha == 0xff) ? m_unk_184 : m_unk_188;
        unsigned short *indices = (alpha == 0xff) ? opaqueIndices : alphaIndices;
        WriteFaceIndices(indices, count, static_cast<unsigned short>(face * 4), m_unk_13C[face]);
    }

    opaqueMap.reset(boost::intrusive_ptr<glitch::video::IBuffer>(), kMapWrite);
    alphaMap.reset(boost::intrusive_ptr<glitch::video::IBuffer>(), kMapWrite);
}

void CBoxSceneNode::render(void *passPtr)
{
    glitch::video::IVideoDriver *driver = m_sceneManager->m_unk_14;
    if (!driver) {
        return;
    }
    if (m_unk_184 <= 0 && m_unk_188 <= 0) {
        return;
    }

    unsigned int pass = reinterpret_cast<unsigned int>(passPtr);
    driver->setTransform(
        static_cast<glitch::video::E_TRANSFORMATION_STATE>(1),
        getAbsoluteTransformation());

    if (pass <= 1) {
        driver->setMaterial(getMaterial(0), NULL);
        driver->draw(m_unk_174, glitch::video::CPrimitiveStream(m_unk_17C, 0, m_unk_184, 0, 24, 1, 6), NULL);
    }

    if (pass == 0 || pass == 2) {
        driver->setMaterial(getMaterial(1), NULL);
        driver->draw(m_unk_174, glitch::video::CPrimitiveStream(m_unk_180, 0, m_unk_188, 0, 24, 1, 6), NULL);
    }
}

bool CBoxSceneNode::onRegisterSceneNode()
{
    if ((CLevel::s_bDebugCol && !m_unk_18C) || (CLevel::s_bDebugTrigger && m_unk_18C)) {
        const glitch::scene::E_SCENE_NODE_RENDER_PASS pass =
            static_cast<glitch::scene::E_SCENE_NODE_RENDER_PASS>(3);

        if (m_unk_184 > 0) {
            m_sceneManager->registerNodeForRendering(
                this, getMaterial(0), reinterpret_cast<void *>(1), pass, NULL, 0x7fffffff);
        }
        if (m_unk_188 > 0) {
            m_sceneManager->registerNodeForRendering(
                this, getMaterial(1), reinterpret_cast<void *>(2), pass, NULL, 0x7fffffff);
        }

        return glitch::scene::ISceneNode::onRegisterSceneNode();
    }
    return false;
}

CBoxSceneNode::CBoxSceneNode(int type)
    : glitch::scene::ISceneNode(
          type,
          glitch::core::vector3df(0.0f, 0.0f, 0.0f),
          glitch::core::quaternion{0.0f, 0.0f, 0.0f, 1.0f},
          glitch::core::vector3df(1.0f, 1.0f, 1.0f)),
      m_unk_118(0.0f, 0.0f, 0.0f),
      m_boundingBox(-1.0f, -1.0f, -1.0f, 1.0f, 1.0f, 1.0f)
{
}

boost::intrusive_ptr<glitch::video::CMaterial> CBoxSceneNode::getMaterial(unsigned int materialIndex) const
{
    if (materialIndex == 0)
        return m_unk_16C;
    return m_unk_170;
}

void CBoxSceneNode::UpdateVertexBuffer()
{
    glitch::core::aabbox3df box;
    box.MinEdge.set(-m_unk_118.X * 0.5f, -m_unk_118.Y * 0.5f, 0.0f);
    box.MaxEdge.set(m_unk_118.X * 0.5f, m_unk_118.Y * 0.5f, m_unk_118.Z);
    setBoundingBox(box);
}
