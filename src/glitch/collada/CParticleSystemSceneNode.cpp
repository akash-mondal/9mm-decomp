#include "glitch/collada/CParticleSystemSceneNode.h"
#include "functions.h"
#include "globals.h"
#include "glitch/core/aabbox3d.h"

glitch::scene::E_SCENE_NODE_TYPE glitch::collada::CParticleSystemSceneNode::getType() const
{
    return static_cast<glitch::scene::E_SCENE_NODE_TYPE>(0x70656164);
}

char *glitch::collada::CParticleSystemSceneNode::getUID() const
{
    return reinterpret_cast<char *>(m_emitter->m_unk_0);
}

const glitch::core::aabbox3df &glitch::collada::CParticleSystemSceneNode::getTransformedBoundingBox() const
{
    return *static_cast<glitch::core::aabbox3d<float> *>(reinterpret_cast<void *>(m_transformedBoundingBox));
}
