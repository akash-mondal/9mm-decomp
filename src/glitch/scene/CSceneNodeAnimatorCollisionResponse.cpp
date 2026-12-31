// Copyright (C) 2002-2008 Nikolaus Gebhardt
// This file is part of the "Irrlicht Engine", version 1.5. It is altered: changed as in the engine of the game.
// For conditions of distribution and use, see copyright notice in irrlicht.h
// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc

#include "glitch/scene/CSceneNodeAnimatorCollisionResponse.h"
#include "glitch/scene/CSceneManager.h"
#include "glitch/scene/CSceneCollisionManager.h"
#include "glitch/io/IAttributes.h"
#include "glitch/scene/ICameraSceneNode.h"
#include "glitch/scene/ISceneNode.h"
#include "glitch/scene/ITriangleSelector.h"
#include "glitch/io/SAttributeReadWriteOptions.h"
#include "glitch/os/Timer.h"
#include "glitch/ps/PSHalf.h"
#include <cfloat>
#include "glitch/irrEnums.h"
#include "glitch/irrNames.h"
#include "glitch/irrString.h"

namespace glitch { namespace scene {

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

CSceneNodeAnimatorCollisionResponse::~CSceneNodeAnimatorCollisionResponse()
{
	if (m_world)
		m_world->drop();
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

void CSceneNodeAnimatorCollisionResponse::animateNode(glitch::scene::ISceneNode *node, unsigned int timeMs)
{
	if (node != m_sceneNode)
	{
		setNode(node);
		return;
	}

	if (!m_world)
		return;

	const unsigned int difference = timeMs - m_unk_48;
	m_unk_48 = timeMs;

	core::vector3df position = m_sceneNode->getPosition();
	core::vector3df velocity = position - m_unk_C;

	const core::vector3df force = m_gravity * (m_isFalling ? static_cast<float>((timeMs - m_unk_4C) * difference) : 1.0f);

	core::triangle3df triangle = m_unk_58;

	const core::vector3df movement = velocity + force;
	if (movement.X != 0.0f || movement.Y != 0.0f || movement.Z != 0.0f)
	{
		bool falling = false;
		ISceneCollisionManager *collisionManager = m_sceneManager->m_sceneCollisionManager;
		position = collisionManager->getCollisionResultPosition(
			m_world, m_unk_C - m_ellipsoidTranslation, m_ellipsoidRadius, velocity,
			triangle, falling, m_slidingSpeed, force);

		position += m_ellipsoidTranslation;

		if (falling)
		{
			if (!m_isFalling)
			{
				m_unk_4C = timeMs;
				m_isFalling = true;
			}
		}
		else
			m_isFalling = false;

		m_sceneNode->setPosition(position);
	}

	// move the camera target along
	if (m_animateCameraTarget && m_unk_55)
	{
		const core::vector3df shift = m_sceneNode->getPosition() - m_unk_C - velocity;
		ICameraSceneNode *camera = static_cast<ICameraSceneNode *>(m_sceneNode);
		camera->setTarget(camera->getTarget() + shift);
	}

	m_unk_C = m_sceneNode->getPosition();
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

void CSceneNodeAnimatorCollisionResponse::setSlidingSpeed(float value)
{
	m_slidingSpeed = value;
}

float CSceneNodeAnimatorCollisionResponse::getSlidingSpeed() const
{
	return m_slidingSpeed;
}

E_SCENE_NODE_ANIMATOR_TYPE CSceneNodeAnimatorCollisionResponse::getType() const
{
	return static_cast<E_SCENE_NODE_ANIMATOR_TYPE>(6);
}

ISceneNodeAnimator *CSceneNodeAnimatorCollisionResponse::createClone()
{
	CSceneNodeAnimatorCollisionResponse *newAnimator =
		new CSceneNodeAnimatorCollisionResponse(m_sceneManager, m_world, m_sceneNode, m_ellipsoidRadius,
			m_gravity * 1000.0f, m_ellipsoidTranslation, m_slidingSpeed);
	return newAnimator;
}

ISceneNodeAnimatorCollisionResponse::~ISceneNodeAnimatorCollisionResponse()
{
}

}}
