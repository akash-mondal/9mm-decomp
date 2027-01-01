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

#include "glitch/scene/CCameraSceneNode.h"
#include "glitch/scene/SViewFrustum.h"
#include "glitch/scene/CEmptySceneNode.h"
#include "glitch/video/CPrimitiveStream.h"
#include "glitch/video/CMaterialRenderer.h"
#include "glitch/video/IRenderTarget.h"
#include "glitch/video/ITexture.h"
#include "glitch/video/detail/IMaterialParameters.h"
#include "glitch/collada/CColladaDatabase.h"
#include "glitch/collada/SEffect.h"
#include "game/CCustomResFactory.h"
#include "game/CMemoryStream.h"

typedef glitch::video::detail::SMapBufferBase<glitch::video::E_BUFFER_MAP_ACCESS, static_cast<glitch::video::E_BUFFER_MAP_ACCESS>(4)> SMapBuffer;

template<typename T> struct SMapVertexBuffer : SMapBuffer {
    SMapVertexBuffer(const boost::intrusive_ptr<glitch::video::IBuffer> &buffer, glitch::video::E_BUFFER_MAP_ACCESS access) : SMapBuffer(buffer, access) {}
};
typedef glitch::video::detail::IMaterialParameters<glitch::video::CMaterial, glitch::ISharedMemoryBlockHeader<glitch::video::CMaterial> > CMaterialParameters;

extern CCustomResFactory g_customResFactory;

struct SParticleVertex {
    glitch::core::vector3df Pos;
    glitch::video::SColor Color;
    glitch::core::vector2df TCoords;
};

glitch::core::stringc CFpsParticleSystemSceneNode::m_savePath("");
bool CFpsParticleSystemSceneNode::m_bInterrupt = false;


glitch::scene::ISceneNode *CFpsParticleSystemSceneNode::clone()
{
    glitch::scene::CSceneManager *sceneManager = m_sceneManager;
    glitch::core::vector3df rotation = m_rotation.getMatrix().getRotationDegrees();
    rotation *= glitch::core::DEGTORAD;

    CFpsParticleSystemSceneNode *node = new CFpsParticleSystemSceneNode(false, m_id, m_position, rotation, m_scale);
    sceneManager->m_name->addChild(node);
    node->Init();
    node->setDirectionalRotation(m_directionalRotation);
    node->setProjectDirection(m_projectDirection);
    node->setSysMinLifeTime(m_sysMinLifeTime);
    node->setSysMaxLifeTime(m_sysMaxLifeTime);
    node->setRestartTimeMin(m_restartTimeMin);
    node->setRestartTimeMax(m_restartTimeMax);
    node->setStartDelay(m_startDelay);
    node->SetRandomLifeTime();
    node->cloneMembers(this);
    node->setSceneManager(sceneManager);
    node->m_material = m_material->clone(NULL);
    node->m_materialBDAEPath = m_materialBDAEPath;

    for (std::list<IFpsParticleAffector *>::iterator it = m_affectors.begin(); it != m_affectors.end(); ++it) {
        IFpsParticleAffector *affector = NULL;
        switch ((*it)->getType()) {
        case 1: {
            IFpsParticleAttractionAffector *source = static_cast<IFpsParticleAttractionAffector *>(*it);
            affector = createAttractionAffector(source->getPoint(), static_cast<CFpsParticleAttractionAffector *>(source)->getSpeed(), source->getAttract(),
                                                source->getAffectX(), source->getAffectY(), source->getAffectZ());
            break;
        }
        case 2: {
            IFpsParticleFadeOutAffector *source = static_cast<IFpsParticleFadeOutAffector *>(*it);
            affector = createFadeOutParticleAffector(source->getTargetColor(), source->getStartTimePercent(), source->getEndTimePercent());
            break;
        }
        case 3: {
            IFpsParticleGravityAffector *source = static_cast<IFpsParticleGravityAffector *>(*it);
            affector = createGravityAffector(source->getGravity(), source->getStartTimePercent(), source->getEndTimePercent());
            break;
        }
        case 5: {
            IFpsParticleSizeAffector *source = static_cast<IFpsParticleSizeAffector *>(*it);
            affector = createSizeAffector(source->getTargetWidth(), source->getTargetHeight(), source->getVariation(),
                                          source->getStartTimePercent(), source->getEndTimePercent());
            break;
        }
        case 4: {
            IFpsParticleRotationAffector *source = static_cast<IFpsParticleRotationAffector *>(*it);
            affector = createRotationAffector(source->getMinSpeed(), source->getMaxSpeed(), source->getPivotPoint(),
                                              source->getStartTimePercent(), source->getEndTimePercent());
            break;
        }
        case 6: {
            IFpsParticleSpinAffector *source = static_cast<IFpsParticleSpinAffector *>(*it);
            affector = createSpinAffector(source->getMinSpin(), source->getMaxSpin(), source->getStartTimePercent(), source->getEndTimePercent());
            break;
        }
        }
        if (affector) {
            node->addAffector(affector);
            affector->drop();
        }
    }

    node->m_unk_130 = m_unk_130;
    node->m_unk_134 = m_unk_134;
    node->m_unk_1A4 = m_unk_1A4;
    node->m_particlesAreGlobal = m_particlesAreGlobal;

    switch (m_emitter->getType()) {
    case 0: {
        CFpsParticleBoxEmitter *source = m_emitter;
        CFpsParticleBoxEmitter *emitter = createBoxEmitter(source->getBox(), source->getDirection(), source->getSpeedVariation(),
                                          source->getMinParticlesPerSecond(), source->getMaxParticlesPerSecond(),
                                          source->getParticleWidth(), source->getParticleHeight(), source->getSizeVariation(),
                                          source->getMinStartColor(), source->getMaxStartColor(),
                                          source->getMinLifeTime(), source->getMaxLifeTime(),
                                          source->getMaxAngleDegreesXY(), source->getMaxAngleDegreesYZ(), source->getMaxAngleDegreesXZ(),
                                          source->getInitialRotMin(), source->getInitialRotMax());
        node->setEmitter(emitter);
        node->m_emitter->drop();
        break;
    }
    default:
        node->m_emitter = NULL;
        break;
    }
    return node;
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

    m_vertexStreams->setStream(&m_vertexStreams->getStreams()[0],
        glitch::video::SVertexStreamData(m_unk_17C, 0, static_cast<glitch::video::E_VERTEX_ATTRIBUTE_VALUE_TYPE>(6), 3, sizeof(SParticleVertex)), false);
    m_vertexStreams->setStream(&m_vertexStreams->getStreams()[2],
        glitch::video::SVertexStreamData(m_unk_17C, 12, static_cast<glitch::video::E_VERTEX_ATTRIBUTE_VALUE_TYPE>(1), 4, sizeof(SParticleVertex)), false);
    m_vertexStreams->setStream(&m_vertexStreams->getStreams()[1],
        glitch::video::SVertexStreamData(m_unk_17C, 16, static_cast<glitch::video::E_VERTEX_ATTRIBUTE_VALUE_TYPE>(6), 2, sizeof(SParticleVertex)), false);

    m_unk_184 = m_sceneManager->m_unk_14->createBuffer(
        static_cast<glitch::video::E_BUFFER_TYPE>(1),
        static_cast<glitch::video::E_BUFFER_USAGE>(1),
        0, NULL, true);

    m_unk_188 = 0;
    reallocateBuffers(true, false);
}

template<typename T, typename U> inline __typeof__(T() + U()) hPlus(T a, U b) { return a + b; }

void CFpsParticleSystemSceneNode::render(void *renderData)
{
    glitch::video::IVideoDriver *driver = m_sceneManager->m_unk_14;
    glitch::scene::CCameraSceneNode *camera = m_sceneManager->m_cameraSceneNode;
    if (!camera || !driver)
        return;

    if (m_directionalRotation && m_projectDirection) {
        const glitch::core::recti &viewport = driver->m_unk_A0.back()->m_unk_1C;
        const int halfWidth = viewport.getWidth() / 2;
        const int halfHeight = viewport.getHeight() / 2;
        m_unk_200 = halfHeight;
        m_unk_1FC = halfWidth;
        glitch::core::matrix4 view(camera->getViewMatrix());
        m_unk_1B8 = camera->getProjectionMatrix() * view;
    }

    bool hasSpin = false;
    glitch::video::SColor targetColor;
    for (std::list<IFpsParticleAffector *>::iterator it = m_affectors.begin(); it != m_affectors.end(); ++it) {
        if ((*it)->getType() == 6)
            hasSpin = true;
        if ((*it)->getType() == 2)
            targetColor = static_cast<IFpsParticleFadeOutAffector *>(*it)->getTargetColor();
    }

    glitch::core::vector3df view(0.0f, 0.0f, 0.0f);
    glitch::core::matrix4 m(camera->getViewFrustum().m_matrices[glitch::scene::SViewFrustum::MATRIX_VIEW]);
    view = glitch::core::vector3df(-m[2], -m[6], -m[10]);
    view *= -1.0f;

    reallocateBuffers(false, false);

    SMapBuffer vertexMap(m_unk_17C, static_cast<glitch::video::E_BUFFER_MAP_ACCESS>(4));
    SParticleVertex *vertices = reinterpret_cast<SParticleVertex *>(vertexMap.m_vertex);
    const bool isTransparent = m_transparency < 1.0f;
    int idx = 0;
    for (int i = m_particleArray.size() - 1; i >= 0; --i) {
        FpsParticle &particle = m_particleArray[i];

        float f = 0.5f * particle.m_width;
        glitch::core::vector3df horizontal(m[0] * f, m[4] * f, m[8] * f);
        f = -0.5f * particle.m_height;
        glitch::core::vector3df vertical(m[1] * f, m[5] * f, m[9] * f);

        if (isTransparent)
            m_particleArray[i].m_color = m_particleArray[i].m_color.getInterpolated(targetColor, m_transparency);

        if (particle.m_unk_80 != 0.0f) {
            glitch::core::quaternion rotation;
            rotation.fromAngleAxis(particle.m_unk_80 * glitch::core::DEGTORAD, view);
            glitch::core::matrix4 matrix = rotation.getMatrix();
            matrix.rotateVect(horizontal);
            matrix.rotateVect(vertical);
        }

        glitch::core::vector3df right(0.0f, 0.0f, 0.0f);
        glitch::core::vector3df up(0.0f, 0.0f, 0.0f);
        if (hasSpin) {
            glitch::core::quaternion rotation;
            glitch::core::matrix4 matrix;
            rotation.fromAngleAxis(particle.m_angle, view);
            rotation.getMatrix(matrix);
            matrix.rotateVect(right, horizontal);
            matrix.rotateVect(up, vertical);
        } else if (!m_directionalRotation) {
            right = horizontal;
            up = vertical;
        } else if (!m_projectDirection) {
            glitch::core::quaternion rotation;
            glitch::core::matrix4 matrix;
            rotation.rotationFromTo(m_emitter->getDirection(), particle.m_position - particle.m_unk_C);
            rotation.getMatrix(matrix);
            matrix.rotateVect(horizontal);
            matrix.rotateVect(vertical);
            right = horizontal;
            up = vertical;
        } else {
            glitch::core::vector2df position;
            glitch::core::vector2df lastPosition;
            if (m_particlesAreGlobal) {
                project3DTo2D(particle.m_position, &position);
                project3DTo2D(particle.m_unk_C, &lastPosition);
            } else {
                project3DTo2D(hPlus(particle.m_position, getAbsolutePosition()), &position);
                project3DTo2D(hPlus(particle.m_unk_C, getAbsolutePosition()), &lastPosition);
            }
            const float angle = atan2(position.X - lastPosition.X, position.Y - lastPosition.Y);
            glitch::core::quaternion rotation;
            rotation.fromAngleAxis(angle, view);
            glitch::core::matrix4 matrix = rotation.getMatrix();
            matrix.rotateVect(horizontal);
            matrix.rotateVect(vertical);
            right = horizontal;
            up = vertical;
        }

        vertices[idx + 3].Pos = particle.m_position + right + up;
        vertices[idx + 3].Color = particle.m_color;
        vertices[idx + 2].Pos = particle.m_position + right - up;
        vertices[idx + 2].Color = particle.m_color;
        vertices[idx + 1].Pos = particle.m_position - right - up;
        vertices[idx + 1].Color = particle.m_color;
        vertices[idx + 0].Pos = particle.m_position - right + up;
        vertices[idx + 0].Color = particle.m_color;
        idx += 4;
    }
    vertexMap.reset(NULL, static_cast<glitch::video::E_BUFFER_MAP_ACCESS>(4));

    if (renderData) {
        glitch::core::matrix4 matrix;
        if (!m_particlesAreGlobal)
            matrix.setTranslation(m_absoluteTransformation.getTranslation());
        driver->setTransform(static_cast<glitch::video::E_TRANSFORMATION_STATE>(1), matrix);
        driver->setMaterial(m_material, NULL);

        const unsigned int vertexCount = m_particleArray.size() * 4;
        const unsigned int indexCount = m_particleArray.size() * 6;
        driver->draw(m_vertexStreams, glitch::video::CPrimitiveStream(m_unk_184, 0, indexCount, 0, vertexCount, 1, 6), NULL);
    }
}

void CFpsParticleSystemSceneNode::Deserialize(CMemoryStream &stream)
{
    int length = stream.ReadInt();
    char *name = new char[length + 1];
    name[length] = 0;
    stream.ReadData(name, length);
    setName(name);
    delete name;

    m_particlesAreGlobal = stream.ReadChar() == 1;
    m_directionalRotation = stream.ReadChar() == 1;
    m_projectDirection = stream.ReadChar() == 1;
    m_sysMinLifeTime = stream.ReadInt();
    m_sysMaxLifeTime = stream.ReadInt();
    m_restartTimeMin = stream.ReadInt();
    m_restartTimeMax = stream.ReadInt();
    m_startDelay = stream.ReadInt();
    setRenderingLayer(stream.ReadInt());
    m_uvMapping = stream.ReadFloat();
    m_unk_13C = stream.ReadFloat();
    m_unk_140 = stream.ReadFloat();
    m_unk_144 = stream.ReadFloat();
    SetRandomLifeTime();

    if (m_emitter)
        m_emitter->drop();
    m_emitter = NULL;
    switch (stream.ReadInt()) {
    case 0:
        m_emitter = createBoxEmitter();
        break;
    }
    m_emitter->Deserialize(stream);

    removeAllAffectors();
    const int affectorCount = stream.ReadInt();
    for (int i = 0; i < affectorCount; ++i) {
        IFpsParticleAffector *affector = NULL;
        switch (stream.ReadInt()) {
        case 1:
            affector = createAttractionAffector();
            break;
        case 2:
            affector = createFadeOutParticleAffector();
            break;
        case 3:
            affector = createGravityAffector();
            break;
        case 5:
            affector = createSizeAffector();
            break;
        case 4:
            affector = createRotationAffector();
            break;
        case 6:
            affector = createSpinAffector();
            break;
        }
        if (affector) {
            affector->Deserialize(stream);
            addAffector(affector);
            affector->drop();
        }
    }

    length = stream.ReadInt();
    char *textureName = new char[length + 1];
    textureName[length] = 0;
    stream.ReadData(textureName, length);

    length = stream.ReadInt();
    char *materialName = new char[length + 1];
    materialName[length] = 0;
    stream.ReadData(materialName, length);

    length = stream.ReadInt();
    char *materialPath = new char[length + 1];
    materialPath[length] = 0;
    stream.ReadData(materialPath, length);
    SetMaterialBDAEPath(materialPath);

    if (materialPath[0] != 0) {
        glitch::collada::CColladaDatabase database(materialPath, &glitch::collada::CColladaDatabase::DefaultFactory);
        glitch::collada::SEffect *effect = database.getEffect(materialName);
        if (effect) {
            boost::intrusive_ptr<glitch::video::CMaterialRenderer> renderer = database.constructEffect(m_sceneManager->m_unk_14, effect, NULL);
            if (renderer) {
                boost::intrusive_ptr<glitch::video::CMaterial> material = glitch::video::CMaterial::allocate(renderer, NULL, 0);
                setMaterial(material);
            }
        }
    } else {
        for (int i = 0; i != 0x11; ++i) {
            boost::intrusive_ptr<glitch::video::CMaterial> material =
                m_sceneManager->m_unk_14->m_unk_B4->getMaterialInstance(static_cast<glitch::video::E_MATERIAL_TYPE>(i), true);
            if (material && strcmp(material->m_unk_4->m_unk_8, materialName) == 0) {
                boost::intrusive_ptr<glitch::video::CMaterial> instance =
                    m_sceneManager->m_unk_14->m_unk_B4->createMaterialInstance(static_cast<glitch::video::E_MATERIAL_TYPE>(i));
                setMaterial(instance);
                break;
            }
        }
    }

    boost::intrusive_ptr<glitch::video::ITexture> texture = g_customResFactory.getTexture(textureName);
    if (!texture && textureName[0] != 0)
        getName();
    if (texture)
        reallocateBuffers(false, true);

    boost::intrusive_ptr<glitch::video::CMaterial> material = getMaterial(0);
    reinterpret_cast<CMaterialParameters *>(material.get())->setParameter(
        material->m_unk_4->getParameterID(static_cast<glitch::video::E_SHADER_PARAMETER_TYPE>(2), 0), 0, texture);

    delete materialPath;
    delete textureName;
    delete materialName;
}

void CFpsParticleSystemSceneNode::SetUVMapping(glitch::core::rectf mapping)
{
    m_uvMapping = mapping.UpperLeftCorner.X;
    m_unk_13C = mapping.UpperLeftCorner.Y;
    m_unk_140 = mapping.LowerRightCorner.X;
    m_unk_144 = mapping.LowerRightCorner.Y;
    reallocateBuffers(false, true);
}

void CFpsParticleSystemSceneNode::reallocateBuffers(bool forceGrow, bool rebuildUVs)
{
    const glitch::video::E_BUFFER_MAP_ACCESS access = static_cast<glitch::video::E_BUFFER_MAP_ACCESS>(4);
    if (m_particleArray.size() > m_unk_188 || forceGrow || rebuildUVs) {
    if (forceGrow) {
        m_unk_188 += 64;
    } else {
        while (m_particleArray.size() > m_unk_188)
            m_unk_188 += 64;
    }

    const unsigned int oldVertexCount = m_vertexStreams->m_data;
    SMapVertexBuffer<SParticleVertex> oldVertices(m_unk_17C, access);
    const void *oldVertexData = reinterpret_cast<const void *>(oldVertices.m_vertex);
    SParticleVertex *newVertices = reinterpret_cast<SParticleVertex *>(new char[m_unk_188 * 4 * sizeof(SParticleVertex)]);
    memcpy(newVertices, oldVertexData, oldVertexCount * sizeof(SParticleVertex));
    oldVertices.reset(NULL, access);

    m_vertexStreams->m_data = m_unk_188 * 4;
    m_unk_17C->reset(m_unk_188 * 4 * sizeof(SParticleVertex), newVertices, true);

    SMapVertexBuffer<SParticleVertex> vertexMap(m_unk_17C, access);
    SParticleVertex *vertices = reinterpret_cast<SParticleVertex *>(vertexMap.m_vertex);
    for (unsigned int i = rebuildUVs ? 0 : oldVertexCount; i < m_unk_188 * 4; i += 4) {
        vertices[i + 0].TCoords = glitch::core::vector2df(m_uvMapping, m_unk_144);
        vertices[i + 1].TCoords = glitch::core::vector2df(m_uvMapping, m_unk_13C);
        vertices[i + 2].TCoords = glitch::core::vector2df(m_unk_140, m_unk_13C);
        vertices[i + 3].TCoords = glitch::core::vector2df(m_unk_140, m_unk_144);
    }

    const unsigned int oldIndexCount = m_unk_184->m_unk_C / sizeof(unsigned short);
    SMapVertexBuffer<unsigned short> oldIndices(m_unk_184, access);
    const void *oldIndexData = reinterpret_cast<const void *>(oldIndices.m_vertex);
    unsigned short *newIndices = new unsigned short[m_unk_188 * 6];
    memcpy(newIndices, oldIndexData, oldIndexCount * sizeof(unsigned short));
    oldIndices.reset(NULL, access);

    m_unk_184->reset(m_unk_188 * 6 * sizeof(unsigned short), newIndices, true);

    SMapVertexBuffer<unsigned short> indexMap(m_unk_184, access);
    unsigned short *indices = reinterpret_cast<unsigned short *>(indexMap.m_vertex);
    for (unsigned int i = oldIndexCount, vertex = oldVertexCount; i < m_unk_188 * 6; i += 6) {
        indices[i + 0] = vertex;
        indices[i + 1] = vertex + 2;
        indices[i + 2] = vertex + 1;
        indices[i + 3] = vertex;
        indices[i + 4] = vertex + 3;
        indices[i + 5] = vertex + 2;
        vertex += 4;
    }
    indexMap.reset(NULL, access);
    vertexMap.reset(NULL, access);
    }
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
      m_unk_1FC(0),
      m_unk_200(0)
{
    m_automaticCulling = static_cast<glitch::scene::E_CULLING_TYPE>(2);
    if (withDefaultEmitter) {
        CFpsParticleBoxEmitter *emitter = createBoxEmitter();
        setEmitter(emitter);
        emitter->drop();
    }
    SetRandomLifeTime();
    m_unk_174 = false;
    m_uvMapping = 0.0f;
    m_unk_13C = 0.0f;
    m_unk_140 = 1.0f;
    m_unk_144 = 1.0f;
}

CFpsParticleSystemSceneNode::~CFpsParticleSystemSceneNode()
{
    if (m_emitter)
        m_emitter->drop();
    removeAllAffectors();
    m_material = NULL;
    m_materialBDAEPath.clear();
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

static inline glitch::video::E_ORIENTATION GetOrientation(const glitch::video::IVideoDriver *driver)
{
    return driver->m_unk_A0.size() <= 1 ? driver->m_unk_114 : static_cast<glitch::video::E_ORIENTATION>(0);
}

void CFpsParticleSystemSceneNode::doParticleSystem(unsigned int time)
{
    if (m_unk_130 == 0)
        m_unk_130 = time;
    const unsigned int elapsed = time - m_unk_130;
    m_unk_130 = time;

    if (m_unk_174 || m_bInterrupt) {
        for (unsigned int i = 0; i < m_particleArray.size(); ++i) {
            m_particleArray[i].m_startTime += elapsed;
            m_particleArray[i].m_endTime += elapsed;
        }
        return;
    }

    bool isDelayed = false;
    if (m_unk_170 < m_startDelay) {
        m_unk_170 += elapsed;
        isDelayed = true;
    }
    bool isActive = true;
    if (!isDelayed && m_sysMinLifeTime != -1 && m_sysMaxLifeTime != -1 && m_unk_160 > m_unk_164) {
            if (m_restartTimeMin != -1 && m_restartTimeMax != -1) {
                m_unk_16C += elapsed;
                if (m_unk_16C > m_unk_168)
                    Restart(false);
            }
        isActive = false;
    }

    if (m_emitter && (m_unk_108 & 1) && isActive && !isDelayed) {
        unsigned int emitTime = elapsed;
        if (emitTime == 0 && m_startDelay < 0)
            emitTime = -m_startDelay;

        unsigned int i = m_particleArray.size();
        m_emitter->emitt(time, emitTime, m_particleArray, GetOrientation(m_sceneManager->m_unk_14));
        for (; i < m_particleArray.size(); ++i) {
            m_absoluteTransformation.rotateVect(m_particleArray[i].m_startDirection);
            m_particleArray[i].m_direction = m_particleArray[i].m_startDirection;
            if (m_particlesAreGlobal)
                m_absoluteTransformation.transformVect(m_particleArray[i].m_position);
        }
    }

    if (m_directionalRotation) {
        for (unsigned int i = 0; i < m_particleArray.size(); ++i)
            m_particleArray[i].m_unk_C = m_particleArray[i].m_position;
    }

    for (std::list<IFpsParticleAffector *>::iterator it = m_affectors.begin(); it != m_affectors.end(); ++it)
        (*it)->affect(time - elapsed, time, m_particleArray, m_particleArray.size());

    if (m_particlesAreGlobal)
        m_boundingBox.reset(m_absoluteTransformation.getTranslation());
    else
        m_boundingBox.reset(glitch::core::vector3df(0.0f, 0.0f, 0.0f));

    const float scale = static_cast<float>(elapsed);
    for (unsigned int i = 0; i < m_particleArray.size();) {
        if (time > m_particleArray[i].m_endTime) {
            m_particleArray.erase(i);
        } else {
            m_particleArray[i].m_position += m_particleArray[i].m_direction * scale;
            m_boundingBox.addInternalPoint(m_particleArray[i].m_position);
            ++i;
        }
    }

    m_unk_108 |= 0x100;
    if (m_particlesAreGlobal) {
        glitch::core::matrix4 inverse(m_absoluteTransformation, glitch::core::matrix4::EM4CONST_INVERSE);
        inverse.transformBoxEx(m_boundingBox);
    }

    if (!isDelayed && isActive)
        m_unk_160 += elapsed;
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
    if (m_particleArray.size() == 0 && m_unk_160 > m_unk_164) {
        if (m_restartTimeMin == -1 || m_restartTimeMax == -1)
            return true;
    }
    return false;
}

bool CFpsParticleSystemSceneNode::project3DTo2D(
    const glitch::core::vector3df &position,
    glitch::core::vector2df *point)
{
    float transformed[4] = {position.X, position.Y, position.Z, 1.0f};
    m_unk_1B8.multiplyWith1x4Matrix(transformed);

    if (transformed[3] < 0.01)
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
