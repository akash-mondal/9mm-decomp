// Copyright (C) 2002-2008 Nikolaus Gebhardt
// This file is part of the "Irrlicht Engine", version 1.5. It is altered: changed as in the engine of the game.
// For conditions of distribution and use, see copyright notice in irrlicht.h

#include "glitch/scene/CParticleAnimatedMeshSceneNodeEmitter.h"
#include "glitch/scene/CMeshBuffer.h"
#include "glitch/scene/IAnimatedMesh.h"
#include "glitch/scene/IAnimatedMeshSceneNode.h"
#include "glitch/scene/IMesh.h"
#include "glitch/scene/SParticle.h"
#include "glitch/video/CVertexStreams.h"
#include "glitch/video/SColor.h"
#include "functions.h"
#include "globals.h"
#include <iostream>

namespace glitch { namespace scene {

HEADER_INLINE IParticleAnimatedMeshSceneNodeEmitter::~IParticleAnimatedMeshSceneNodeEmitter()
{
}

HEADER_INLINE int IParticleAnimatedMeshSceneNodeEmitter::getType() const
{
	return 1;
}

CParticleAnimatedMeshSceneNodeEmitter::CParticleAnimatedMeshSceneNodeEmitter(
	IAnimatedMeshSceneNode *node, bool useNormalDirection, const core::vector3df &direction,
	float normalDirectionModifier, int mbNumber, bool everyMeshVertex,
	unsigned int minParticlesPerSecond, unsigned int maxParticlesPerSecond,
	const video::SColor &minStartColor, const video::SColor &maxStartColor,
	unsigned int minLifeTime, unsigned int maxLifeTime, int maxAngleDegrees)
	: m_animatedMeshSceneNode(node), m_referenceCounted(0), m_unk_C(0), m_unk_10(0), m_unk_14(0),
	m_mbNumber(mbNumber), m_everyMeshVertex(everyMeshVertex), m_useNormalDirection(useNormalDirection),
	m_normalDirectionModifier(normalDirectionModifier), m_direction(direction),
	m_minParticlesPerSecond(minParticlesPerSecond), m_maxParticlesPerSecond(maxParticlesPerSecond),
	m_minStartColor(minStartColor), m_maxStartColor(maxStartColor),
	m_minLifeTime(minLifeTime), m_maxLifeTime(maxLifeTime),
	m_unk_60(0), m_unk_64(0), m_maxAngleDegrees(maxAngleDegrees)
{
	m_referenceCounted = m_animatedMeshSceneNode->getMesh();
	m_unk_C = m_referenceCounted->getMesh(0);

	m_unk_10 = 0;
	m_unk_14 = m_unk_C->getMeshBufferCount();
	for (unsigned int i = 0; i < m_unk_14; ++i)
	{
		m_unk_1C.push_back(m_unk_C->getMeshBuffer(i)->getVertexCount());
		m_unk_10 += m_unk_C->getMeshBuffer(i)->getVertexCount();
	}
}

void CParticleAnimatedMeshSceneNodeEmitter::setAnimatedMeshSceneNode(IAnimatedMeshSceneNode *node)
{
	m_animatedMeshSceneNode = node;
	m_referenceCounted = node->getMesh();
	m_unk_C = m_referenceCounted->getMesh(0);

	m_unk_10 = 0;
	m_unk_14 = m_unk_C->getMeshBufferCount();
	for (unsigned int i = 0; i < m_unk_14; ++i)
	{
		m_unk_1C.push_back(m_unk_C->getMeshBuffer(i)->getVertexCount());
		m_unk_10 += m_unk_C->getMeshBuffer(i)->getVertexCount();
	}
}

int CParticleAnimatedMeshSceneNodeEmitter::emitt(unsigned int now, unsigned int timeSinceLastCall, SParticle *&particles)
{
	return 0;
}

bool CParticleAnimatedMeshSceneNodeEmitter::getEveryMeshVertex() const
{
    return m_everyMeshVertex;
}

const core::vector3df &CParticleAnimatedMeshSceneNodeEmitter::getDirection() const
{
    return m_direction;
}

void CParticleAnimatedMeshSceneNodeEmitter::setEveryMeshVertex(bool value)
{
    m_everyMeshVertex = value;
}

void CParticleAnimatedMeshSceneNodeEmitter::setNormalDirectionModifier(float value)
{
    m_normalDirectionModifier = value;
}

unsigned int CParticleAnimatedMeshSceneNodeEmitter::getMinParticlesPerSecond() const
{
    return m_minParticlesPerSecond;
}

void CParticleAnimatedMeshSceneNodeEmitter::setMaxParticlesPerSecond(unsigned int value)
{
    m_maxParticlesPerSecond = value;
}

float CParticleAnimatedMeshSceneNodeEmitter::getNormalDirectionModifier() const
{
    return m_normalDirectionModifier;
}

bool CParticleAnimatedMeshSceneNodeEmitter::isUsingNormalDirection() const
{
    return m_useNormalDirection;
}

glitch::scene::IAnimatedMeshSceneNode *CParticleAnimatedMeshSceneNodeEmitter::getAnimatedMeshSceneNode() const
{
    return m_animatedMeshSceneNode;
}

void CParticleAnimatedMeshSceneNodeEmitter::setMinParticlesPerSecond(unsigned int value)
{
    m_minParticlesPerSecond = value;
}

void CParticleAnimatedMeshSceneNodeEmitter::setUseNormalDirection(bool value)
{
    m_useNormalDirection = value;
}

void CParticleAnimatedMeshSceneNodeEmitter::setDirection(const core::vector3df &value)
{
    m_direction.X = value.X;
    m_direction.Y = value.Y;
    m_direction.Z = value.Z;
}

void CParticleAnimatedMeshSceneNodeEmitter::setMaxStartColor(const video::SColor &value)
{
    m_maxStartColor = value;
}

void CParticleAnimatedMeshSceneNodeEmitter::setMinStartColor(const video::SColor &value)
{
    m_minStartColor = value;
}

unsigned int CParticleAnimatedMeshSceneNodeEmitter::getMaxParticlesPerSecond() const
{
    return m_maxParticlesPerSecond;
}

unsigned int CParticleAnimatedMeshSceneNodeEmitter::getMinLifeTime() const
{
    return m_minLifeTime;
}

const video::SColor &CParticleAnimatedMeshSceneNodeEmitter::getMinStartColor() const
{
    return m_minStartColor;
}

int CParticleAnimatedMeshSceneNodeEmitter::getMBNumber() const
{
    return m_mbNumber;
}

bool CParticleAnimatedMeshSceneNodeEmitter::getUseNormalDirection() const
{
    return m_useNormalDirection;
}

const video::SColor &CParticleAnimatedMeshSceneNodeEmitter::getMaxStartColor() const
{
    return m_maxStartColor;
}

int CParticleAnimatedMeshSceneNodeEmitter::getMaxAngleDegrees() const
{
    return m_maxAngleDegrees;
}

unsigned int CParticleAnimatedMeshSceneNodeEmitter::getMaxLifeTime() const
{
    return m_maxLifeTime;
}

} }
