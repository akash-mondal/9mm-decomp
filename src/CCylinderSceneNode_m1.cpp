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
    verts[0].color = *reinterpret_cast<unsigned int *>(m_unk_118.c);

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
        verts[idx].color = *reinterpret_cast<unsigned int *>(m_unk_118.c);
    }

    glitch::core::vector3df bottomCenter;
    bottomCenter.X = 0.0f;
    bottomCenter.Y = 0.0f;
    bottomCenter.Z = 0.0f;

    verts[idx].x = 0.0f;
    verts[idx].y = 0.0f;
    verts[idx].z = 0.0f;
    verts[idx].color = *reinterpret_cast<unsigned int *>(m_unk_11C.c);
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
        verts[idx].color = *reinterpret_cast<unsigned int *>(m_unk_11C.c);
    }

    for (int i = 0; i < m_unk_140; ++i) {
        int nextTop = (i == m_unk_140 - 1) ? 1 : (i + 2);
        int curBot = m_unk_140 + 2 + i;
        int nextBot = (i == m_unk_140 - 1) ? (m_unk_140 + 2) : (m_unk_140 + 3 + i);

        verts[idx].x = verts[i + 1].x;
        verts[idx].y = verts[i + 1].y;
        verts[idx].z = verts[i + 1].z;
        verts[idx].color = *reinterpret_cast<unsigned int *>((i & 1) ? m_unk_124.c : m_unk_120.c);
        ++idx;

        verts[idx].x = verts[nextTop].x;
        verts[idx].y = verts[nextTop].y;
        verts[idx].z = verts[nextTop].z;
        verts[idx].color = *reinterpret_cast<unsigned int *>((i & 1) ? m_unk_124.c : m_unk_120.c);
        ++idx;

        verts[idx].x = verts[nextBot].x;
        verts[idx].y = verts[nextBot].y;
        verts[idx].z = verts[nextBot].z;
        verts[idx].color = *reinterpret_cast<unsigned int *>((i & 1) ? m_unk_124.c : m_unk_120.c);
        ++idx;

        verts[idx].x = verts[curBot].x;
        verts[idx].y = verts[curBot].y;
        verts[idx].z = verts[curBot].z;
        verts[idx].color = *reinterpret_cast<unsigned int *>((i & 1) ? m_unk_124.c : m_unk_120.c);
        ++idx;
    }

    mapBuf.reset(boost::intrusive_ptr<glitch::video::IBuffer>(NULL),
                 static_cast<glitch::video::E_BUFFER_MAP_ACCESS>(4));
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

    m_unk_118.c[3] = 0xff;
    m_unk_118.c[2] = 0xff;
    m_unk_118.c[1] = 0;
    m_unk_118.c[0] = 0;

    m_unk_11C.c[3] = 0xff;
    m_unk_11C.c[2] = 0xff;
    m_unk_11C.c[1] = 0;
    m_unk_11C.c[0] = 0;

    m_unk_120.c[3] = 0xff;
    m_unk_120.c[2] = 0xff;
    m_unk_120.c[1] = 0;
    m_unk_120.c[0] = 0xff;

    m_unk_124.c[3] = 0xff;
    m_unk_124.c[2] = 0xff;
    m_unk_124.c[1] = 0xff;
    m_unk_124.c[0] = 0;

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
