// Copyright (C) 2002-2008 Nikolaus Gebhardt
// This file is part of the "Irrlicht Engine", version 1.5. It is altered: changed as in the engine of the game.
// For conditions of distribution and use, see copyright notice in irrlicht.h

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

namespace glitch { namespace scene {

ISceneNodeAnimator *glitch::scene::CSceneNodeAnimatorFlyCircle::createClone()
{
    glitch::scene::CSceneNodeAnimatorFlyCircle *sceneNodeAnimatorFlyCircle = new glitch::scene::CSceneNodeAnimatorFlyCircle(m_unk_44, m_unk_C, m_radius, m_speed, m_unk_18);
    return sceneNodeAnimatorFlyCircle;
}

E_SCENE_NODE_ANIMATOR_TYPE glitch::scene::CSceneNodeAnimatorFlyCircle::getType() const
{
    return static_cast<glitch::scene::E_SCENE_NODE_ANIMATOR_TYPE>(0);
}

void CSceneNodeAnimatorFlyCircle::animateNode(glitch::scene::ISceneNode *node, unsigned int timeMs)
{
	if ( 0 == node )
		return;

	const float t = (timeMs-m_unk_44) * m_speed;

	node->setPosition(m_unk_C + m_radius * ((m_unk_24*cosf(t)) + (m_unk_30*sinf(t))));
}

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

CSceneNodeAnimatorFlyCircle::CSceneNodeAnimatorFlyCircle(unsigned int time, const glitch::core::vector3df &center, float radius, float speed, const glitch::core::vector3df &direction)
: m_unk_C(center), m_unk_18(direction), m_radius(radius), m_speed(speed), m_unk_44(time)
{
	init();
}

void CSceneNodeAnimatorFlyCircle::init()
{
	m_unk_18.normalize();

	if (m_unk_18.Y != 0)
		m_unk_30 = core::vector3df(50,0,0).crossProduct(m_unk_18).normalize();
	else
		m_unk_30 = core::vector3df(0,50,0).crossProduct(m_unk_18).normalize();
	m_unk_24 = m_unk_30.crossProduct(m_unk_18).normalize();
}

void CSceneNodeAnimatorFlyCircle::serializeAttributes(glitch::io::IAttributes *out, glitch::io::SAttributeReadWriteOptions *options) const
{
	out->addVector3d("Center", m_unk_C);
	out->addFloat("Radius", m_radius);
	out->addFloat("Speed", m_speed);
	out->addVector3d("Direction", m_unk_18);
}

}}

glitch::scene::CSceneNodeAnimatorFlyCircle::~CSceneNodeAnimatorFlyCircle()
{
}
