// Copyright (C) 2002-2008 Nikolaus Gebhardt
// This file is part of the "Irrlicht Engine", version 1.5. It is altered: changed as in the engine of the game.
// For conditions of distribution and use, see copyright notice in irrlicht.h

#include "glitch/scene/CParticleGravityAffector.h"
#include "glitch/io/IAttributes.h"
#include "glitch/scene/IParticleGravityAffector.h"
#include "glitch/io/SAttributeReadWriteOptions.h"
#include "glitch/ps/SParticle.h"
#include "glitch/scene/SParticle.h"
#include <cfloat>
#include "glitch/irrEnums.h"
#include "glitch/irrNames.h"
#include "glitch/irrString.h"
#include "functions.h"
#include "globals.h"

namespace glitch { namespace scene {

void glitch::scene::CParticleGravityAffector::setTimeForceLost(float value)
{
    m_timeForceLost = value;
}

float glitch::scene::CParticleGravityAffector::getTimeForceLost() const
{
    return m_timeForceLost;
}

const glitch::core::vector3df &glitch::scene::CParticleGravityAffector::getGravity() const
{
    return m_gravity;
}

CParticleGravityAffector::CParticleGravityAffector(const glitch::core::vector3df &gravity, unsigned int timeForceLost)
: IParticleGravityAffector(), m_timeForceLost(static_cast<float>(timeForceLost)), m_gravity(gravity)
{
}

int CParticleGravityAffector::deserializeAttributes(int startIndex, glitch::io::IAttributes *in, glitch::io::SAttributeReadWriteOptions *options)
{
	const char* name = in->getAttributeName(startIndex);

	if (!name || strcmp(name, "Gravity"))
		return startIndex; // attribute not valid

	m_gravity = in->getVector3d(startIndex);
	++startIndex;

	name = in->getAttributeName(startIndex);
	if (!name || strcmp(name, "TimeForceLost"))
		return startIndex; // attribute not valid

	m_timeForceLost = in->getFloat(startIndex);

	++startIndex;
	return startIndex;
}

void CParticleGravityAffector::affect(unsigned int now, glitch::scene::SParticle *particlearray, unsigned int count)
{
	if (!m_enabled)
		return;
	for (unsigned int i=0; i!=count; ++i)
	{
		float d = (now - particlearray[i].m_unk_18) / m_timeForceLost;
		d = d > 1.0f ? 1.0f : (d < 0.0f ? 0.0f : d);
		d = 1.0f - d;

		const core::vector3df &start = particlearray[i].m_unk_28;
		particlearray[i].m_unk_C = start + (m_gravity - start) * d;
	}
}

void CParticleGravityAffector::serializeAttributes(glitch::io::IAttributes *out, glitch::io::SAttributeReadWriteOptions *options) const
{
	out->addVector3d("Gravity", m_gravity);
	out->addFloat("TimeForceLost", m_timeForceLost);
}

}}

glitch::scene::CParticleGravityAffector::~CParticleGravityAffector()
{
}

void glitch::scene::CParticleGravityAffector::setGravity(const glitch::core::vector3df &value)
{
    m_gravity.X = value.X;
    m_gravity.Y = value.Y;
    m_gravity.Z = value.Z;
}
