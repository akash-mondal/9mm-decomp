#include "glitch/scene/CParticleMeshEmitter.h"
#include "glitch/scene/CMeshBuffer.h"
#include "glitch/scene/IMesh.h"
#include "glitch/scene/SParticle.h"
#include "glitch/video/SColor.h"

bool glitch::scene::CParticleMeshEmitter::getEveryMeshVertex() const
{
    return m_everyMeshVertex;
}

void glitch::scene::CParticleMeshEmitter::setNormalDirectionModifier(float value)
{
    m_normalDirectionModifier = value;
}

void glitch::scene::CParticleMeshEmitter::setUseNormalDirection(bool value)
{
    m_useNormalDirection = value;
}

float glitch::scene::CParticleMeshEmitter::getNormalDirectionModifier() const
{
    return m_normalDirectionModifier;
}

void glitch::scene::CParticleMeshEmitter::setMinParticlesPerSecond(unsigned int value)
{
    m_minParticlesPerSecond = value;
}

const glitch::core::vector3df &glitch::scene::CParticleMeshEmitter::getDirection() const
{
    return m_direction;
}

const boost::intrusive_ptr<const glitch::scene::IMesh> &glitch::scene::CParticleMeshEmitter::getMesh() const
{
    return m_mesh;
}

bool glitch::scene::CParticleMeshEmitter::isUsingNormalDirection() const
{
    return m_useNormalDirection;
}

void glitch::scene::CParticleMeshEmitter::setMaxParticlesPerSecond(unsigned int value)
{
    m_maxParticlesPerSecond = value;
}

void glitch::scene::CParticleMeshEmitter::setEveryMeshVertex(bool value)
{
    m_everyMeshVertex = value;
}

int glitch::scene::CParticleMeshEmitter::emitt(unsigned int value, unsigned int value2, glitch::scene::SParticle *&particle)
{
    return 0;
}

glitch::scene::CParticleMeshEmitter::~CParticleMeshEmitter()
{
}

void glitch::scene::CParticleMeshEmitter::setDirection(const glitch::core::vector3df &value)
{
    m_direction.X = value.X;
    m_direction.Y = value.Y;
    m_direction.Z = value.Z;
}

void glitch::scene::CParticleMeshEmitter::setMaxStartColor(const glitch::video::SColor &value)
{
    m_maxStartColor = value;
}

void glitch::scene::CParticleMeshEmitter::setMinStartColor(const glitch::video::SColor &value)
{
    m_minStartColor = value;
}

void glitch::scene::CParticleMeshEmitter::setMesh(const boost::intrusive_ptr<const glitch::scene::IMesh> &mesh)
{
    m_mesh = mesh;
    m_unk_8 = 0;
    m_unk_C = m_mesh->getMeshBufferCount();
    for (unsigned int i = 0; i < m_unk_C; ++i) {
        m_unk_14.push_back(m_mesh->getMeshBuffer(i)->getVertexCount());
        m_unk_8 += m_mesh->getMeshBuffer(i)->getVertexCount();
    }
}

glitch::scene::CParticleMeshEmitter::CParticleMeshEmitter(const boost::intrusive_ptr<const glitch::scene::IMesh> &mesh, bool useNormalDirection, const glitch::core::vector3df &direction, float normalDirectionModifier,
    int meshBufferNumber, bool everyMeshVertex, unsigned int minParticlesPerSecond, unsigned int maxParticlesPerSecond, const glitch::video::SColor &minStartColor, const glitch::video::SColor &maxStartColor,
    unsigned int minLifeTime, unsigned int maxLifeTime, int maxAngleDegrees)
    : m_mesh(mesh), m_unk_8(0), m_unk_C(0), m_mbNumber(meshBufferNumber), m_everyMeshVertex(everyMeshVertex), m_useNormalDirection(useNormalDirection), m_normalDirectionModifier(normalDirectionModifier),
      m_direction(direction), m_minParticlesPerSecond(minParticlesPerSecond), m_maxParticlesPerSecond(maxParticlesPerSecond), m_minStartColor(minStartColor), m_maxStartColor(maxStartColor),
      m_minLifeTime(minLifeTime), m_maxLifeTime(maxLifeTime), m_unk_58(0), m_unk_5C(0), m_maxAngleDegrees(maxAngleDegrees)
{
    m_unk_C = m_mesh->getMeshBufferCount();
    for (unsigned int i = 0; i < m_unk_C; ++i) {
        m_unk_14.push_back(m_mesh->getMeshBuffer(i)->getVertexCount());
        m_unk_8 += m_mesh->getMeshBuffer(i)->getVertexCount();
    }
}
