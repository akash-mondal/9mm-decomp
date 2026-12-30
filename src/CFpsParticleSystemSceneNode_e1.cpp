#include "game/CFpsParticleSystemSceneNode.h"
#include "game/CFpsParticleBoxEmitter.h"
#include "game/CFpsParticleSizeAffector.h"
#include "game/CFpsParticleSpinAffector.h"
#include "glitch/core/vector2d.h"

CFpsParticleBoxEmitter *CFpsParticleSystemSceneNode::getEmitter()
{
    return m_emitter;
}

void CFpsParticleSystemSceneNode::setEmitter(IFpsParticleEmitter *emitter)
{
    if (m_emitter)
        m_emitter->drop();

    m_emitter = static_cast<CFpsParticleBoxEmitter *>(emitter);

    if (emitter)
        emitter->grab();
}

unsigned int CFpsParticleSystemSceneNode::getMaterialCount() const
{
    return 1;
}

void CFpsParticleSystemSceneNode::setTransparency(float transparency)
{
    m_transparency = transparency;
}

const glitch::core::aabbox3df &CFpsParticleSystemSceneNode::getBoundingBox() const
{
    return m_boundingBox;
}

bool CFpsParticleSystemSceneNode::getParticlesAreGlobal()
{
    return m_particlesAreGlobal;
}

void CFpsParticleSystemSceneNode::setParticlesAreGlobal(bool global)
{
    m_particlesAreGlobal = global;
}

void CFpsParticleSystemSceneNode::setBillboardType(E_FPS_PARTICLE_BILLBOARD_TYPE type)
{
    m_billboardType = type;
}

void CFpsParticleSystemSceneNode::Pause(bool pause)
{
    m_unk_174 = pause;
}

boost::intrusive_ptr<glitch::video::CMaterial>
CFpsParticleSystemSceneNode::getMaterial(unsigned int) const
{
    return m_material;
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

bool CFpsParticleSystemSceneNode::IsEnded()
{
    if (m_particleArray.size() != 0 ||
        m_unk_160 <= static_cast<unsigned int>(m_unk_164))
        return false;

    return m_restartTimeMin == -1 || m_restartTimeMax == -1;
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
