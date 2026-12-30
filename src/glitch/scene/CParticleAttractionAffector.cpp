#include "glitch/ps/PSConstants.h"
#include "glitch/scene/CParticleAttractionAffector.h"
#include "glitch/ps/SParticle.h"
#include "glitch/scene/SParticle.h"
#include <cfloat>
#include "glitch/irrEnums.h"
#include "glitch/irrNames.h"
#include "glitch/irrString.h"
#include "functions.h"
#include "globals.h"
#include "glitch/scene/IParticleAttractionAffector.h"



glitch::scene::CParticleAttractionAffector::~CParticleAttractionAffector()
{
}

glitch::scene::IParticleAttractionAffector::~IParticleAttractionAffector()
{
}

void glitch::scene::CParticleAttractionAffector::setPoint(const glitch::core::vector3df &value)
{
    m_point.X = value.X;
    m_point.Y = value.Y;
    m_point.Z = value.Z;
}

namespace glitch {
namespace scene {
bool glitch::scene::CParticleAttractionAffector::getAffectZ() const
{
    return m_affectZ;
}
}
}

namespace glitch {
namespace scene {
bool glitch::scene::CParticleAttractionAffector::getAffectY() const
{
    return m_affectY;
}
}
}

namespace glitch {
namespace scene {
bool glitch::scene::CParticleAttractionAffector::getAffectX() const
{
    return m_affectX;
}
}
}

namespace glitch {
namespace scene {
bool glitch::scene::CParticleAttractionAffector::getAttract() const
{
    return m_attract;
}
}
}

namespace glitch {
namespace scene {
float glitch::scene::CParticleAttractionAffector::getSpeed() const
{
    return m_speed;
}
}
}

namespace glitch {
namespace scene {
const glitch::core::vector3df &glitch::scene::CParticleAttractionAffector::getPoint() const
{
    return *&m_point;
}
}
}

namespace glitch {
namespace scene {
void glitch::scene::CParticleAttractionAffector::setAffectZ(bool value)
{
    m_affectZ = value;
}
}
}

namespace glitch {
namespace scene {
void glitch::scene::CParticleAttractionAffector::setAffectY(bool value)
{
    m_affectY = value;
}
}
}

namespace glitch {
namespace scene {
void glitch::scene::CParticleAttractionAffector::setAffectX(bool value)
{
    m_affectX = value;
}
}
}

namespace glitch {
namespace scene {
void glitch::scene::CParticleAttractionAffector::setAttract(bool value)
{
    m_attract = value;
}
}
}

namespace glitch {
namespace scene {
void glitch::scene::CParticleAttractionAffector::setSpeed(float value)
{
    m_speed = value;
}
}
}

int glitch::scene::IParticleAttractionAffector::getType() const
{
    return 1;
}

namespace glitch {
namespace scene {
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
}
}

namespace glitch {
namespace scene {
CParticleAttractionAffector::CParticleAttractionAffector(const glitch::core::vector3df &point, float speed, bool attract, bool affectX, bool affectY, bool affectZ)
: m_point(point), m_speed(speed), m_affectX(affectX), m_affectY(affectY),
		m_affectZ(affectZ), m_attract(attract), m_unk_1C(0)
{
}
}
}
