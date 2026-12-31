// Copyright (C) 2002-2008 Nikolaus Gebhardt
// This file is part of the "Irrlicht Engine", version 1.5. It is altered: changed as in the engine of the game.
// For conditions of distribution and use, see copyright notice in irrlicht.h

#include "glitch/scene/CParticleRingEmitter.h"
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

namespace glitch { namespace scene {

int CParticleRingEmitter::emitt(unsigned int now, unsigned int timeSinceLastCall, glitch::scene::SParticle *&outArray)
{
	m_unk_48 += timeSinceLastCall;

	unsigned int pps = (m_maxParticlesPerSecond - m_minParticlesPerSecond);
	float perSecond = pps ? (float)m_minParticlesPerSecond + (os::Randomizer::rand() % pps) : m_minParticlesPerSecond;
	float everyWhatMillisecond = 1000.0f / perSecond;

	if(m_unk_48 > everyWhatMillisecond)
	{
		m_unk_4.resize(0);
		unsigned int amount = (unsigned int)((m_unk_48 / everyWhatMillisecond) + 0.5f);
		m_unk_48 = 0;
		SParticle p;

		if(amount > m_maxParticlesPerSecond*2)
			amount = m_maxParticlesPerSecond * 2;

		for(unsigned int i=0; i<amount; ++i)
		{
			float distance = fmodf( (float)os::Randomizer::rand(), m_ringThickness * 0.5f * 1000.0f ) * 0.001f;
			int plusMinus = os::Randomizer::rand() % 2;
			if( plusMinus )
				distance *= -1.0f;
			distance += m_radius;

			p.m_unk_0.set(m_center.X + distance, m_center.Y, m_center.Z + distance);
			p.m_unk_0.rotateXZBy( ( os::Randomizer::rand() % 3600 ) * 0.1f, m_center );

			p.m_unk_18 = now;
			p.m_unk_C = m_direction;

			if(m_maxAngleDegrees)
			{
				core::vector3df tgt = m_direction;
				tgt.rotateXYBy((os::Randomizer::rand()%(m_maxAngleDegrees*2)) - m_maxAngleDegrees, m_center );
				tgt.rotateYZBy((os::Randomizer::rand()%(m_maxAngleDegrees*2)) - m_maxAngleDegrees, m_center );
				tgt.rotateXZBy((os::Randomizer::rand()%(m_maxAngleDegrees*2)) - m_maxAngleDegrees, m_center );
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

CParticleRingEmitter::CParticleRingEmitter(
	const glitch::core::vector3df &center,
	float radius,
	float ringThickness,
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
	m_ringThickness(ringThickness),
	m_direction(direction),
	m_minParticlesPerSecond(minParticlesPerSecond),
	m_maxParticlesPerSecond(maxParticlesPerSecond),
	m_minStartColor(minStartColor),
	m_maxStartColor(maxStartColor),
	m_minLifeTime(lifeTimeMin),
	m_maxLifeTime(lifeTimeMax),
	m_unk_48(0),
	m_unk_4C(0),
	m_maxAngleDegrees(maxAngleDegrees)
{
}

}}

glitch::scene::CParticleRingEmitter::~CParticleRingEmitter()
{
}
