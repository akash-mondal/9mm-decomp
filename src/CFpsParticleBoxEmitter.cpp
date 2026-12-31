#include "glitch/ps/PSConstants.h"
#include "game/CFpsParticleBoxEmitter.h"
#include "game/CMemoryStream.h"
#include "game/CParticleArray.h"
#include "glitch/os/Randomizer.h"



CFpsParticleBoxEmitter::~CFpsParticleBoxEmitter()
{
}

void CFpsParticleBoxEmitter::Serialize(CMemoryStream &stream)
{
    glitch::core::vector3df center = m_box.getCenter();
    stream.WriteFloat(center.X);
    stream.WriteFloat(center.Y);
    stream.WriteFloat(center.Z);

    glitch::core::vector3df extent = m_box.getExtent();
    stream.WriteFloat(extent.X);
    stream.WriteFloat(extent.Y);
    stream.WriteFloat(extent.Z);

    stream.WriteFloat(m_direction.X);
    stream.WriteFloat(m_direction.Y);
    stream.WriteFloat(m_direction.Z);
    stream.WriteInt(static_cast<int>(m_speedVariation));
    stream.WriteInt(static_cast<int>(m_minParticlesPerSecond));
    stream.WriteInt(static_cast<int>(m_maxParticlesPerSecond));
    stream.WriteFloat(static_cast<float>(m_particleWidth));
    stream.WriteFloat(static_cast<float>(m_particleHeight));
    stream.WriteInt(m_sizeVariation);

    unsigned int minColor = (static_cast<unsigned int>(m_minStartColor.Alpha) << 24)
        | (static_cast<unsigned int>(m_minStartColor.Red) << 16)
        | (static_cast<unsigned int>(m_minStartColor.Green) << 8)
        | static_cast<unsigned int>(m_minStartColor.Blue);
    stream.WriteInt(static_cast<int>(minColor));

    unsigned int maxColor = (static_cast<unsigned int>(m_maxStartColor.Alpha) << 24)
        | (static_cast<unsigned int>(m_maxStartColor.Red) << 16)
        | (static_cast<unsigned int>(m_maxStartColor.Green) << 8)
        | static_cast<unsigned int>(m_maxStartColor.Blue);
    stream.WriteInt(static_cast<int>(maxColor));

    stream.WriteInt(static_cast<int>(m_minLifeTime));
    stream.WriteInt(static_cast<int>(m_maxLifeTime));
    stream.WriteInt(m_maxAngleDegreesXY);
    stream.WriteInt(m_maxAngleDegreesYZ);
    stream.WriteInt(m_maxAngleDegreesXZ);
    stream.WriteInt(m_initialRotMin);
    stream.WriteInt(m_initialRotMax);
}

void CFpsParticleBoxEmitter::Deserialize(CMemoryStream &stream)
{
    float centerZ, centerY, centerX;
    float sizeZ, sizeY, sizeX;
    centerX = stream.ReadFloat();
    centerY = stream.ReadFloat();
    centerZ = stream.ReadFloat();
    sizeX = stream.ReadFloat();
    sizeY = stream.ReadFloat();
    sizeZ = stream.ReadFloat();

    float halfZ = sizeZ * 0.5f;
    float halfY = sizeY * 0.5f;
    float halfX = sizeX * 0.5f;
    m_box.MinEdge.X = centerX - halfX;
    m_box.MinEdge.Y = centerY - halfY;
    m_box.MinEdge.Z = centerZ - halfZ;
    m_box.MaxEdge.X = centerX + halfX;
    m_box.MaxEdge.Y = centerY + halfY;
    m_box.MaxEdge.Z = centerZ + halfZ;

    m_direction.X = stream.ReadFloat();
    m_direction.Y = stream.ReadFloat();
    m_direction.Z = stream.ReadFloat();
    m_speedVariation = static_cast<unsigned int>(stream.ReadInt());
    m_minParticlesPerSecond = static_cast<unsigned int>(stream.ReadInt());
    m_maxParticlesPerSecond = static_cast<unsigned int>(stream.ReadInt());

    m_particleWidth = static_cast<unsigned int>(stream.ReadFloat());
    m_particleHeight = static_cast<unsigned int>(stream.ReadFloat());
    m_sizeVariation = stream.ReadInt();

    int minColor = stream.ReadInt();
    m_minStartColor.Alpha = static_cast<unsigned char>(minColor >> 24);
    m_minStartColor.Red = (minColor & 0xff0000) >> 16;
    m_minStartColor.Green = static_cast<unsigned char>((static_cast<unsigned int>(minColor) & 0xff00) >> 8);
    m_minStartColor.Blue = static_cast<unsigned char>(minColor);

    int maxColor = stream.ReadInt();
    m_maxStartColor.Alpha = static_cast<unsigned char>(maxColor >> 24);
    m_maxStartColor.Red = (maxColor & 0xff0000) >> 16;
    m_maxStartColor.Green = static_cast<unsigned char>((static_cast<unsigned int>(maxColor) & 0xff00) >> 8);
    m_maxStartColor.Blue = static_cast<unsigned char>(maxColor);

    m_minLifeTime = static_cast<unsigned int>(stream.ReadInt());
    m_maxLifeTime = static_cast<unsigned int>(stream.ReadInt());
    m_maxAngleDegreesXY = stream.ReadInt();
    m_maxAngleDegreesYZ = stream.ReadInt();
    m_maxAngleDegreesXZ = stream.ReadInt();
    m_initialRotMin = stream.ReadInt();
    m_initialRotMax = stream.ReadInt();
}

unsigned int CFpsParticleBoxEmitter::emitt(unsigned int now, unsigned int elapsed, CParticleArray &particles, glitch::video::E_ORIENTATION)
{
    m_unk_50 += elapsed;

    const unsigned int range = m_maxParticlesPerSecond - m_minParticlesPerSecond;
    const float perSecond = range != 0 ? static_cast<float>(m_minParticlesPerSecond) + (glitch::os::Randomizer::rand() % range) : m_minParticlesPerSecond;
    const float interval = 1000.0f / perSecond;
    unsigned int emitted = 0;
    if (m_unk_50 > interval) {
        unsigned int amount = static_cast<unsigned int>(m_unk_50 / interval + 0.5f);
        m_unk_50 = 0;
        const glitch::core::vector3df extent = m_box.getExtent();
        if (amount > m_maxParticlesPerSecond * 2)
            amount = m_maxParticlesPerSecond * 2;
        if (amount > particles.getAvailable())
            amount = particles.getAvailable();

        for (unsigned int i = 0; i != amount; ++i) {
            FpsParticle &particle = particles.addNew();
            particle.m_position.X = m_box.MinEdge.X + fmodf(glitch::os::Randomizer::rand(), extent.X);
            particle.m_position.Y = m_box.MinEdge.Y + fmodf(glitch::os::Randomizer::rand(), extent.Y);
            particle.m_position.Z = m_box.MinEdge.Z + fmodf(glitch::os::Randomizer::rand(), extent.Z);
            particle.m_startTime = now;
            particle.m_direction = m_direction;
            particle.m_width = m_particleWidth;
            particle.m_height = m_particleHeight;
            particle.m_angle = 0.0f;

            const int rotationRange = m_initialRotMax - m_initialRotMin;
            particle.m_unk_80 = m_initialRotMin;
            if (rotationRange != 0)
                particle.m_unk_80 = m_initialRotMin + glitch::os::Randomizer::rand() % rotationRange;

            if (m_sizeVariation != 0) {
                const int variation = glitch::os::Randomizer::rand() % (m_sizeVariation * 2) - m_sizeVariation;
                particle.m_width += particle.m_width * variation / 100.0f;
                particle.m_height += particle.m_height * variation / 100.0f;
            }

            glitch::core::vector3df direction = m_direction;
            if (m_maxAngleDegreesXY != 0)
                direction.rotateXYBy(glitch::os::Randomizer::rand() % (m_maxAngleDegreesXY * 2) - m_maxAngleDegreesXY, glitch::core::vector3df());
            if (m_maxAngleDegreesYZ != 0)
                direction.rotateYZBy(glitch::os::Randomizer::rand() % (m_maxAngleDegreesYZ * 2) - m_maxAngleDegreesYZ, glitch::core::vector3df());
            if (m_maxAngleDegreesXZ != 0)
                direction.rotateXZBy(glitch::os::Randomizer::rand() % (m_maxAngleDegreesXZ * 2) - m_maxAngleDegreesXZ, glitch::core::vector3df());
            particle.m_direction = direction;

            if (m_maxLifeTime == m_minLifeTime)
                particle.m_endTime = now + m_minLifeTime;
            else
                particle.m_endTime = now + m_minLifeTime + glitch::os::Randomizer::rand() % (m_maxLifeTime - m_minLifeTime);

            particle.m_color = m_minStartColor.getInterpolated(m_maxStartColor, (glitch::os::Randomizer::rand() % 100) / 100.0f);
            particle.m_startColor = particle.m_color;

            if (m_speedVariation != 0)
                particle.m_direction += particle.m_direction * ((glitch::os::Randomizer::rand() % m_speedVariation) / 100.0f);
            particle.m_startDirection = particle.m_direction;
        }
        emitted = amount;
    }
    return emitted;
}

// place unknown
CFpsParticleBoxEmitter::CFpsParticleBoxEmitter(const glitch::core::aabbox3df &box, const glitch::core::vector3df &direction, unsigned int speedVariation, unsigned int minParticlesPerSecond, unsigned int maxParticlesPerSecond, float particleWidth, float particleHeight, int sizeVariation, glitch::video::SColor minStartColor, glitch::video::SColor maxStartColor, unsigned int minLifeTime, unsigned int maxLifeTime, int maxAngleDegreesXY, int maxAngleDegreesYZ, int maxAngleDegreesXZ, int initialRotMin, int initialRotMax)
    : m_box(box), m_direction(direction), m_speedVariation(speedVariation), m_minParticlesPerSecond(minParticlesPerSecond), m_maxParticlesPerSecond(maxParticlesPerSecond), m_particleWidth(static_cast<unsigned int>(particleWidth)), m_particleHeight(static_cast<unsigned int>(particleHeight)), m_sizeVariation(sizeVariation), m_minStartColor(minStartColor), m_maxStartColor(maxStartColor), m_minLifeTime(minLifeTime), m_maxLifeTime(maxLifeTime), m_unk_50(0), m_unk_54(0), m_maxAngleDegreesXY(maxAngleDegreesXY), m_maxAngleDegreesYZ(maxAngleDegreesYZ), m_maxAngleDegreesXZ(maxAngleDegreesXZ), m_initialRotMin(initialRotMin), m_initialRotMax(initialRotMax)
{
}
