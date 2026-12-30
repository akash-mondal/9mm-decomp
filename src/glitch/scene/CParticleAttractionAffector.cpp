// Copyright (C) 2002-2008 Nikolaus Gebhardt
// This file is part of the "Irrlicht Engine", version 1.5. It is altered: changed as in the engine of the game.
// For conditions of distribution and use, see copyright notice in irrlicht.h

#include "glitch/scene/CParticleAttractionAffector.h"
#include "glitch/ps/SParticle.h"
#include "glitch/scene/SParticle.h"
#include <cfloat>
#include "glitch/irrEnums.h"
#include "glitch/irrNames.h"
#include "glitch/irrString.h"
#include "functions.h"
#include "globals.h"

namespace glitch { namespace scene {

void glitch::scene::CParticleAttractionAffector::setSpeed(float value)
{
    m_speed = value;
}

void glitch::scene::CParticleAttractionAffector::setAttract(bool value)
{
    m_attract = value;
}

void glitch::scene::CParticleAttractionAffector::setAffectX(bool value)
{
    m_affectX = value;
}

void glitch::scene::CParticleAttractionAffector::setAffectY(bool value)
{
    m_affectY = value;
}

void glitch::scene::CParticleAttractionAffector::setAffectZ(bool value)
{
    m_affectZ = value;
}

const glitch::core::vector3df &glitch::scene::CParticleAttractionAffector::getPoint() const
{
    return *&m_point;
}

float glitch::scene::CParticleAttractionAffector::getSpeed() const
{
    return m_speed;
}

bool glitch::scene::CParticleAttractionAffector::getAttract() const
{
    return m_attract;
}

bool glitch::scene::CParticleAttractionAffector::getAffectX() const
{
    return m_affectX;
}

bool glitch::scene::CParticleAttractionAffector::getAffectY() const
{
    return m_affectY;
}

bool glitch::scene::CParticleAttractionAffector::getAffectZ() const
{
    return m_affectZ;
}

void CParticleAttractionAffector::affect(unsigned int now, glitch::scene::SParticle *particlearray, unsigned int count)
{
	if( m_unk_1C == 0 )
	{
		m_unk_1C = now;
		return;
	}

	float timeDelta = ( now - m_unk_1C ) / 1000.0f;
	m_unk_1C = now;

	if( !m_enabled )
		return;

	for(unsigned int i=0; i<count; ++i)
	{
		core::vector3df direction = (m_point - particlearray[i].m_unk_0).normalize();
		direction *= m_speed * timeDelta;

		if( !m_attract )
			direction *= -1.0f;

		if( m_affectX )
			particlearray[i].m_unk_0.X += direction.X;

		if( m_affectY )
			particlearray[i].m_unk_0.Y += direction.Y;

		if( m_affectZ )
			particlearray[i].m_unk_0.Z += direction.Z;
	}
}

CParticleAttractionAffector::CParticleAttractionAffector(const glitch::core::vector3df &point, float speed, bool attract, bool affectX, bool affectY, bool affectZ)
: m_point(point), m_speed(speed), m_affectX(affectX), m_affectY(affectY),
		m_affectZ(affectZ), m_attract(attract), m_unk_1C(0)
{
}

}}

glitch::scene::CParticleAttractionAffector::~CParticleAttractionAffector()
{
}

void glitch::scene::CParticleAttractionAffector::setPoint(const glitch::core::vector3df &value)
{
    m_point.X = value.X;
    m_point.Y = value.Y;
    m_point.Z = value.Z;
}
