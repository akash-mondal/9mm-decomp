#include "game/CFpsParticleSystemSceneNode.h"
#include "glitch/core/rect.h"

int CFpsParticleSystemSceneNode::getRestartTimeMax()
{
    return m_restartTimeMax;
}

int CFpsParticleSystemSceneNode::getStartDelay()
{
    return m_startDelay;
}

glitch::scene::E_SCENE_NODE_TYPE CFpsParticleSystemSceneNode::getType() const
{
    return static_cast<glitch::scene::E_SCENE_NODE_TYPE>(0x6c637470);
}

glitch::core::stringc &CFpsParticleSystemSceneNode::GetMaterialBDAEPath()
{
    return m_materialBDAEPath;
}

glitch::core::rectf CFpsParticleSystemSceneNode::GetUVMapping()
{
    return glitch::core::rectf(m_uvMapping, m_unk_13C, m_unk_140, m_unk_144);
}

void CFpsParticleSystemSceneNode::getNumberOfParticles() const
{
    m_particleArray.size();
}
