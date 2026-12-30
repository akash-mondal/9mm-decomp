#include "game/IFpsParticleSystemSceneNode.h"
#include "game/CFpsParticleSystemSceneNode.h"
#include "glitch/core/rect.h"
#include "game/CFpsParticleBoxEmitter.h"
#include "game/CParticleArray.h"
#include "glitch/scene/CSceneManager.h"
#include "glitch/video/CMaterial.h"
#include "glitch/video/CMaterialRendererManager.h"
#include "glitch/video/CVertexStreams.h"
#include "glitch/video/IBuffer.h"
#include "glitch/video/IVideoDriver.h"
#include "glitch/video/SVertexStreamData.h"
#include "glitch/video/detail/SMapBufferBase.h"
#include "game/CFpsParticleAttractionAffector.h"
#include "game/CFpsParticleFadeOutAffector.h"
#include "game/CFpsParticleGravityAffector.h"
#include "game/CFpsParticleRotationAffector.h"
#include "glitch/os/Randomizer.h"
#include "game/CFpsParticleSizeAffector.h"
#include "game/CFpsParticleSpinAffector.h"
#include "glitch/core/vector2d.h"

inline __attribute__((used, noinline, optimize("O0"))) IFpsParticleSystemSceneNode::~IFpsParticleSystemSceneNode()
{
}

void CFpsParticleSystemSceneNode::getNumberOfParticles() const
{
    m_particleArray.size();
}

glitch::core::rectf CFpsParticleSystemSceneNode::GetUVMapping()
{
    return glitch::core::rectf(m_uvMapping, m_unk_13C, m_unk_140, m_unk_144);
}

glitch::core::stringc &CFpsParticleSystemSceneNode::GetMaterialBDAEPath()
{
    return m_materialBDAEPath;
}

glitch::scene::E_SCENE_NODE_TYPE CFpsParticleSystemSceneNode::getType() const
{
    return static_cast<glitch::scene::E_SCENE_NODE_TYPE>(0x6c637470);
}

int CFpsParticleSystemSceneNode::getStartDelay()
{
    return m_startDelay;
}

int CFpsParticleSystemSceneNode::getRestartTimeMax()
{
    return m_restartTimeMax;
}

int CFpsParticleSystemSceneNode::getRestartTimeMin()
{
    return m_restartTimeMin;
}

int CFpsParticleSystemSceneNode::getSysMaxLifeTime()
{
    return m_sysMaxLifeTime;
}

int CFpsParticleSystemSceneNode::getSysMinLifeTime()
{
    return m_sysMinLifeTime;
}

void CFpsParticleSystemSceneNode::setStartDelay(int value)
{
    m_startDelay = value;
}

void CFpsParticleSystemSceneNode::setRestartTimeMax(int value)
{
    m_restartTimeMax = value;
}

void CFpsParticleSystemSceneNode::setRestartTimeMin(int value)
{
    m_restartTimeMin = value;
}

void CFpsParticleSystemSceneNode::setSysMaxLifeTime(int value)
{
    m_sysMaxLifeTime = value;
}

void CFpsParticleSystemSceneNode::setSysMinLifeTime(int value)
{
    m_sysMinLifeTime = value;
}

void CFpsParticleSystemSceneNode::setProjectDirection(bool enable)
{
    m_projectDirection = enable;
}

bool CFpsParticleSystemSceneNode::getProjectDirection()
{
    return m_projectDirection;
}

void CFpsParticleSystemSceneNode::setDirectionalRotation(bool enable)
{
    m_directionalRotation = enable;
}

bool CFpsParticleSystemSceneNode::getDirectionalRotation()
{
    return m_directionalRotation;
}

std::list<IFpsParticleAffector *> &CFpsParticleSystemSceneNode::getAffectors()
{
    return m_affectors;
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

void CFpsParticleSystemSceneNode::SetUVMapping(glitch::core::rectf mapping)
{
    m_uvMapping = mapping.m_unk_0;
    m_unk_13C = mapping.m_unk_4;
    m_unk_140 = mapping.m_unk_8;
    m_unk_144 = mapping.m_unk_C;
    reallocateBuffers(false, true);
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
        glitch::video::SColor minColor(255, 0, 0, 0);
        glitch::video::SColor maxColor(255, 255, 255, 255);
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

void CFpsParticleSystemSceneNode::setMaterial(
    boost::intrusive_ptr<glitch::video::CMaterial> &material)
{
    m_material = material;
}

void CFpsParticleSystemSceneNode::onAnimate(unsigned int timeMs)
{
    if ((m_unk_108 & 1) != 0)
    {
        glitch::scene::ISceneNode::onAnimate(timeMs);
        doParticleSystem(timeMs);
    }
}

void CFpsParticleSystemSceneNode::removeAllAffectors()
{
    std::list<IFpsParticleAffector *>::iterator it = m_affectors.begin();
    while (it != m_affectors.end())
    {
        (*it)->drop();
        it = m_affectors.erase(it);
    }
}

void CFpsParticleSystemSceneNode::removeAllSizeAffectors()
{
    std::list<IFpsParticleAffector *>::iterator it = m_affectors.begin();
    while (it != m_affectors.end())
    {
        if ((*it)->getType() == 5)
        {
            (*it)->drop();
            it = m_affectors.erase(it);
        }
        else
        {
            ++it;
        }
    }
}

bool CFpsParticleSystemSceneNode::onRegisterSceneNode()
{
    if ((m_unk_108 & 1) == 0)
        return false;
    if (m_particleArray.size() == 0)
        return false;

    m_sceneManager->registerNodeForRendering(
        this, m_material, reinterpret_cast<void *>(1),
        static_cast<glitch::scene::E_SCENE_NODE_RENDER_PASS>(3), 0, 0x7fffffff);

    return glitch::scene::ISceneNode::onRegisterSceneNode();
}

void CFpsParticleSystemSceneNode::removeAffector(IFpsParticleAffector *affector)
{
    for (std::list<IFpsParticleAffector *>::iterator it = m_affectors.begin();
         it != m_affectors.end(); ++it)
    {
        if (*it == affector)
        {
            affector->drop();
            m_affectors.erase(it);
            break;
        }
    }
}

void CFpsParticleSystemSceneNode::Restart(bool clearParticles)
{
    if (clearParticles)
        m_particleArray.clear();

    m_emitter->Reset();
    m_unk_174 = false;
    m_unk_130 = 0;
    SetRandomLifeTime();
}

void CFpsParticleSystemSceneNode::SetRandomLifeTime()
{
    m_unk_160 = 0;
    m_unk_16C = 0;
    m_unk_170 = 0;

    if (m_sysMinLifeTime == m_sysMaxLifeTime)
    {
        m_unk_164 = m_sysMinLifeTime;
    }
    else
    {
        m_unk_164 = glitch::os::Randomizer::rand() %
                        (m_sysMaxLifeTime - m_sysMinLifeTime) +
                    m_sysMinLifeTime;
    }

    if (m_restartTimeMin == m_restartTimeMax)
    {
        m_unk_168 = m_restartTimeMin;
    }
    else
    {
        m_unk_168 = glitch::os::Randomizer::rand() %
                        (m_restartTimeMax - m_restartTimeMin) +
                    m_restartTimeMin;
    }
}

void CFpsParticleSystemSceneNode::addAffector(IFpsParticleAffector *affector)
{
    affector->grab();
    m_affectors.push_back(affector);
}

CFpsParticleBoxEmitter *CFpsParticleSystemSceneNode::createBoxEmitter(
    const glitch::core::aabbox3df &box,
    const glitch::core::vector3df &direction,
    unsigned int speedVariation,
    unsigned int minParticlesPerSecond,
    unsigned int maxParticlesPerSecond,
    float minLifeTime,
    float maxLifeTime,
    int sizeVariation,
    const glitch::video::SColor &minStartColor,
    const glitch::video::SColor &maxStartColor,
    unsigned int particleWidth,
    unsigned int particleHeight,
    int maxAngleDegreesXY,
    int maxAngleDegreesYZ,
    int maxAngleDegreesXZ,
    int initialRotMin,
    int initialRotMax)
{
    return new CFpsParticleBoxEmitter(
        box, direction, speedVariation, minParticlesPerSecond, maxParticlesPerSecond,
        minLifeTime, maxLifeTime, sizeVariation, minStartColor, maxStartColor,
        particleWidth, particleHeight, maxAngleDegreesXY, maxAngleDegreesYZ,
        maxAngleDegreesXZ, initialRotMin, initialRotMax);
}

CFpsParticleAttractionAffector *CFpsParticleSystemSceneNode::createAttractionAffector(
    const glitch::core::vector3df &point,
    float speed,
    bool attract,
    bool affectX,
    bool affectY,
    bool affectZ)
{
    return new CFpsParticleAttractionAffector(point, speed, attract, affectX, affectY, affectZ);
}

CFpsParticleFadeOutAffector *CFpsParticleSystemSceneNode::createFadeOutParticleAffector(
    const glitch::video::SColor &targetColor,
    float startTimePercent,
    float endTimePercent)
{
    return new CFpsParticleFadeOutAffector(targetColor, startTimePercent, endTimePercent);
}

CFpsParticleGravityAffector *CFpsParticleSystemSceneNode::createGravityAffector(
    const glitch::core::vector3df &gravity,
    float startTimePercent,
    float endTimePercent)
{
    return new CFpsParticleGravityAffector(gravity, startTimePercent, endTimePercent);
}

CFpsParticleRotationAffector *CFpsParticleSystemSceneNode::createRotationAffector(
    const glitch::core::vector3df &pivotPoint,
    const glitch::core::vector3df &minSpeed,
    const glitch::core::vector3df &maxSpeed,
    float startTimePercent,
    float endTimePercent)
{
    return new CFpsParticleRotationAffector(
        this, pivotPoint, minSpeed, maxSpeed, startTimePercent, endTimePercent);
}

CFpsParticleSizeAffector *CFpsParticleSystemSceneNode::createSizeAffector(
    float targetWidth,
    float targetHeight,
    unsigned int variation,
    float startTimePercent,
    float endTimePercent)
{
    return new CFpsParticleSizeAffector(
        targetWidth, targetHeight, variation, startTimePercent, endTimePercent);
}

CFpsParticleSpinAffector *CFpsParticleSystemSceneNode::createSpinAffector(
    int minSpin,
    int maxSpin,
    float startTimePercent,
    float endTimePercent)
{
    return new CFpsParticleSpinAffector(
        minSpin, maxSpin, startTimePercent, endTimePercent);
}

bool CFpsParticleSystemSceneNode::IsEnded()
{
    if (m_particleArray.size() != 0 ||
        m_unk_160 <= static_cast<unsigned int>(m_unk_164))
        return false;

    return m_restartTimeMin == -1 || m_restartTimeMax == -1;
}

bool CFpsParticleSystemSceneNode::project3DTo2D(
    const glitch::core::vector3df &position,
    glitch::core::vector2df *point)
{
    float transformed[4] = {position.X, position.Y, position.Z, 1.0f};
    m_unk_1B8.multiplyWith1x4Matrix(transformed);

    if (transformed[3] < 0.0001)
        return false;

    point->X = static_cast<float>(m_unk_1FC) * (transformed[0] / transformed[3] + 1.0f);
    point->Y = static_cast<float>(m_unk_200) * (1.0f - transformed[1] / transformed[3]);
    return true;
}

boost::intrusive_ptr<glitch::video::CMaterial>
CFpsParticleSystemSceneNode::getMaterial(unsigned int) const
{
    return m_material;
}

void CFpsParticleSystemSceneNode::Pause(bool pause)
{
    m_unk_174 = pause;
}

void CFpsParticleSystemSceneNode::setBillboardType(E_FPS_PARTICLE_BILLBOARD_TYPE type)
{
    m_billboardType = type;
}

void CFpsParticleSystemSceneNode::setParticlesAreGlobal(bool global)
{
    m_particlesAreGlobal = global;
}

bool CFpsParticleSystemSceneNode::getParticlesAreGlobal()
{
    return m_particlesAreGlobal;
}

const glitch::core::aabbox3df &CFpsParticleSystemSceneNode::getBoundingBox() const
{
    return m_boundingBox;
}

void CFpsParticleSystemSceneNode::setTransparency(float transparency)
{
    m_transparency = transparency;
}

unsigned int CFpsParticleSystemSceneNode::getMaterialCount() const
{
    return 1;
}

void CFpsParticleSystemSceneNode::setEmitter(IFpsParticleEmitter *emitter)
{
    if (m_emitter)
        m_emitter->drop();

    m_emitter = static_cast<CFpsParticleBoxEmitter *>(emitter);

    if (emitter)
        emitter->grab();
}

CFpsParticleBoxEmitter *CFpsParticleSystemSceneNode::getEmitter()
{
    return m_emitter;
}
