#include "game/CFpsParticleBoxEmitter.h"
#include "game/CFpsParticleSystemSceneNode.h"
#include "game/CParticleArray.h"
#include "glitch/scene/CSceneManager.h"
#include "glitch/video/CMaterial.h"
#include "glitch/video/CMaterialRendererManager.h"
#include "glitch/video/CVertexStreams.h"
#include "glitch/video/IBuffer.h"
#include "glitch/video/IVideoDriver.h"
#include "glitch/video/SVertexStreamData.h"
#include "glitch/video/detail/SMapBufferBase.h"

CFpsParticleSystemSceneNode::CFpsParticleSystemSceneNode(
    bool withDefaultEmitter, int id,
    const glitch::core::vector3df &position,
    const glitch::core::vector3df &rotation,
    const glitch::core::vector3df &scale)
    : IFpsParticleSystemSceneNode(id, position, rotation, scale),
      m_emitter(NULL),
      m_unk_130(0),
      m_unk_134(0xffff),
      m_directionalRotation(true),
      m_projectDirection(false),
      m_sysMinLifeTime(-1),
      m_sysMaxLifeTime(-1),
      m_restartTimeMin(-1),
      m_restartTimeMax(-1),
      m_startDelay(0),
      m_billboardType(static_cast<E_FPS_PARTICLE_BILLBOARD_TYPE>(0)),
      m_particlesAreGlobal(true),
      m_transparency(1.0f),
      m_unk_1B8(glitch::core::CMatrix4<float>::E_CONSTRUCTOR_2),
      m_unk_1FC(0),
      m_unk_200(0)
{
    m_boundingBox.MinEdge.X = -1.0f;
    m_boundingBox.MinEdge.Y = -1.0f;
    m_boundingBox.MinEdge.Z = -1.0f;
    m_boundingBox.MaxEdge.X = 1.0f;
    m_boundingBox.MaxEdge.Y = 1.0f;
    m_boundingBox.MaxEdge.Z = 1.0f;
    m_automaticCulling = static_cast<glitch::scene::E_CULLING_TYPE>(2);
    if (withDefaultEmitter) {
        glitch::core::aabbox3df box;
        box.MinEdge.X = -10.0f;
        box.MinEdge.Y = 0.0f;
        box.MinEdge.Z = -10.0f;
        box.MaxEdge.X = 5.0f;
        box.MaxEdge.Y = 30.0f;
        box.MaxEdge.Z = 10.0f;
        glitch::core::vector3df direction(0.0f, 0.03f, 0.0f);
        glitch::video::SColor minColor = { { 0, 0, 0, 255 } };
        glitch::video::SColor maxColor = { { 255, 255, 255, 255 } };
        CFpsParticleBoxEmitter *em = createBoxEmitter(
            box, direction, 0, 5, 10, 5.0f, 5.0f, 0,
            minColor, maxColor, 2000, 4000, 0, 0, 0, 0, 0);
        setEmitter(em);
        em->drop();
    }
    SetRandomLifeTime();
    m_unk_174 = false;
    m_uvMapping = 0.0f;
    m_unk_13C = 0.0f;
    m_unk_140 = 1.0f;
    m_unk_144 = 1.0f;
}

void CFpsParticleSystemSceneNode::reallocateBuffers(bool forceGrow, bool rebuildUVs)
{
    if (forceGrow) {
        m_unk_188 += 0x40;
    } else if (m_particleArray.size() > static_cast<unsigned int>(m_unk_188)) {
        while (m_particleArray.size() > static_cast<unsigned int>(m_unk_188)) {
            m_unk_188 += 0x40;
        }
    } else if (!rebuildUVs) {
        return;
    }

    unsigned int oldVertCount = m_vertexStreams->m_data;

    glitch::video::detail::SMapBufferBase<glitch::video::E_BUFFER_MAP_ACCESS,
        static_cast<glitch::video::E_BUFFER_MAP_ACCESS>(4)> oldVertMap(
        m_unk_17C, static_cast<glitch::video::E_BUFFER_MAP_ACCESS>(4));

    void *newVerts = operator new[](static_cast<unsigned long>(m_unk_188 * 0x60));
    std::memcpy(newVerts, reinterpret_cast<const void *>(oldVertMap.m_vertex), oldVertCount * 0x18);

    oldVertMap.reset(boost::intrusive_ptr<glitch::video::IBuffer>(NULL),
                     static_cast<glitch::video::E_BUFFER_MAP_ACCESS>(4));

    m_vertexStreams->m_data = static_cast<unsigned int>(m_unk_188 << 2);
    m_unk_17C->reset(static_cast<unsigned int>(m_unk_188 * 0x60), newVerts, true);

    glitch::video::detail::SMapBufferBase<glitch::video::E_BUFFER_MAP_ACCESS,
        static_cast<glitch::video::E_BUFFER_MAP_ACCESS>(4)> newVertMap(
        m_unk_17C, static_cast<glitch::video::E_BUFFER_MAP_ACCESS>(4));

    unsigned int uvStart = rebuildUVs ? 0u : oldVertCount;
    struct ParticleVertex {
        float x;
        float y;
        float z;
        unsigned int color;
        float u;
        float v;
    };
    ParticleVertex *verts = reinterpret_cast<ParticleVertex *>(newVertMap.m_vertex);
    unsigned int totalVerts = static_cast<unsigned int>(m_unk_188 << 2);
    for (unsigned int i = uvStart; i < totalVerts; i += 4) {
        verts[i + 0].u = m_uvMapping;
        verts[i + 0].v = m_unk_144;
        verts[i + 1].u = m_uvMapping;
        verts[i + 1].v = m_unk_13C;
        verts[i + 2].u = m_unk_140;
        verts[i + 2].v = m_unk_13C;
        verts[i + 3].u = m_unk_140;
        verts[i + 3].v = m_unk_144;
    }

    unsigned int oldIdxCount = m_unk_184->m_unk_C >> 1;

    glitch::video::detail::SMapBufferBase<glitch::video::E_BUFFER_MAP_ACCESS,
        static_cast<glitch::video::E_BUFFER_MAP_ACCESS>(4)> oldIdxMap(
        m_unk_184, static_cast<glitch::video::E_BUFFER_MAP_ACCESS>(4));

    void *newIndices = operator new[](static_cast<unsigned long>(m_unk_188 * 0xc));
    std::memcpy(newIndices, reinterpret_cast<const void *>(oldIdxMap.m_vertex), oldIdxCount * 2);

    oldIdxMap.reset(boost::intrusive_ptr<glitch::video::IBuffer>(NULL),
                    static_cast<glitch::video::E_BUFFER_MAP_ACCESS>(4));

    m_unk_184->reset(static_cast<unsigned int>(m_unk_188 * 0xc), newIndices, true);

    glitch::video::detail::SMapBufferBase<glitch::video::E_BUFFER_MAP_ACCESS,
        static_cast<glitch::video::E_BUFFER_MAP_ACCESS>(4)> newIdxMap(
        m_unk_184, static_cast<glitch::video::E_BUFFER_MAP_ACCESS>(4));

    unsigned short *indices = reinterpret_cast<unsigned short *>(newIdxMap.m_vertex);
    unsigned int totalIdx = static_cast<unsigned int>(m_unk_188 * 6);
    unsigned int baseVert = oldVertCount;
    for (unsigned int i = oldIdxCount; i < totalIdx; i += 6, baseVert += 4) {
        unsigned short base = static_cast<unsigned short>(baseVert);
        indices[i + 0] = base;
        indices[i + 1] = static_cast<unsigned short>(base + 2);
        indices[i + 2] = static_cast<unsigned short>(base + 1);
        indices[i + 3] = base;
        indices[i + 4] = static_cast<unsigned short>(base + 3);
        indices[i + 5] = static_cast<unsigned short>(base + 2);
    }

    newIdxMap.reset(boost::intrusive_ptr<glitch::video::IBuffer>(NULL),
                    static_cast<glitch::video::E_BUFFER_MAP_ACCESS>(4));
    newVertMap.reset(boost::intrusive_ptr<glitch::video::IBuffer>(NULL),
                     static_cast<glitch::video::E_BUFFER_MAP_ACCESS>(4));
}

void CFpsParticleSystemSceneNode::Init()
{
    boost::intrusive_ptr<glitch::video::CMaterial> mat =
        m_sceneManager->m_unk_14->m_unk_B4->createMaterialInstance(
            static_cast<glitch::video::E_MATERIAL_TYPE>(6));
    m_material = mat;

    m_vertexStreams = glitch::video::CVertexStreams::allocate(1, 0x40000);
    m_unk_17C = m_sceneManager->m_unk_14->createBuffer(
        static_cast<glitch::video::E_BUFFER_TYPE>(0),
        static_cast<glitch::video::E_BUFFER_USAGE>(1),
        0, NULL, true);

    glitch::video::SVertexStreamData posStream;
    posStream.m_referenceCounted = m_unk_17C;
    posStream.m_buffer = 0;
    posStream.m_unk_8 = static_cast<glitch::video::E_VERTEX_ATTRIBUTE_VALUE_TYPE>(6);
    posStream.m_unk_C = 3;
    posStream.m_unk_E = 0x18;
    m_vertexStreams->setStream(&m_vertexStreams->m_unk_14, posStream, false);

    glitch::video::SVertexStreamData colStream;
    colStream.m_referenceCounted = m_unk_17C;
    colStream.m_buffer = 0xc;
    colStream.m_unk_8 = static_cast<glitch::video::E_VERTEX_ATTRIBUTE_VALUE_TYPE>(1);
    colStream.m_unk_C = 4;
    colStream.m_unk_E = 0x18;
    m_vertexStreams->setStream(&m_vertexStreams->m_unk_34, colStream, false);

    glitch::video::SVertexStreamData uvStream;
    uvStream.m_referenceCounted = m_unk_17C;
    uvStream.m_buffer = 0x10;
    uvStream.m_unk_8 = static_cast<glitch::video::E_VERTEX_ATTRIBUTE_VALUE_TYPE>(6);
    uvStream.m_unk_C = 2;
    uvStream.m_unk_E = 0x18;
    m_vertexStreams->setStream(&m_vertexStreams->m_unk_24, uvStream, false);

    m_unk_184 = m_sceneManager->m_unk_14->createBuffer(
        static_cast<glitch::video::E_BUFFER_TYPE>(1),
        static_cast<glitch::video::E_BUFFER_USAGE>(1),
        0, NULL, true);

    m_unk_188 = 0;
    reallocateBuffers(true, false);
}
