#include "game/CFpsParticleRotationAffector.h"
#include "game/CMemoryStream.h"
#include "game/CParticleArray.h"
#include "game/CFpsParticleBoxEmitter.h"
#include "game/IFpsParticleSystemSceneNode.h"
#include "glitch/os/Randomizer.h"

CFpsParticleRotationAffector::CFpsParticleRotationAffector(IFpsParticleSystemSceneNode *sceneNode, const glitch::core::vector3df &minSpeed, const glitch::core::vector3df &maxSpeed, const glitch::core::vector3df &pivotPoint, float startTimePercent, float endTimePercent)
    : m_fpsParticleSystemSceneNode(sceneNode), m_pivotPoint(pivotPoint), m_minSpeed(minSpeed), m_maxSpeed(maxSpeed), m_startTimePercent(startTimePercent), m_endTimePercent(endTimePercent), m_unk_44(0)
{
}

void CFpsParticleRotationAffector::affect(unsigned int lastTime, unsigned int now, CParticleArray &particles, unsigned int count)
{
    if (m_unk_44 == 0) {
        m_unk_44 = now;
        return;
    }
    m_unk_44 = now;

    if (!m_enabled)
        return;

    const glitch::core::vector3df range = m_maxSpeed - m_minSpeed;
    glitch::core::vector3df pivot = m_pivotPoint;
    if (m_fpsParticleSystemSceneNode && m_fpsParticleSystemSceneNode->getEmitter())
        pivot = pivot + m_fpsParticleSystemSceneNode->getEmitter()->getCenter();

    glitch::core::vector3df rotation;
    for (unsigned int i = 0; i != count; ++i) {
        FpsParticle &particle = particles[i];
        const unsigned int start = static_cast<unsigned int>(particle.m_startTime + (particle.m_endTime - particle.m_startTime) * m_startTimePercent);
        const unsigned int end = static_cast<unsigned int>(particle.m_startTime + (particle.m_endTime - particle.m_startTime) * m_endTimePercent);
        if (now < start || (now > end && lastTime >= end))
            continue;

        if (now == start || lastTime < start) {
            particle.m_rotationOffset = glitch::core::vector3df();
            particle.m_rotation = m_minSpeed;
            for (int axis = 0; axis < 3; ++axis) {
                if ((&range.X)[axis] != 0.0f) {
                    if ((&range.X)[axis] > 0.0f)
                        (&particle.m_rotation.X)[axis] += glitch::os::Randomizer::rand() % static_cast<int>((&range.X)[axis]);
                    else
                        (&particle.m_rotation.X)[axis] -= glitch::os::Randomizer::rand() % static_cast<int>((&range.X)[axis]);
                }
            }
            rotation = particle.m_rotation;
        }

        if (start == end)
            rotation = particle.m_rotation;
        else if (start < end)
            rotation = particle.m_rotation * (static_cast<float>((now < end ? now : end) - start) / static_cast<float>(end - start));

        rotation -= particle.m_rotationOffset;
        particle.m_rotationOffset += rotation;
        if (rotation.X != 0.0f)
            particle.m_position.rotateYZBy(rotation.X, pivot);
        if (rotation.Y != 0.0f)
            particle.m_position.rotateXZBy(rotation.Y, pivot);
        if (rotation.Z != 0.0f)
            particle.m_position.rotateXYBy(rotation.Z, pivot);
    }
}

void CFpsParticleRotationAffector::Serialize(CMemoryStream &memoryStream)
{
    memoryStream.WriteFloat(m_pivotPoint.X);
    memoryStream.WriteFloat(m_pivotPoint.Y);
    memoryStream.WriteFloat(m_pivotPoint.Z);
    memoryStream.WriteFloat(m_minSpeed.X);
    memoryStream.WriteFloat(m_minSpeed.Y);
    memoryStream.WriteFloat(m_minSpeed.Z);
    memoryStream.WriteFloat(m_maxSpeed.X);
    memoryStream.WriteFloat(m_maxSpeed.Y);
    memoryStream.WriteFloat(m_maxSpeed.Z);
    memoryStream.WriteInt(static_cast<int>(1e+02f * m_startTimePercent));
    memoryStream.WriteInt(static_cast<int>(1e+02f * m_endTimePercent));
}

int CFpsParticleRotationAffector::Deserialize(CMemoryStream &memoryStream)
{
    m_pivotPoint.X = memoryStream.ReadFloat();
    m_pivotPoint.Y = memoryStream.ReadFloat();
    m_pivotPoint.Z = memoryStream.ReadFloat();
    m_minSpeed.X = memoryStream.ReadFloat();
    m_minSpeed.Y = memoryStream.ReadFloat();
    m_minSpeed.Z = memoryStream.ReadFloat();
    m_maxSpeed.X = memoryStream.ReadFloat();
    m_maxSpeed.Y = memoryStream.ReadFloat();
    m_maxSpeed.Z = memoryStream.ReadFloat();
    m_startTimePercent = static_cast<float>(memoryStream.ReadInt()) / 1e+02f;
    int number = memoryStream.ReadInt();
    m_endTimePercent = static_cast<float>(number) / 1e+02f;
    return number;
}
