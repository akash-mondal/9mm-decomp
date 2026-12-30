#include "glitch/collada/CGlitchNewParticleSystemSceneNode.h"
#include "functions.h"
#include "globals.h"
#include "glitch/core/aabbox3d.h"

glitch::scene::E_SCENE_NODE_TYPE glitch::collada::CGlitchNewParticleSystemSceneNode::getType() const
{
    return static_cast<glitch::scene::E_SCENE_NODE_TYPE>(0x67656164);
}

char *glitch::collada::CGlitchNewParticleSystemSceneNode::getUID() const
{
    return m_sgnpsEmitter->m_unk_0;
}

const glitch::core::aabbox3df &glitch::collada::CGlitchNewParticleSystemSceneNode::getTransformedBoundingBox() const
{
    return *static_cast<glitch::core::aabbox3d<float> *>(reinterpret_cast<void *>(m_transformedBoundingBox));
}
