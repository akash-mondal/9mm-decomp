#include "glitch/collada/CGlitchNewParticleSystemSceneNode.h"
#include "functions.h"
#include "globals.h"

glitch::scene::E_SCENE_NODE_TYPE glitch::collada::CGlitchNewParticleSystemSceneNode::getType() const
{
    return static_cast<glitch::scene::E_SCENE_NODE_TYPE>(0x67656164);
}

char *glitch::collada::CGlitchNewParticleSystemSceneNode::getUID() const
{
    return m_sgnpsEmitter->m_unk_0;
}
