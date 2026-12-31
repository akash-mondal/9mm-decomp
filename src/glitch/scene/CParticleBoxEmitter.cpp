// Copyright (C) 2002-2008 Nikolaus Gebhardt
// This file is part of the "Irrlicht Engine", version 1.5. It is altered: changed as in the engine of the game.
// For conditions of distribution and use, see copyright notice in irrlicht.h

#include "glitch/scene/CParticleBoxEmitter.h"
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

namespace glitch { namespace scene {

int CParticleBoxEmitter::emitt(unsigned int now, unsigned int timeSinceLastCall, glitch::scene::SParticle *&outArray)
{
	m_unk_4C += timeSinceLastCall;

	const unsigned int pps = (m_maxParticlesPerSecond - m_minParticlesPerSecond);
	const float perSecond = pps ? (float)m_minParticlesPerSecond + (os::Randomizer::rand() % pps) : m_minParticlesPerSecond;
	const float everyWhatMillisecond = 1000.0f / perSecond;

	if (m_unk_4C > everyWhatMillisecond)
	{
		m_unk_4.resize(0);
		unsigned int amount = (unsigned int)((m_unk_4C / everyWhatMillisecond) + 0.5f);
		m_unk_4C = 0;
		SParticle p;
		const core::vector3df& extent = m_box.getExtent();

		if (amount > m_maxParticlesPerSecond*2)
			amount = m_maxParticlesPerSecond * 2;

		for (unsigned int i=0; i<amount; ++i)
		{
			p.m_unk_0.X = m_box.MinEdge.X + fmodf((float)os::Randomizer::rand(), extent.X);
			p.m_unk_0.Y = m_box.MinEdge.Y + fmodf((float)os::Randomizer::rand(), extent.Y);
			p.m_unk_0.Z = m_box.MinEdge.Z + fmodf((float)os::Randomizer::rand(), extent.Z);

			p.m_unk_18 = now;
			p.m_unk_C = m_direction;

			if (m_maxAngleDegrees)
			{
				core::vector3df tgt = m_direction;
				tgt.rotateXYBy((os::Randomizer::rand()%(m_maxAngleDegrees*2)) - m_maxAngleDegrees);
				tgt.rotateYZBy((os::Randomizer::rand()%(m_maxAngleDegrees*2)) - m_maxAngleDegrees);
				tgt.rotateXZBy((os::Randomizer::rand()%(m_maxAngleDegrees*2)) - m_maxAngleDegrees);
				p.m_unk_C = tgt;
			}

			if (m_maxLifeTime - m_minLifeTime == 0)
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

CParticleBoxEmitter::CParticleBoxEmitter(
	const glitch::core::aabbox3df &box,
	const glitch::core::vector3df &direction,
	unsigned int minParticlesPerSecond,
	unsigned int maxParticlesPerSecond,
	glitch::video::SColor minStartColor,
	glitch::video::SColor maxStartColor,
	unsigned int lifeTimeMin,
	unsigned int lifeTimeMax,
	int maxAngleDegrees)
	: m_box(box),
	m_direction(direction),
	m_minParticlesPerSecond(minParticlesPerSecond),
	m_maxParticlesPerSecond(maxParticlesPerSecond),
	m_minStartColor(minStartColor),
	m_maxStartColor(maxStartColor),
	m_minLifeTime(lifeTimeMin),
	m_maxLifeTime(lifeTimeMax),
	m_unk_4C(0),
	m_unk_50(0),
	m_maxAngleDegrees(maxAngleDegrees)
{
}

int CParticleBoxEmitter::deserializeAttributes(int startIndex, glitch::io::IAttributes *in, glitch::io::SAttributeReadWriteOptions *options)
{
	// read data and correct input values here

	core::vector3df b = in->getVector3d("Box");

	if (b.X <= 0)
		b.X = 1.0f;
	if (b.Y <= 0)
		b.Y = 1.0f;
	if (b.Z <= 0)
		b.Z = 1.0f;

	m_box.MinEdge.X = -b.X;
	m_box.MinEdge.Y = -b.Y;
	m_box.MinEdge.Z = -b.Z;
	m_box.MaxEdge.X = b.X;
	m_box.MaxEdge.Y = b.Y;
	m_box.MaxEdge.Z = b.Z;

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

void CParticleBoxEmitter::serializeAttributes(glitch::io::IAttributes *out, glitch::io::SAttributeReadWriteOptions *options) const
{
	core::vector3df b = m_box.getExtent();
	b *= 0.5f;
	out->addVector3d("Box", b);
	out->addVector3d("Direction", m_direction);
	out->addInt("MinParticlesPerSecond", m_minParticlesPerSecond);
	out->addInt("MaxParticlesPerSecond", m_maxParticlesPerSecond);
	out->addColor("MinStartColor", m_minStartColor);
	out->addColor("MaxStartColor", m_maxStartColor);
	out->addInt("MinLifeTime", m_minLifeTime);
	out->addInt("MaxLifeTime", m_maxLifeTime);
	out->addInt("MaxAngleDegrees", m_maxAngleDegrees);
}

}}

glitch::scene::CParticleBoxEmitter::~CParticleBoxEmitter()
{
}
