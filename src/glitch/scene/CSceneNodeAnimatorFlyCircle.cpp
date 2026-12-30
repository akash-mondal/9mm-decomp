#include "glitch/ps/PSConstants.h"
#include "glitch/scene/CSceneNodeAnimatorFlyCircle.h"
#include "glitch/io/IAttributes.h"
#include "glitch/scene/ISceneNode.h"
#include "glitch/io/SAttributeReadWriteOptions.h"
#include <cfloat>
#include "glitch/irrEnums.h"
#include "glitch/irrNames.h"
#include "glitch/irrString.h"
#include "functions.h"
#include "globals.h"

namespace glitch {
namespace scene {
static inline core::vector3df crossProduct(const core::vector3df &a, const core::vector3df &b)
{
    return core::vector3df(a.Z * (-b.Y) + a.Y * b.Z, a.X * (-b.Z) + a.Z * b.X, a.Y * (-b.X) + a.X * b.Y);
}
}
}
namespace glitch {
namespace scene {
static inline core::vector3df crossProductFinal(const core::vector3df &a, const core::vector3df &b)
{
    return core::vector3df(a.Z * (-b.Y) + a.Y * b.Z, a.X * (-b.Z) + a.Z * b.X, (-b.X) * a.Y + b.Y * a.X);
}
}
}

glitch::scene::CSceneNodeAnimatorFlyCircle::~CSceneNodeAnimatorFlyCircle()
{
}

namespace glitch {
namespace scene {
E_SCENE_NODE_ANIMATOR_TYPE glitch::scene::CSceneNodeAnimatorFlyCircle::getType() const
{
    return static_cast<glitch::scene::E_SCENE_NODE_ANIMATOR_TYPE>(0);
}
}
}

namespace glitch {
namespace scene {
void CSceneNodeAnimatorFlyCircle::animateNode(glitch::scene::ISceneNode *node, unsigned int timeMs)
{
	if ( 0 == node )
		return;

	const float t = (timeMs-m_unk_44) * m_speed;

	node->setPosition(m_unk_C + m_radius * ((m_unk_24*cosf(t)) + (m_unk_30*sinf(t))));
}
}
}

namespace glitch {
namespace scene {
void CSceneNodeAnimatorFlyCircle::deserializeAttributes(glitch::io::IAttributes *in, glitch::io::SAttributeReadWriteOptions *options)
{
	m_unk_C = in->getVector3d("Center");
	m_radius = in->getFloat("Radius");
	m_speed = in->getFloat("Speed");
	m_unk_18 = in->getVector3d("Direction");
	m_unk_44 = 0;
	
	if (m_unk_18.equals(core::vector3df(0,0,0)))
		m_unk_18.set(0,1,0); // irrlicht 1.1 backwards compatibility
	else
		m_unk_18.normalize();
	init();
}
}
}

namespace glitch {
namespace scene {
ISceneNodeAnimator *glitch::scene::CSceneNodeAnimatorFlyCircle::createClone()
{
    glitch::scene::CSceneNodeAnimatorFlyCircle *sceneNodeAnimatorFlyCircle = new glitch::scene::CSceneNodeAnimatorFlyCircle(m_unk_44, m_unk_C, m_radius, m_speed, m_unk_18);
    return sceneNodeAnimatorFlyCircle;
}
}
}

namespace glitch {
namespace scene {
CSceneNodeAnimatorFlyCircle::CSceneNodeAnimatorFlyCircle(unsigned int time, const glitch::core::vector3df &center, float radius, float speed, const glitch::core::vector3df &direction)
: m_unk_C(center), m_unk_18(direction), m_radius(radius), m_speed(speed), m_unk_44(time)
{
	init();
}
}
}

namespace glitch {
namespace scene {
void CSceneNodeAnimatorFlyCircle::init()
{
    m_unk_18.normalize();

    if (m_unk_18.Y != 0.0f)
        m_unk_30 = crossProduct(m_unk_18, core::vector3df(50.0f, 0.0f, 0.0f)).normalize();
    else
        m_unk_30 = crossProduct(m_unk_18, core::vector3df(0.0f, 50.0f, 0.0f)).normalize();
    m_unk_24 = crossProductFinal(m_unk_18, m_unk_30).normalize();
}
}
}

namespace glitch {
namespace scene {
void CSceneNodeAnimatorFlyCircle::serializeAttributes(glitch::io::IAttributes *out, glitch::io::SAttributeReadWriteOptions *options) const
{
	out->addVector3d("Center", m_unk_C);
	out->addFloat("Radius", m_radius);
	out->addFloat("Speed", m_speed);
	out->addVector3d("Direction", m_unk_18);
}
}
}
