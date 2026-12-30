#include "glitch/scene/CParticleSystemSceneNode.h"
#include "glitch/video/CMaterial.h"
#include "glitch/scene/CParticlePointEmitter.h"
#include "functions.h"
#include "globals.h"
#include "glitch/scene/CParticleRotationAffector.h"
#include "glitch/scene/CParticleGravityAffector.h"
#include "glitch/scene/CParticleSizeAffector.h"
#include "glitch/scene/CParticleSpinAffector.h"

void glitch::scene::CParticleSystemSceneNode::setTransparency(float value)
{
    m_transparency = value;
}

boost::intrusive_ptr<glitch::video::CMaterial> *glitch::scene::CParticleSystemSceneNode::getMaterial(unsigned int value)
{
    return &m_unk_15C;
}

glitch::scene::CParticlePointEmitter *glitch::scene::CParticleSystemSceneNode::getEmitter()
{
    return m_emitter;
}

void glitch::scene::CParticleSystemSceneNode::setBillboardType(glitch::scene::E_PARTICLE_BILLBOARD_TYPE value)
{
    m_billboardType = value;
}

void glitch::scene::CParticleSystemSceneNode::render(void *data)
{
}

unsigned int glitch::scene::CParticleSystemSceneNode::getMaterialCount() const
{
    return 1;
}

void glitch::scene::CParticleSystemSceneNode::setParticlesAreGlobal(bool value)
{
    m_particlesAreGlobal = value;
}

const glitch::core::aabbox3df &glitch::scene::CParticleSystemSceneNode::getBoundingBox() const
{
    return m_boundingBox;
}

void glitch::scene::CParticleSystemSceneNode::setParticleSize(const glitch::core::dimension2df &value)
{
    float amount = value.Width;
    m_particleWidth.Height = value.Height;
    m_particleWidth.Width = amount;
}

glitch::scene::CParticleGravityAffector *glitch::scene::CParticleSystemSceneNode::createGravityAffector(const glitch::core::vector3df &vector3df2, unsigned int value)
{
    glitch::scene::CParticleGravityAffector *particleGravityAffector = new glitch::scene::CParticleGravityAffector(vector3df2, value);
    return particleGravityAffector;
}

glitch::scene::CParticleRotationAffector *glitch::scene::CParticleSystemSceneNode::createRotationAffector(const glitch::core::vector3df &vector3df2, const glitch::core::vector3df &vector3df3)
{
    glitch::scene::CParticleRotationAffector *particleRotationAffector = new glitch::scene::CParticleRotationAffector(vector3df2, vector3df3);
    return particleRotationAffector;
}

glitch::scene::CParticleSizeAffector *glitch::scene::CParticleSystemSceneNode::createSizeAffector(float value, float value2, unsigned int value3, unsigned int value4)
{
    glitch::scene::CParticleSizeAffector *particleSizeAffector = new glitch::scene::CParticleSizeAffector(value, value2, value3, value4);
    return particleSizeAffector;
}

glitch::scene::CParticleSpinAffector *glitch::scene::CParticleSystemSceneNode::createSpinAffector(unsigned int value, float value2)
{
    glitch::scene::CParticleSpinAffector *particleSpinAffector = new glitch::scene::CParticleSpinAffector(value, value2);
    return particleSpinAffector;
}
