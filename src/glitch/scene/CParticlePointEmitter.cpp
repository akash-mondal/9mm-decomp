#include "glitch/ps/PSConstants.h"
#include "glitch/scene/CParticlePointEmitter.h"
#include "glitch/io/IAttributes.h"
#include "glitch/os/Randomizer.h"
#include "glitch/io/SAttributeReadWriteOptions.h"
#include "glitch/ps/SParticle.h"
#include "glitch/scene/SParticle.h"
#include <cfloat>
#include "glitch/irrEnums.h"
#include "glitch/video/SColor.h"
#include "glitch/irrNames.h"
#include "glitch/irrString.h"
#include "functions.h"
#include "globals.h"



glitch::scene::CParticlePointEmitter::~CParticlePointEmitter()
{
}

void glitch::scene::CParticlePointEmitter::setDirection(const glitch::core::vector3df &value)
{
    m_direction.X = value.X;
    m_direction.Y = value.Y;
    m_direction.Z = value.Z;
}

int glitch::scene::CParticlePointEmitter::getMaxAngleDegrees() const
{
    return m_maxAngleDegrees;
}

unsigned int glitch::scene::CParticlePointEmitter::getMaxLifeTime() const
{
    return m_maxLifeTime;
}

unsigned int glitch::scene::CParticlePointEmitter::getMinLifeTime() const
{
    return m_minLifeTime;
}

const glitch::video::SColor &glitch::scene::CParticlePointEmitter::getMaxStartColor() const
{
    return m_maxStartColor;
}

const glitch::video::SColor &glitch::scene::CParticlePointEmitter::getMinStartColor() const
{
    return m_minStartColor;
}

unsigned int glitch::scene::CParticlePointEmitter::getMaxParticlesPerSecond() const
{
    return m_maxParticlesPerSecond;
}

unsigned int glitch::scene::CParticlePointEmitter::getMinParticlesPerSecond() const
{
    return m_minParticlesPerSecond;
}

const glitch::core::vector3df &glitch::scene::CParticlePointEmitter::getDirection() const
{
    return m_direction;
}

void glitch::scene::CParticlePointEmitter::setMaxStartColor(const glitch::video::SColor &value)
{
    m_maxStartColor = value;
}

void glitch::scene::CParticlePointEmitter::setMinStartColor(const glitch::video::SColor &value)
{
    m_minStartColor = value;
}

void glitch::scene::CParticlePointEmitter::setMaxParticlesPerSecond(unsigned int value)
{
    m_maxParticlesPerSecond = value;
}

void glitch::scene::CParticlePointEmitter::setMinParticlesPerSecond(unsigned int value)
{
    m_minParticlesPerSecond = value;
}

namespace glitch {
namespace scene {
CParticlePointEmitter::CParticlePointEmitter(
	const glitch::core::vector3df &direction,
	unsigned int minParticlesPerSecond,
	unsigned int maxParticlesPerSecond,
	glitch::video::SColor minStartColor,
	glitch::video::SColor maxStartColor,
	unsigned int lifeTimeMin,
	unsigned int lifeTimeMax,
	int maxAngleDegrees)
	: m_direction(direction),
	m_minParticlesPerSecond(minParticlesPerSecond),
	m_maxParticlesPerSecond(maxParticlesPerSecond),
	m_minStartColor(minStartColor),
	m_maxStartColor(maxStartColor),
	m_minLifeTime(lifeTimeMin),
	m_maxLifeTime(lifeTimeMax),
	m_maxAngleDegrees(maxAngleDegrees),
	m_unk_70(0),
	m_unk_74(0)
{
}
}
}

namespace glitch {
namespace scene {
int CParticlePointEmitter::emitt(unsigned int now, unsigned int timeSinceLastCall, glitch::scene::SParticle *&outArray)
{
	m_unk_70 += timeSinceLastCall;

	const unsigned int pps = (m_maxParticlesPerSecond - m_minParticlesPerSecond);
	const float perSecond = pps ? (float)m_minParticlesPerSecond + (os::Randomizer::rand() % pps) : m_minParticlesPerSecond;
	const float everyWhatMillisecond = 1000.0f / perSecond;

	if (m_unk_70 > everyWhatMillisecond)
	{
		m_unk_70 = 0;
		m_unk_4.m_unk_18 = now;
		m_unk_4.m_unk_C = m_direction;

		if (m_maxAngleDegrees)
		{
			core::vector3df tgt = m_direction;
			tgt.rotateXYBy((os::Randomizer::rand()%(m_maxAngleDegrees*2)) - m_maxAngleDegrees);
			tgt.rotateYZBy((os::Randomizer::rand()%(m_maxAngleDegrees*2)) - m_maxAngleDegrees);
			tgt.rotateXZBy((os::Randomizer::rand()%(m_maxAngleDegrees*2)) - m_maxAngleDegrees);
			m_unk_4.m_unk_C = tgt;
		}

		if (m_maxLifeTime - m_minLifeTime == 0)
			m_unk_4.m_unk_1C = now + m_minLifeTime;
		else
			m_unk_4.m_unk_1C = now + m_minLifeTime + (os::Randomizer::rand() % (m_maxLifeTime - m_minLifeTime));

		m_unk_4.m_unk_20 = m_minStartColor.getInterpolated(
			m_maxStartColor, (os::Randomizer::rand() % 100) / 100.0f);

		m_unk_4.m_unk_24 = m_unk_4.m_unk_20;
		m_unk_4.m_unk_28 = m_unk_4.m_unk_C;

		outArray = &m_unk_4;
		return 1;
	}

	return 0;
}
}
}

namespace glitch {
namespace scene {
int CParticlePointEmitter::deserializeAttributes(int startIndex, glitch::io::IAttributes *in, glitch::io::SAttributeReadWriteOptions *options)
{
	m_direction = in->getVector3d("Direction");
	if (m_direction.getLength() == 0)
		m_direction.set(0,0.01f,0);

	m_minParticlesPerSecond = in->getInt("MinParticlesPerSecond");
	m_maxParticlesPerSecond = in->getInt("MaxParticlesPerSecond");

	m_minParticlesPerSecond = core::max_(1u, m_minParticlesPerSecond);
	m_maxParticlesPerSecond = core::max_(m_maxParticlesPerSecond, 1u);
	m_maxParticlesPerSecond = core::min_(m_maxParticlesPerSecond, 200u);
	m_minParticlesPerSecond = core::min_(m_minParticlesPerSecond, m_maxParticlesPerSecond);

	m_minStartColor = in->getColor("MinStartColor");
	m_maxStartColor = in->getColor("MaxStartColor");
	m_minLifeTime = in->getInt("MinLifeTime");
	m_maxLifeTime = in->getInt("MaxLifeTime");
	m_maxAngleDegrees = in->getInt("MaxAngleDegrees");

	m_minLifeTime = core::max_(0u, m_minLifeTime);
	m_maxLifeTime = core::max_(m_maxLifeTime, m_minLifeTime);
	m_minLifeTime = core::min_(m_minLifeTime, m_maxLifeTime);

	return in->findAttribute("MaxAngleDegrees");
}
}
}

namespace glitch {
namespace scene {
void CParticlePointEmitter::serializeAttributes(glitch::io::IAttributes *out, glitch::io::SAttributeReadWriteOptions *options) const
{
	out->addVector3d("Direction", m_direction);
	out->addInt("MinParticlesPerSecond", m_minParticlesPerSecond);
	out->addInt("MaxParticlesPerSecond", m_maxParticlesPerSecond);
	out->addColor("MinStartColor", m_minStartColor);
	out->addColor("MaxStartColor", m_maxStartColor);
	out->addInt("MinLifeTime", m_minLifeTime);
	out->addInt("MaxLifeTime", m_maxLifeTime);
	out->addInt("MaxAngleDegrees", m_maxAngleDegrees);
}
}
}

// place unknown
glitch::scene::IParticleEmitter::~IParticleEmitter()
{
}
