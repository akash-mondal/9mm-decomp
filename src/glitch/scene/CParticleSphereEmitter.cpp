#include "glitch/ps/PSConstants.h"
#include "glitch/scene/CParticleSphereEmitter.h"
#include "glitch/os/Randomizer.h"
#include "glitch/ps/SParticle.h"
#include "glitch/scene/SParticle.h"
#include <cfloat>
#include "glitch/irrEnums.h"
#include "glitch/video/SColor.h"
#include "glitch/irrNames.h"
#include "glitch/irrString.h"
#include "functions.h"
#include "globals.h"
#include "glitch/scene/IParticleSphereEmitter.h"
#include "glitch/scene/IParticleEmitter.h"
#include "glitch/io/IAttributes.h"
#include "glitch/io/SAttributeReadWriteOptions.h"



glitch::scene::CParticleSphereEmitter::~CParticleSphereEmitter()
{
}

glitch::scene::IParticleSphereEmitter::~IParticleSphereEmitter()
{
}

glitch::scene::IParticleEmitter::~IParticleEmitter()
{
}

void glitch::scene::CParticleSphereEmitter::setDirection(const glitch::core::vector3df &value)
{
    m_direction.X = value.X;
    m_direction.Y = value.Y;
    m_direction.Z = value.Z;
}

void glitch::scene::CParticleSphereEmitter::setCenter(const glitch::core::vector3df &value)
{
    m_center.X = value.X;
    m_center.Y = value.Y;
    m_center.Z = value.Z;
}

int glitch::scene::CParticleSphereEmitter::getMaxAngleDegrees() const
{
    return m_maxAngleDegrees;
}

unsigned int glitch::scene::CParticleSphereEmitter::getMaxLifeTime() const
{
    return m_maxLifeTime;
}

unsigned int glitch::scene::CParticleSphereEmitter::getMinLifeTime() const
{
    return m_minLifeTime;
}

float glitch::scene::CParticleSphereEmitter::getRadius() const
{
    return m_radius;
}

const glitch::core::vector3df &glitch::scene::CParticleSphereEmitter::getCenter() const
{
    return m_center;
}

const glitch::video::SColor &glitch::scene::CParticleSphereEmitter::getMaxStartColor() const
{
    return m_maxStartColor;
}

const glitch::video::SColor &glitch::scene::CParticleSphereEmitter::getMinStartColor() const
{
    return m_minStartColor;
}

unsigned int glitch::scene::CParticleSphereEmitter::getMaxParticlesPerSecond() const
{
    return m_maxParticlesPerSecond;
}

unsigned int glitch::scene::CParticleSphereEmitter::getMinParticlesPerSecond() const
{
    return m_minParticlesPerSecond;
}

const glitch::core::vector3df &glitch::scene::CParticleSphereEmitter::getDirection() const
{
    return m_direction;
}

void glitch::scene::CParticleSphereEmitter::setRadius(float value)
{
    m_radius = value;
}

void glitch::scene::CParticleSphereEmitter::setMaxStartColor(const glitch::video::SColor &value)
{
    m_maxStartColor = value;
}

void glitch::scene::CParticleSphereEmitter::setMinStartColor(const glitch::video::SColor &value)
{
    m_minStartColor = value;
}

void glitch::scene::CParticleSphereEmitter::setMaxParticlesPerSecond(unsigned int value)
{
    m_maxParticlesPerSecond = value;
}

void glitch::scene::CParticleSphereEmitter::setMinParticlesPerSecond(unsigned int value)
{
    m_minParticlesPerSecond = value;
}

int glitch::scene::IParticleSphereEmitter::getType() const
{
    return 6;
}

int glitch::scene::IParticleEmitter::getType() const
{
    return 0;
}

int glitch::scene::IParticleEmitter::deserializeAttributes(int value, glitch::io::IAttributes *attributes, glitch::io::SAttributeReadWriteOptions *attributeReadWriteOptions)
{
    return 0;
}

void glitch::scene::IParticleEmitter::serializeAttributes(glitch::io::IAttributes *attributes, glitch::io::SAttributeReadWriteOptions *attributeReadWriteOptions) const
{
}

namespace glitch {
namespace scene {
int CParticleSphereEmitter::emitt(unsigned int now, unsigned int timeSinceLastCall, glitch::scene::SParticle *&outArray)
{
	m_unk_44 += timeSinceLastCall;

	const unsigned int pps = (m_maxParticlesPerSecond - m_minParticlesPerSecond);
	const float perSecond = pps ? (float)m_minParticlesPerSecond + (os::Randomizer::rand() % pps) : m_minParticlesPerSecond;
	const float everyWhatMillisecond = 1000.0f / perSecond;

	if(m_unk_44 > everyWhatMillisecond)
	{
		m_unk_4.resize(0);
		unsigned int amount = (unsigned int)((m_unk_44 / everyWhatMillisecond) + 0.5f);
		m_unk_44 = 0;
		SParticle p;

		if(amount > m_maxParticlesPerSecond*2)
			amount = m_maxParticlesPerSecond * 2;

		for(unsigned int i=0; i<amount; ++i)
		{
			// Random distance from center
			float distance = fmodf( (float)os::Randomizer::rand(), m_radius * 1000.0f ) * 0.001f;

			// Random direction from center
			p.m_unk_0.set(m_center + distance);
			p.m_unk_0.rotateXYBy( os::Randomizer::rand() % 360, m_center );
			p.m_unk_0.rotateYZBy( os::Randomizer::rand() % 360, m_center );
			p.m_unk_0.rotateXZBy( os::Randomizer::rand() % 360, m_center );

			p.m_unk_18 = now;
			p.m_unk_C = m_direction;

			if(m_maxAngleDegrees)
			{
				core::vector3df tgt = m_direction;
				tgt.rotateXYBy((os::Randomizer::rand()%(m_maxAngleDegrees*2)) - m_maxAngleDegrees);
				tgt.rotateYZBy((os::Randomizer::rand()%(m_maxAngleDegrees*2)) - m_maxAngleDegrees);
				tgt.rotateXZBy((os::Randomizer::rand()%(m_maxAngleDegrees*2)) - m_maxAngleDegrees);
				p.m_unk_C = tgt;
			}

			if(m_maxLifeTime - m_minLifeTime == 0)
				p.m_unk_1C = now + m_minLifeTime;
			else
				p.m_unk_1C = now + m_minLifeTime + (os::Randomizer::rand() % (m_maxLifeTime - m_minLifeTime));

			p.m_unk_20 = m_minStartColor.getInterpolated(
				m_maxStartColor, (os::Randomizer::rand() % 100) / 100.0f);

			p.m_unk_24 = p.m_unk_20;
			p.m_unk_28 = p.m_unk_C;

			m_unk_4.push_back(p);
		}

		outArray = (&m_unk_4[0]);

		return m_unk_4.size();
	}

	return 0;
}
}
}

namespace glitch {
namespace scene {
CParticleSphereEmitter::CParticleSphereEmitter(
	const glitch::core::vector3df &center,
	float radius,
	const glitch::core::vector3df &direction,
	unsigned int minParticlesPerSecond,
	unsigned int maxParticlesPerSecond,
	const glitch::video::SColor &minStartColor,
	const glitch::video::SColor &maxStartColor,
	unsigned int lifeTimeMin,
	unsigned int lifeTimeMax,
	int maxAngleDegrees)
	: m_center(center),
	m_radius(radius),
	m_direction(direction),
	m_minParticlesPerSecond(minParticlesPerSecond),
	m_maxParticlesPerSecond(maxParticlesPerSecond),
	m_minStartColor(minStartColor),
	m_maxStartColor(maxStartColor),
	m_minLifeTime(lifeTimeMin),
	m_maxLifeTime(lifeTimeMax),
	m_unk_44(0),
	m_unk_48(0),
	m_maxAngleDegrees(maxAngleDegrees)
{
}
}
}
