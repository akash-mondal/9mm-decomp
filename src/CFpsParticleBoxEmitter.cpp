#include "game/CFpsParticleBoxEmitter.h"
#include "game/IFpsParticleBoxEmitter.h"
#include "game/IFpsParticleEmitter.h"
#include "game/CMemoryStream.h"

static inline unsigned int floatToUInt(float value)
{
    if (value <= 0.0f)
        return 0u;
    if (value >= 4294967296.0f)
        return 0xffffffffu;
    return static_cast<unsigned int>(value);
}

glitch::core::vector3df CFpsParticleBoxEmitter::getCenter() const
{
    return glitch::core::vector3df(
        (m_box.MinEdge.X + m_box.MaxEdge.X) * 0.5f,
        (m_box.MinEdge.Y + m_box.MaxEdge.Y) * 0.5f,
        (m_box.MinEdge.Z + m_box.MaxEdge.Z) * 0.5f);
}

void CFpsParticleBoxEmitter::Reset()
{
    m_unk_50 = 0;
}

int CFpsParticleBoxEmitter::getInitialRotMax() const
{
    return m_initialRotMax;
}

int CFpsParticleBoxEmitter::getInitialRotMin() const
{
    return m_initialRotMin;
}

int CFpsParticleBoxEmitter::getMaxAngleDegreesXZ() const
{
    return m_maxAngleDegreesXZ;
}

int CFpsParticleBoxEmitter::getMaxAngleDegreesYZ() const
{
    return m_maxAngleDegreesYZ;
}

int CFpsParticleBoxEmitter::getMaxAngleDegreesXY() const
{
    return m_maxAngleDegreesXY;
}

unsigned int CFpsParticleBoxEmitter::getMaxLifeTime() const
{
    return m_maxLifeTime;
}

unsigned int CFpsParticleBoxEmitter::getMinLifeTime() const
{
    return m_minLifeTime;
}

const glitch::core::aabbox3df &CFpsParticleBoxEmitter::getBox() const
{
    return m_box;
}

void CFpsParticleBoxEmitter::setInitialRotMax(int value)
{
    m_initialRotMax = value;
}

void CFpsParticleBoxEmitter::setInitialRotMin(int value)
{
    m_initialRotMin = value;
}

void CFpsParticleBoxEmitter::setMaxAngleDegreesXZ(int value)
{
    m_maxAngleDegreesXZ = value;
}

void CFpsParticleBoxEmitter::setMaxAngleDegreesYZ(int value)
{
    m_maxAngleDegreesYZ = value;
}

void CFpsParticleBoxEmitter::setMaxAngleDegreesXY(int value)
{
    m_maxAngleDegreesXY = value;
}

void CFpsParticleBoxEmitter::setMaxLifeTime(unsigned int value)
{
    m_maxLifeTime = value;
}

void CFpsParticleBoxEmitter::setMinLifeTime(unsigned int value)
{
    m_minLifeTime = value;
}

const glitch::video::SColor &CFpsParticleBoxEmitter::getMaxStartColor() const
{
    return m_maxStartColor;
}

const glitch::video::SColor &CFpsParticleBoxEmitter::getMinStartColor() const
{
    return m_minStartColor;
}

int CFpsParticleBoxEmitter::getSizeVariation() const
{
    return m_sizeVariation;
}

unsigned int CFpsParticleBoxEmitter::getParticleHeight() const
{
    return m_particleHeight;
}

unsigned int CFpsParticleBoxEmitter::getParticleWidth() const
{
    return m_particleWidth;
}

unsigned int CFpsParticleBoxEmitter::getMaxParticlesPerSecond() const
{
    return m_maxParticlesPerSecond;
}

unsigned int CFpsParticleBoxEmitter::getMinParticlesPerSecond() const
{
    return m_minParticlesPerSecond;
}

unsigned int CFpsParticleBoxEmitter::getSpeedVariation() const
{
    return m_speedVariation;
}

const glitch::core::vector3df &CFpsParticleBoxEmitter::getDirection() const
{
    return m_direction;
}

void CFpsParticleBoxEmitter::setMaxStartColor(const glitch::video::SColor &color)
{
    m_maxStartColor = color;
}

void CFpsParticleBoxEmitter::setMinStartColor(const glitch::video::SColor &color)
{
    m_minStartColor = color;
}

void CFpsParticleBoxEmitter::setSizeVariation(int variation)
{
    m_sizeVariation = variation;
}

void CFpsParticleBoxEmitter::setParticleHeight(unsigned int height)
{
    m_particleHeight = height;
}

void CFpsParticleBoxEmitter::setParticleWidth(unsigned int width)
{
    m_particleWidth = width;
}

void CFpsParticleBoxEmitter::setMaxParticlesPerSecond(unsigned int particlesPerSecond)
{
    m_maxParticlesPerSecond = particlesPerSecond;
}

void CFpsParticleBoxEmitter::setMinParticlesPerSecond(unsigned int particlesPerSecond)
{
    m_minParticlesPerSecond = particlesPerSecond;
}

void CFpsParticleBoxEmitter::setSpeedVariation(unsigned int speedVariation)
{
    m_speedVariation = speedVariation;
}

int IFpsParticleBoxEmitter::getType() const
{
    return 0;
}

void IFpsParticleEmitter::Reset()
{
}

int IFpsParticleEmitter::getType() const
{
    return 0;
}

bool IFpsParticleEmitter::deserializeAttributes(int, glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions *)
{
    return false;
}

void IFpsParticleEmitter::serializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions *) const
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

    m_particleWidth = floatToUInt(stream.ReadFloat());
    m_particleHeight = floatToUInt(stream.ReadFloat());
    m_sizeVariation = stream.ReadInt();

    int minColor = stream.ReadInt();
    m_minStartColor.Alpha = static_cast<unsigned char>(minColor >> 24);
    m_minStartColor.Red = static_cast<unsigned char>((static_cast<unsigned int>(minColor) >> 16) & 0xff);
    m_minStartColor.Green = static_cast<unsigned char>((static_cast<unsigned int>(minColor) & 0xff00) >> 8);
    m_minStartColor.Blue = static_cast<unsigned char>(minColor);

    int maxColor = stream.ReadInt();
    m_maxStartColor.Alpha = static_cast<unsigned char>(maxColor >> 24);
    m_maxStartColor.Red = static_cast<unsigned char>((static_cast<unsigned int>(maxColor) >> 16) & 0xff);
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


CFpsParticleBoxEmitter::~CFpsParticleBoxEmitter()
{
}

IFpsParticleBoxEmitter::~IFpsParticleBoxEmitter()
{
}

IFpsParticleEmitter::~IFpsParticleEmitter()
{
}