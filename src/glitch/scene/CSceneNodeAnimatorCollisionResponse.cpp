// Copyright (C) 2002-2008 Nikolaus Gebhardt
// This file is part of the "Irrlicht Engine", version 1.5. It is altered: changed as in the engine of the game.
// For conditions of distribution and use, see copyright notice in irrlicht.h

#include "glitch/scene/CSceneNodeAnimatorCollisionResponse.h"
#include "glitch/scene/CSceneManager.h"
#include "glitch/io/IAttributes.h"
#include "glitch/scene/ICameraSceneNode.h"
#include "glitch/scene/ISceneNode.h"
#include "glitch/scene/ITriangleSelector.h"
#include "glitch/io/SAttributeReadWriteOptions.h"
#include "glitch/os/Timer.h"
#include <cfloat>
#include "glitch/irrEnums.h"
#include "glitch/irrNames.h"
#include "glitch/irrString.h"

namespace glitch { namespace scene {

CSceneNodeAnimatorCollisionResponse::~CSceneNodeAnimatorCollisionResponse()
{
	if (m_world)
		m_world->drop();
}

CSceneNodeAnimatorCollisionResponse::CSceneNodeAnimatorCollisionResponse(glitch::scene::CSceneManager *scenemanager, glitch::scene::ITriangleSelector *world, glitch::scene::ISceneNode *object, const glitch::core::vector3df &ellipsoidRadius, const glitch::core::vector3df &gravityPerSecond, const glitch::core::vector3df &ellipsoidTranslation, float slidingSpeed)
: m_ellipsoidRadius(ellipsoidRadius), m_gravity(gravityPerSecond * 0.001f), m_ellipsoidTranslation(ellipsoidTranslation),
	m_world(world), m_sceneNode(object), m_sceneManager(scenemanager), 
	m_slidingSpeed(slidingSpeed), m_isFalling(false), m_unk_55(false),
	m_animateCameraTarget(true)
{
	
	if (m_world)
		m_world->grab();

	setNode(m_sceneNode);
}

void CSceneNodeAnimatorCollisionResponse::setWorld(glitch::scene::ITriangleSelector *newWorld)
{
	m_isFalling = false;

	m_unk_4C = m_unk_48 = os::Timer::getTime();

	if (m_world)
		m_world->drop();

	m_world = newWorld;
	if (m_world)
		m_world->grab();

}

glitch::core::vector3df CSceneNodeAnimatorCollisionResponse::getEllipsoidRadius() const
{
	return m_ellipsoidRadius;
}

glitch::core::vector3df CSceneNodeAnimatorCollisionResponse::getGravity() const
{
	return m_gravity;
}

glitch::core::vector3df CSceneNodeAnimatorCollisionResponse::getEllipsoidTranslation() const
{
	return m_ellipsoidTranslation;
}

void CSceneNodeAnimatorCollisionResponse::setEllipsoidTranslation(const glitch::core::vector3df &translation)
{
	m_ellipsoidTranslation = translation;
}

void CSceneNodeAnimatorCollisionResponse::deserializeAttributes(glitch::io::IAttributes *in, glitch::io::SAttributeReadWriteOptions *options)
{
	m_ellipsoidRadius = in->getVector3d("Radius");
	m_gravity = in->getVector3d("Gravity");
	m_ellipsoidTranslation = in->getVector3d("Translation");
	m_animateCameraTarget = in->getBool("AnimateCameraTarget");
}

void CSceneNodeAnimatorCollisionResponse::setEllipsoidRadius(const glitch::core::vector3df &radius)
{
	m_ellipsoidRadius = radius;
}

void CSceneNodeAnimatorCollisionResponse::setNode(glitch::scene::ISceneNode *node)
{
	m_sceneNode = node;

	if (m_sceneNode)
	{
		m_unk_C = m_sceneNode->getPosition();
		m_unk_55 = (m_sceneNode->getType() == ESNT_CAMERA);
	}

	m_unk_4C = m_unk_48 = os::Timer::getTime();
}

void CSceneNodeAnimatorCollisionResponse::setGravity(const glitch::core::vector3df &gravity)
{
	m_gravity = gravity;
}

void CSceneNodeAnimatorCollisionResponse::serializeAttributes(glitch::io::IAttributes *out, glitch::io::SAttributeReadWriteOptions *options) const
{
	out->addVector3d("Radius", m_ellipsoidRadius);
	out->addVector3d("Gravity", m_gravity);
	out->addVector3d("Translation", m_ellipsoidTranslation);
	out->addBool("AnimateCameraTarget", m_animateCameraTarget);
}

glitch::scene::ITriangleSelector *CSceneNodeAnimatorCollisionResponse::getWorld() const
{
	return m_world;
}

bool CSceneNodeAnimatorCollisionResponse::isFalling() const
{
		return m_isFalling;
}

}}
