#include "game/CCylinderSceneNode.h"
#include "glitch/scene/CSceneManager.h"
#include "glitch/video/CMaterial.h"
#include "glitch/video/CMaterialRendererManager.h"
#include "glitch/video/CPrimitiveStream.h"
#include "glitch/video/CVertexStreams.h"
#include "glitch/video/IBuffer.h"
#include "glitch/video/IVideoDriver.h"
#include "glitch/video/SVertexStreamData.h"
#include "glitch/video/detail/SMapBufferBase.h"
#include "game/CLevel.h"
#include "glitch/core/vector3d.h"
#include "functions.h"
#include "globals.h"



const glitch::core::aabbox3df &CCylinderSceneNode::getBoundingBox() const
{
    return m_boundingBox;
}

glitch::scene::E_SCENE_NODE_TYPE CCylinderSceneNode::getType() const
{
    return static_cast<glitch::scene::E_SCENE_NODE_TYPE>(0x7963766e);
}

void CCylinderSceneNode::Init()
{
    boost::intrusive_ptr<glitch::video::CMaterial> mat0 =
        m_sceneManager->m_unk_14->m_unk_B4->getMaterialInstance(
            static_cast<glitch::video::E_MATERIAL_TYPE>(0), true);
    m_unk_160 = mat0;

    boost::intrusive_ptr<glitch::video::CMaterial> mat1 =
        m_sceneManager->m_unk_14->m_unk_B4->getMaterialInstance(
            static_cast<glitch::video::E_MATERIAL_TYPE>(1), true);
    m_unk_164 = mat1;

    m_automaticCulling = static_cast<glitch::scene::E_CULLING_TYPE>(2);

    m_unk_168 = glitch::video::CVertexStreams::allocate(0, 0x40000);
    m_unk_16C = m_sceneManager->m_unk_14->createBuffer(
        static_cast<glitch::video::E_BUFFER_TYPE>(0),
        static_cast<glitch::video::E_BUFFER_USAGE>(4),
        0, NULL, true);

    glitch::video::SVertexStreamData posStream;
    posStream.m_referenceCounted = m_unk_16C;
    posStream.m_buffer = 0;
    posStream.m_unk_8 = static_cast<glitch::video::E_VERTEX_ATTRIBUTE_VALUE_TYPE>(6);
    posStream.m_unk_C = 3;
    posStream.m_unk_E = 0x10;
    m_unk_168->setStream(&m_unk_168->m_unk_14, posStream, false);

    glitch::video::SVertexStreamData colStream;
    colStream.m_referenceCounted = m_unk_16C;
    colStream.m_buffer = 0xc;
    colStream.m_unk_8 = static_cast<glitch::video::E_VERTEX_ATTRIBUTE_VALUE_TYPE>(1);
    colStream.m_unk_C = 4;
    colStream.m_unk_E = 0x10;
    m_unk_168->setStream(&m_unk_168->m_unk_24, colStream, false);

    m_unk_170 = m_sceneManager->m_unk_14->createBuffer(
        static_cast<glitch::video::E_BUFFER_TYPE>(1),
        static_cast<glitch::video::E_BUFFER_USAGE>(4),
        0, NULL, true);
    m_unk_174 = m_sceneManager->m_unk_14->createBuffer(
        static_cast<glitch::video::E_BUFFER_TYPE>(1),
        static_cast<glitch::video::E_BUFFER_USAGE>(4),
        0, NULL, true);

    m_unk_118.Alpha = 0xff;
    m_unk_118.Blue = 0xff;
    m_unk_118.Green = 0;
    m_unk_118.Red = 0;

    m_unk_11C.Alpha = 0xff;
    m_unk_11C.Blue = 0xff;
    m_unk_11C.Green = 0;
    m_unk_11C.Red = 0;

    m_unk_120.Alpha = 0xff;
    m_unk_120.Blue = 0xff;
    m_unk_120.Green = 0;
    m_unk_120.Red = 0xff;

    m_unk_124.Alpha = 0xff;
    m_unk_124.Blue = 0xff;
    m_unk_124.Green = 0xff;
    m_unk_124.Red = 0;

    m_unk_128 = 1;
    m_unk_12C = 1;
    m_unk_130 = 1;
    m_unk_134 = false;
    m_unk_138 = 50.0f;
    m_unk_13C = 100.0f;
    m_unk_140 = 8;
    m_unk_144 = 8;

    GenerateCylinderVertices();
    GenerateCylinderIndices();
    UpdateVertexBuffer();
}

void CCylinderSceneNode::ChangeTopColor(const glitch::video::SColor &color)
{
    m_unk_118 = color;
    GenerateCylinderVertices();
    GenerateCylinderIndices();
    UpdateVertexBuffer();
}

void CCylinderSceneNode::ChangeBottomColor(const glitch::video::SColor &color)
{
    m_unk_11C = color;
    GenerateCylinderVertices();
    GenerateCylinderIndices();
    UpdateVertexBuffer();
}

void CCylinderSceneNode::ChangeEvenFacesColor(const glitch::video::SColor &color)
{
    m_unk_120 = color;
    GenerateCylinderVertices();
    GenerateCylinderIndices();
    UpdateVertexBuffer();
}

void CCylinderSceneNode::ChangeOddFacesColor(const glitch::video::SColor &color)
{
    m_unk_124 = color;
    GenerateCylinderVertices();
    GenerateCylinderIndices();
    UpdateVertexBuffer();
}

void CCylinderSceneNode::ChangeRadius(float radius)
{
    m_unk_138 = radius;
    GenerateCylinderVertices();
    UpdateVertexBuffer();
}

void CCylinderSceneNode::ChangeHeight(float height)
{
    m_unk_13C = height;
    GenerateCylinderVertices();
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

void CCylinderSceneNode::GenerateCylinderVertices()
{
    int vertexCount = m_unk_140 * 6 + 2;
    m_unk_178 = vertexCount;
    if (vertexCount <= 0) {
        return;
    }

    if (m_unk_184 == -1) {
        m_unk_168->m_data = static_cast<unsigned int>(vertexCount);
        void *mem = operator new[](static_cast<unsigned long>(m_unk_178 * 16));
        m_unk_16C->reset(static_cast<unsigned int>(m_unk_178 * 16), mem, true);
        m_unk_184 = m_unk_178;
    }

    glitch::video::detail::SMapBufferBase<glitch::video::E_BUFFER_MAP_ACCESS,
        static_cast<glitch::video::E_BUFFER_MAP_ACCESS>(4)> mapBuf(
        m_unk_16C, static_cast<glitch::video::E_BUFFER_MAP_ACCESS>(4));

    struct CylinderVertex {
        float x;
        float y;
        float z;
        unsigned int color;
    };

    CylinderVertex *verts = reinterpret_cast<CylinderVertex *>(mapBuf.m_vertex);

    float radius = m_unk_138;
    float height = m_unk_13C;

    glitch::core::vector3df topCenter;
    topCenter.X = 0.0f;
    topCenter.Y = 0.0f;
    topCenter.Z = height;

    verts[0].x = 0.0f;
    verts[0].y = 0.0f;
    verts[0].z = height;
    verts[0].color = m_unk_118.raw();

    int idx = 1;
    for (int i = 0; i < m_unk_140; ++i, ++idx) {
        glitch::core::vector3df pt;
        pt.X = radius;
        pt.Y = 0.0f;
        pt.Z = height;
        pt.rotateXYBy(static_cast<double>((static_cast<float>(i) * 360.0f) / static_cast<float>(m_unk_140)), topCenter);
        verts[idx].x = pt.X;
        verts[idx].y = pt.Y;
        verts[idx].z = pt.Z;
        verts[idx].color = m_unk_118.raw();
    }

    glitch::core::vector3df bottomCenter;
    bottomCenter.X = 0.0f;
    bottomCenter.Y = 0.0f;
    bottomCenter.Z = 0.0f;

    verts[idx].x = 0.0f;
    verts[idx].y = 0.0f;
    verts[idx].z = 0.0f;
    verts[idx].color = m_unk_11C.raw();
    ++idx;

    for (int i = 0; i < m_unk_140; ++i, ++idx) {
        glitch::core::vector3df pt;
        pt.X = radius;
        pt.Y = 0.0f;
        pt.Z = 0.0f;
        pt.rotateXYBy(static_cast<double>((static_cast<float>(i) * 360.0f) / static_cast<float>(m_unk_140)), bottomCenter);
        verts[idx].x = pt.X;
        verts[idx].y = pt.Y;
        verts[idx].z = pt.Z;
        verts[idx].color = m_unk_11C.raw();
    }

    for (int i = 0; i < m_unk_140; ++i) {
        int nextTop = (i == m_unk_140 - 1) ? 1 : (i + 2);
        int curBot = m_unk_140 + 2 + i;
        int nextBot = (i == m_unk_140 - 1) ? (m_unk_140 + 2) : (m_unk_140 + 3 + i);

        verts[idx].x = verts[i + 1].x;
        verts[idx].y = verts[i + 1].y;
        verts[idx].z = verts[i + 1].z;
        verts[idx].color = ((i & 1) ? m_unk_124 : m_unk_120).raw();
        ++idx;

        verts[idx].x = verts[nextTop].x;
        verts[idx].y = verts[nextTop].y;
        verts[idx].z = verts[nextTop].z;
        verts[idx].color = ((i & 1) ? m_unk_124 : m_unk_120).raw();
        ++idx;

        verts[idx].x = verts[nextBot].x;
        verts[idx].y = verts[nextBot].y;
        verts[idx].z = verts[nextBot].z;
        verts[idx].color = ((i & 1) ? m_unk_124 : m_unk_120).raw();
        ++idx;

        verts[idx].x = verts[curBot].x;
        verts[idx].y = verts[curBot].y;
        verts[idx].z = verts[curBot].z;
        verts[idx].color = ((i & 1) ? m_unk_124 : m_unk_120).raw();
        ++idx;
    }

    mapBuf.reset(boost::intrusive_ptr<glitch::video::IBuffer>(NULL),
                 static_cast<glitch::video::E_BUFFER_MAP_ACCESS>(4));
}

void CCylinderSceneNode::SetTopFaceType(int faceType)
{
    m_unk_128 = faceType;
    GenerateCylinderIndices();
    UpdateVertexBuffer();
}

void CCylinderSceneNode::SetBottomFaceType(int faceType)
{
    m_unk_12C = faceType;
    GenerateCylinderIndices();
    UpdateVertexBuffer();
}

void CCylinderSceneNode::SetSectorsFaceType(int faceType)
{
    m_unk_130 = faceType;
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

void CCylinderSceneNode::EnableClosed(bool closed)
{
    m_unk_134 = closed;
    GenerateCylinderIndices();
    UpdateVertexBuffer();
}

void CCylinderSceneNode::render(void *renderPass)
{
    unsigned int pass = reinterpret_cast<unsigned int>(renderPass);
    glitch::video::IVideoDriver *driver = m_sceneManager->m_unk_14;
    if (!driver) {
        return;
    }

    driver->setTransform(static_cast<glitch::video::E_TRANSFORMATION_STATE>(1), getAbsoluteTransformation());

    if (pass <= 1 && m_unk_17C > 0) {
        boost::intrusive_ptr<glitch::video::CMaterial> mat = getMaterial(0);
        driver->setMaterial(mat, NULL);

        glitch::video::CPrimitiveStream prim;
        prim.m_buffer = m_unk_170.get();
        if (prim.m_buffer) {
            prim.m_buffer->grab();
        }
        prim.m_unk_4 = 0;
        prim.m_unk_8 = static_cast<unsigned long>(m_unk_17C);
        prim.m_unk_C = 0;
        prim.m_unk_10 = static_cast<unsigned long>(m_unk_178);
        prim.m_unk_14 = 1;
        prim.m_unk_16 = 6;

        boost::intrusive_ptr<const glitch::video::CVertexStreams> streams(m_unk_168);
        driver->draw(streams, prim, NULL);

        if (prim.m_buffer) {
            prim.m_buffer->drop();
        }
    }

    if ((pass == 0 || pass == 2) && m_unk_180 > 0) {
        boost::intrusive_ptr<glitch::video::CMaterial> mat = getMaterial(1);
        driver->setMaterial(mat, NULL);

        glitch::video::CPrimitiveStream prim;
        prim.m_buffer = m_unk_174.get();
        if (prim.m_buffer) {
            prim.m_buffer->grab();
        }
        prim.m_unk_4 = 0;
        prim.m_unk_8 = static_cast<unsigned long>(m_unk_180);
        prim.m_unk_C = 0;
        prim.m_unk_10 = static_cast<unsigned long>(m_unk_178);
        prim.m_unk_14 = 1;
        prim.m_unk_16 = 6;

        boost::intrusive_ptr<const glitch::video::CVertexStreams> streams(m_unk_168);
        driver->draw(streams, prim, NULL);

        if (prim.m_buffer) {
            prim.m_buffer->drop();
        }
    }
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

boost::intrusive_ptr<glitch::video::CMaterial> CCylinderSceneNode::getMaterial(unsigned int materialIndex) const
{
    if (materialIndex == 0)
        return m_unk_160;
    return m_unk_164;
}

int CCylinderSceneNode::getMaterialCount()
{
    return 2;
}

void CCylinderSceneNode::UpdateVertexBuffer()
{
    glitch::core::aabbox3df boundingBox;
    const float radius = m_unk_138;
    const float negativeRadius = -radius;
    boundingBox.MinEdge = glitch::core::vector3df(negativeRadius, negativeRadius, -0.0f);
    boundingBox.MaxEdge = glitch::core::vector3df(radius, radius, m_unk_13C);
    setBoundingBox(boundingBox);
}

void CCylinderSceneNode::setBoundingBox(const glitch::core::aabbox3df &value)
{
    m_boundingBox.MinEdge.X = value.MinEdge.X;
    m_boundingBox.MinEdge.Y = value.MinEdge.Y;
    m_boundingBox.MinEdge.Z = value.MinEdge.Z;
    m_boundingBox.MaxEdge.X = value.MaxEdge.X;
    m_boundingBox.MaxEdge.Y = value.MaxEdge.Y;
    m_boundingBox.MaxEdge.Z = value.MaxEdge.Z;
}
