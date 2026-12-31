// Copyright (C) 2002-2008 Nikolaus Gebhardt
// This file is part of the "Irrlicht Engine", version 1.5. It is altered: changed as in the engine of the game.
// For conditions of distribution and use, see copyright notice in irrlicht.h

#include "glitch/scene/CParticleRotationAffector.h"
#include "glitch/ps/SParticle.h"
#include "glitch/scene/SParticle.h"
#include <cfloat>
#include "glitch/irrEnums.h"
#include "glitch/irrNames.h"
#include "glitch/irrString.h"
#include "functions.h"
#include "globals.h"

namespace glitch { namespace scene {

const glitch::core::vector3df &glitch::scene::CParticleRotationAffector::getPivotPoint() const
{
    return *&m_pivotPoint;
}

const glitch::core::vector3df &glitch::scene::CParticleRotationAffector::getSpeed() const
{
    return m_speed;
}

void CParticleRotationAffector::affect(unsigned int now, glitch::scene::SParticle *particlearray, unsigned int count)
{
	if( m_unk_20 == 0 )
	{
		m_unk_20 = now;
		return;
	}

	float timeDelta = ( now - m_unk_20 ) / 1000.0f;
	m_unk_20 = now;

	if( !m_enabled )
		return;

	for(unsigned int i=0; i<count; ++i)
	{
		if( m_speed.X != 0.0f )
			particlearray[i].m_unk_0.rotateYZBy( timeDelta * m_speed.X, m_pivotPoint );

		if( m_speed.Y != 0.0f )
			particlearray[i].m_unk_0.rotateXZBy( timeDelta * m_speed.Y, m_pivotPoint );

		if( m_speed.Z != 0.0f )
			particlearray[i].m_unk_0.rotateXYBy( timeDelta * m_speed.Z, m_pivotPoint );
	}
}

CParticleRotationAffector::CParticleRotationAffector(const glitch::core::vector3df &speed, const glitch::core::vector3df &pivotPoint)
: m_pivotPoint(pivotPoint), m_speed(speed), m_unk_20(0)
{
}

}}

glitch::scene::CParticleRotationAffector::~CParticleRotationAffector()
{
}

void glitch::scene::CParticleRotationAffector::setPivotPoint(const glitch::core::vector3df &value)
{
    m_pivotPoint.X = value.X;
    m_pivotPoint.Y = value.Y;
    m_pivotPoint.Z = value.Z;
}

void glitch::scene::CParticleRotationAffector::setSpeed(const glitch::core::vector3df &value)
{
    m_speed.X = value.X;
    m_speed.Y = value.Y;
    m_speed.Z = value.Z;
}

// inline in the header of the interface
glitch::scene::IParticleAffector::~IParticleAffector()
{
}
