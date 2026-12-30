#include "glitch/scene/CParticleSystemSceneNode.h"
#include "functions.h"
#include "globals.h"

int glitch::scene::CParticleSystemSceneNode::getNumberOfParticles() const
{
    return ((reinterpret_cast<int>(&*m_unk_124.end()) - reinterpret_cast<int>(&*m_unk_124.begin())) >> 2) * -0xf0f0f0f;
}

glitch::scene::E_SCENE_NODE_TYPE glitch::scene::CParticleSystemSceneNode::getType() const
{
    return static_cast<glitch::scene::E_SCENE_NODE_TYPE>(0x6c637470);
}
