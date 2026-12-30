#include "glitch/scene/CParticleSystemSceneNode.h"
#include "glitch/video/CMaterial.h"
#include "glitch/scene/CParticlePointEmitter.h"
#include "functions.h"
#include "globals.h"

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
