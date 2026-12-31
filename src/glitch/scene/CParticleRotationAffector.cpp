#include "glitch/ps/PSConstants.h"
#include "glitch/scene/CParticleRotationAffector.h"
#include "glitch/ps/SParticle.h"
#include "glitch/scene/SParticle.h"
#include <cfloat>
#include "glitch/irrEnums.h"
#include "glitch/irrNames.h"
#include "glitch/irrString.h"
#include "functions.h"
#include "globals.h"
#include "glitch/scene/IParticleRotationAffector.h"



glitch::scene::CParticleRotationAffector::~CParticleRotationAffector()
{
}

glitch::scene::IParticleRotationAffector::~IParticleRotationAffector()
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

namespace glitch {
namespace scene {
const glitch::core::vector3df &glitch::scene::CParticleRotationAffector::getSpeed() const
{
    return m_speed;
}
}
}

namespace glitch {
namespace scene {
const glitch::core::vector3df &glitch::scene::CParticleRotationAffector::getPivotPoint() const
{
    return *&m_pivotPoint;
}
}
}

int glitch::scene::IParticleRotationAffector::getType() const
{
    return 4;
}

namespace glitch {
namespace scene {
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
}
}

namespace glitch {
namespace scene {
CParticleRotationAffector::CParticleRotationAffector(const glitch::core::vector3df &speed, const glitch::core::vector3df &pivotPoint)
: m_pivotPoint(pivotPoint), m_speed(speed), m_unk_20(0)
{
}
}
}

// place unknown
glitch::scene::IParticleAffector::~IParticleAffector()
{
}
