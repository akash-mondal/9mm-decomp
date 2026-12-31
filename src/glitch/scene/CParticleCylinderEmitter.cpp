#include "glitch/ps/PSConstants.h"
#include "glitch/scene/CParticleCylinderEmitter.h"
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
#include "glitch/scene/IParticleCylinderEmitter.h"



glitch::scene::CParticleCylinderEmitter::~CParticleCylinderEmitter()
{
}

glitch::scene::IParticleCylinderEmitter::~IParticleCylinderEmitter()
{
}

void glitch::scene::CParticleCylinderEmitter::setCenter(const glitch::core::vector3df &value)
{
    m_center.X = value.X;
    m_center.Y = value.Y;
    m_center.Z = value.Z;
}

void glitch::scene::CParticleCylinderEmitter::setNormal(const glitch::core::vector3df &value)
{
    m_normal.X = value.X;
    m_normal.Y = value.Y;
    m_normal.Z = value.Z;
}

void glitch::scene::CParticleCylinderEmitter::setDirection(const glitch::core::vector3df &value)
{
    m_direction.X = value.X;
    m_direction.Y = value.Y;
    m_direction.Z = value.Z;
}

int glitch::scene::CParticleCylinderEmitter::getMaxAngleDegrees() const
{
    return m_maxAngleDegrees;
}

unsigned int glitch::scene::CParticleCylinderEmitter::getMaxLifeTime() const
{
    return m_maxLifeTime;
}

unsigned int glitch::scene::CParticleCylinderEmitter::getMinLifeTime() const
{
    return m_minLifeTime;
}

const glitch::video::SColor &glitch::scene::CParticleCylinderEmitter::getMaxStartColor() const
{
    return m_maxStartColor;
}

const glitch::video::SColor &glitch::scene::CParticleCylinderEmitter::getMinStartColor() const
{
    return m_minStartColor;
}

unsigned int glitch::scene::CParticleCylinderEmitter::getMaxParticlesPerSecond() const
{
    return m_maxParticlesPerSecond;
}

unsigned int glitch::scene::CParticleCylinderEmitter::getMinParticlesPerSecond() const
{
    return m_minParticlesPerSecond;
}

const glitch::core::vector3df &glitch::scene::CParticleCylinderEmitter::getDirection() const
{
    return *&m_direction;
}

bool glitch::scene::CParticleCylinderEmitter::getOutlineOnly() const
{
    return m_outlineOnly;
}

float glitch::scene::CParticleCylinderEmitter::getLength() const
{
    return m_length;
}

float glitch::scene::CParticleCylinderEmitter::getRadius() const
{
    return m_radius;
}

const glitch::core::vector3df &glitch::scene::CParticleCylinderEmitter::getNormal() const
{
    return *&m_normal;
}

const glitch::core::vector3df &glitch::scene::CParticleCylinderEmitter::getCenter() const
{
    return m_center;
}

void glitch::scene::CParticleCylinderEmitter::setMaxStartColor(const glitch::video::SColor &value)
{
    m_maxStartColor = value;
}

void glitch::scene::CParticleCylinderEmitter::setMinStartColor(const glitch::video::SColor &value)
{
    m_minStartColor = value;
}

void glitch::scene::CParticleCylinderEmitter::setMaxParticlesPerSecond(unsigned int value)
{
    m_maxParticlesPerSecond = value;
}

void glitch::scene::CParticleCylinderEmitter::setMinParticlesPerSecond(unsigned int value)
{
    m_minParticlesPerSecond = value;
}

void glitch::scene::CParticleCylinderEmitter::setOutlineOnly(bool value)
{
    m_outlineOnly = value;
}

void glitch::scene::CParticleCylinderEmitter::setLength(float value)
{
    m_length = value;
}

void glitch::scene::CParticleCylinderEmitter::setRadius(float value)
{
    m_radius = value;
}

int glitch::scene::IParticleCylinderEmitter::getType() const
{
    return 3;
}

namespace glitch {
namespace scene {
int CParticleCylinderEmitter::emitt(unsigned int now, unsigned int timeSinceLastCall, glitch::scene::SParticle *&outArray)
{
	m_unk_58 += timeSinceLastCall;

	const unsigned int pps = (m_maxParticlesPerSecond - m_minParticlesPerSecond);
	const float perSecond = pps ? (float)m_minParticlesPerSecond + (os::Randomizer::rand() % pps) : m_minParticlesPerSecond;
	const float everyWhatMillisecond = 1000.0f / perSecond;

	if(m_unk_58 > everyWhatMillisecond)
	{
		m_unk_4.resize(0);
		unsigned int amount = (unsigned int)((m_unk_58 / everyWhatMillisecond) + 0.5f);
		m_unk_58 = 0;
		SParticle p;

		if(amount > m_maxParticlesPerSecond*2)
			amount = m_maxParticlesPerSecond * 2;

		for(unsigned int i=0; i<amount; ++i)
		{
			// Random distance from center if outline only is not true
			float distance;
			if( !m_outlineOnly )
				distance = fmodf( (float)os::Randomizer::rand(), m_radius * 1000.0f ) * 0.001f;
			else
				distance = m_radius;

			// Random direction from center
			p.m_unk_0.set(m_center.X + distance, m_center.Y, m_center.Z + distance);
			p.m_unk_0.rotateXZBy( os::Randomizer::rand() % 360, m_center );

			// Random length
			const float length = fmodf( (float)os::Randomizer::rand(), m_length * 1000.0f ) * 0.001f;

			// Random point along the cylinders length
			p.m_unk_0 += m_normal * length;

			p.m_unk_18 = now;
			p.m_unk_C = m_direction;

			if( m_maxAngleDegrees )
			{
				core::vector3df tgt = m_direction;
				tgt.rotateXYBy((os::Randomizer::rand()%(m_maxAngleDegrees*2)) - m_maxAngleDegrees, core::vector3df());
				tgt.rotateYZBy((os::Randomizer::rand()%(m_maxAngleDegrees*2)) - m_maxAngleDegrees, core::vector3df());
				tgt.rotateXZBy((os::Randomizer::rand()%(m_maxAngleDegrees*2)) - m_maxAngleDegrees, core::vector3df());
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
CParticleCylinderEmitter::CParticleCylinderEmitter(
	const glitch::core::vector3df &center,
	float radius,
	const glitch::core::vector3df &normal,
	float length,
	bool outlineOnly,
	const glitch::core::vector3df &direction,
	unsigned int minParticlesPerSecond,
	unsigned int maxParticlesPerSecond,
	const glitch::video::SColor &minStartColor,
	const glitch::video::SColor &maxStartColor,
	unsigned int lifeTimeMin,
	unsigned int lifeTimeMax,
	int maxAngleDegrees)
	: m_center(center),
	m_normal(normal),
	m_radius(radius),
	m_length(length),
	m_outlineOnly(outlineOnly),
	m_direction(direction),
	m_minParticlesPerSecond(minParticlesPerSecond),
	m_maxParticlesPerSecond(maxParticlesPerSecond),
	m_minStartColor(minStartColor),
	m_maxStartColor(maxStartColor),
	m_minLifeTime(lifeTimeMin),
	m_maxLifeTime(lifeTimeMax),
	m_unk_58(0),
	m_unk_5C(0),
	m_maxAngleDegrees(maxAngleDegrees)
{
}
}
}
