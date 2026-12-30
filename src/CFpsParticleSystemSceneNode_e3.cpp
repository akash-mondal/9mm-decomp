#include "game/CFpsParticleSystemSceneNode.h"
#include "glitch/core/rect.h"

void CFpsParticleSystemSceneNode::SetUVMapping(glitch::core::rectf mapping)
{
    m_uvMapping = mapping.m_unk_0;
    m_unk_13C = mapping.m_unk_4;
    m_unk_140 = mapping.m_unk_8;
    m_unk_144 = mapping.m_unk_C;
    reallocateBuffers(false, true);
}

std::list<IFpsParticleAffector *> &CFpsParticleSystemSceneNode::getAffectors()
{
    return m_affectors;
}

bool CFpsParticleSystemSceneNode::getDirectionalRotation()
{
    return m_directionalRotation;
}

void CFpsParticleSystemSceneNode::setDirectionalRotation(bool enable)
{
    m_directionalRotation = enable;
}

bool CFpsParticleSystemSceneNode::getProjectDirection()
{
    return m_projectDirection;
}

void CFpsParticleSystemSceneNode::setProjectDirection(bool enable)
{
    m_projectDirection = enable;
}

void CFpsParticleSystemSceneNode::setSysMinLifeTime(int value)
{
    m_sysMinLifeTime = value;
}

void CFpsParticleSystemSceneNode::setSysMaxLifeTime(int value)
{
    m_sysMaxLifeTime = value;
}

void CFpsParticleSystemSceneNode::setRestartTimeMin(int value)
{
    m_restartTimeMin = value;
}

void CFpsParticleSystemSceneNode::setRestartTimeMax(int value)
{
    m_restartTimeMax = value;
}

void CFpsParticleSystemSceneNode::setStartDelay(int value)
{
    m_startDelay = value;
}

int CFpsParticleSystemSceneNode::getSysMinLifeTime()
{
    return m_sysMinLifeTime;
}

int CFpsParticleSystemSceneNode::getSysMaxLifeTime()
{
    return m_sysMaxLifeTime;
}

int CFpsParticleSystemSceneNode::getRestartTimeMin()
{
    return m_restartTimeMin;
}
