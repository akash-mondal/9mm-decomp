// Copyright (C) 2002-2008 Nikolaus Gebhardt
// This file is part of the "Irrlicht Engine", version 1.5. It is altered: changed as in the engine of the game.
// For conditions of distribution and use, see copyright notice in irrlicht.h

#include "glitch/scene/CCameraSceneNode.h"
#include "glitch/collada/CCameraSceneNode.h"
#include "glitch/io/IAttributes.h"
#include "glitch/scene/ISceneNode.h"
#include "glitch/collada/ISceneNodeAnimator.h"
#include "glitch/scene/ISceneNodeAnimator.h"
#include "glitch/core/SAllocator.h"
#include "glitch/io/SAttributeReadWriteOptions.h"
#include "glitch/SEvent.h"
#include "glitch/scene/SViewFrustum.h"
#include "glitch/irrEnums.h"
#include "glitch/irrNames.h"
#include "glitch/irrString.h"
#include "glitch/core/aabbox3d.h"

namespace glitch { namespace scene {

void CCameraSceneNode::deserializeAttributes(glitch::io::IAttributes *in, glitch::io::SAttributeReadWriteOptions *options)
{
	ISceneNode::deserializeAttributes(in, options);

	m_target = in->getVector3d("Target");
	m_upVector = in->getVector3d("UpVector");
	m_fov = in->getFloat("Fovy");
	m_aspectRatio = in->getFloat("Aspect");
	m_nearValue = in->getFloat("ZNear");
	m_farValue = in->getFloat("ZFar");
	m_isInputReceiverEnabled = in->getBool("Binding");

	recalculateProjectionMatrix();
	recalculateViewArea();	
}

bool CCameraSceneNode::onEvent(const glitch::SEvent &event)
{
	if (!m_isInputReceiverEnabled)
		return false;

	// send events to event receiving animators

	std::list<ISceneNodeAnimator*, glitch::core::SAllocator<ISceneNodeAnimator*> >::iterator ait = m_animators.begin();
	
	for (; ait != m_animators.end(); ++ait)
		if ((*ait)->isEventReceiverEnabled() && (*ait)->onEvent(event))
			return true;

	// if nobody processed the event, return false
	return false;
}

void CCameraSceneNode::setUpVector(const glitch::core::vector3df &pos)
{
	m_upVector = pos;
}

void CCameraSceneNode::serializeAttributes(glitch::io::IAttributes *out, glitch::io::SAttributeReadWriteOptions *options) const
{
	ISceneNode::serializeAttributes(out, options);

	out->addVector3d("Target", m_target);
	out->addVector3d("UpVector", m_upVector);
	out->addFloat("Fovy", m_fov);
	out->addFloat("Aspect", m_aspectRatio);
	out->addFloat("ZNear", m_nearValue);
	out->addFloat("ZFar", m_farValue);
}

void CCameraSceneNode::setFOV(float f)
{
	m_fov = f;
	recalculateProjectionMatrix();
}

void CCameraSceneNode::setAspectRatio(float f)
{
	m_aspectRatio = f;
	recalculateProjectionMatrix();
}

void CCameraSceneNode::setFarValue(float f)
{
	m_farValue = f;
	recalculateProjectionMatrix();
}

void CCameraSceneNode::setNearValue(float f)
{
	m_nearValue = f;
	recalculateProjectionMatrix();
}

float CCameraSceneNode::getFOV() const
{
	return m_fov;
}

float CCameraSceneNode::getAspectRatio() const
{
	return m_aspectRatio;
}

float CCameraSceneNode::getFarValue() const
{
	return m_farValue;
}

float CCameraSceneNode::getNearValue() const
{
	return m_nearValue;
}

const glitch::core::vector3df &CCameraSceneNode::getUpVector() const
{
	return m_upVector;
}

const glitch::core::vector3df &CCameraSceneNode::getTarget() const
{
	return m_target;
}

bool CCameraSceneNode::isInputReceiverEnabled() const
{
		return m_isInputReceiverEnabled;
}

void CCameraSceneNode::setInputReceiverEnabled(bool enabled)
{
	m_isInputReceiverEnabled = enabled;
}

}}



void glitch::scene::CCameraSceneNode::setTarget(const glitch::core::vector3df &value)
{
    m_target.X = value.X;
    m_target.Y = value.Y;
    m_target.Z = value.Z;
}
