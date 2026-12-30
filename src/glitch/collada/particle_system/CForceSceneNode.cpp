#include "glitch/collada/particle_system/CForceSceneNode.h"
#include "glitch/collada/CGlitchNewParticleSystemSceneNode.h"
#include "functions.h"
#include "globals.h"
#include "glitch/collada/CParticleSystemSceneNode.h"

void glitch::collada::particle_system::CForceSceneNode::render(void *data)
{
}

glitch::scene::E_SCENE_NODE_TYPE glitch::collada::particle_system::CForceSceneNode::getType() const
{
    return static_cast<glitch::scene::E_SCENE_NODE_TYPE>(0x66656164);
}

void glitch::collada::particle_system::CForceSceneNode::bind(glitch::collada::CGlitchNewParticleSystemSceneNode *glitchNewParticleSystemSceneNode)
{
}

void glitch::collada::particle_system::CForceSceneNode::bind(glitch::collada::CParticleSystemSceneNode *particleSystemSceneNode)
{
}

glitch::collada::particle_system::CForceSceneNode::~CForceSceneNode()
{
}
