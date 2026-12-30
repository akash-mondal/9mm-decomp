#include "game/CFpsParticleBoxEmitter.h"

int CFpsParticleBoxEmitter::getMaxAngleDegreesXY() const
{
    return m_maxAngleDegreesXY;
}

int CFpsParticleBoxEmitter::getMaxAngleDegreesYZ() const
{
    return m_maxAngleDegreesYZ;
}

int CFpsParticleBoxEmitter::getMaxAngleDegreesXZ() const
{
    return m_maxAngleDegreesXZ;
}

int CFpsParticleBoxEmitter::getInitialRotMin() const
{
    return m_initialRotMin;
}

int CFpsParticleBoxEmitter::getInitialRotMax() const
{
    return m_initialRotMax;
}

void CFpsParticleBoxEmitter::Reset()
{
    m_unk_50 = 0;
}

glitch::core::vector3df CFpsParticleBoxEmitter::getCenter() const
{
    return glitch::core::vector3df(
        (m_box.MinEdge.X + m_box.MaxEdge.X) * 0.5f,
        (m_box.MinEdge.Y + m_box.MaxEdge.Y) * 0.5f,
        (m_box.MinEdge.Z + m_box.MaxEdge.Z) * 0.5f);
}
