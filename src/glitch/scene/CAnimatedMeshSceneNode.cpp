// Copyright (C) 2002-2007 Nikolaus Gebhardt
// This file is based on the "Irrlicht Engine" and was changed for Glitch.
// For conditions of distribution and use, see copyright notice in irrlicht.h
// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "glitch/scene/CAnimatedMeshSceneNode.h"
#include "glitch/IReferenceCounted.h"
#include "glitch/core/CMatrix4.h"
#include "glitch/core/irrMath.h"
#include "glitch/io/IAttributes.h"
#include "glitch/os/Printer.h"
#include "glitch/os/Timer.h"
#include "glitch/scene/CMeshBuffer.h"
#include "glitch/scene/CMeshCache.h"
#include "glitch/scene/CSceneManager.h"
#include "glitch/scene/CShadowVolumeSceneNode.h"
#include "glitch/scene/IAnimatedMesh.h"
#include "glitch/scene/IAnimationEndCallBack.h"
#include "glitch/scene/ISceneNode.h"
#include "glitch/video/CMaterial.h"
#include "glitch/video/CMaterialVertexAttributeMap.h"
#include "glitch/video/IVideoDriver.h"

namespace glitch
{
namespace scene
{

enum
{
	PASS_SOLID = 4,
	PASS_SHADOW_CASTER = 7,
	PASS_TRANSPARENT = 8,
	LAST_IN_ORDER = 0x7fffffff,
	FLAG_SHADOW_CASTER = 0x800,
	CAPABILITY_STENCIL = 8
};

CAnimatedMeshSceneNode::~CAnimatedMeshSceneNode()
{
	if (m_shadowVolumeSceneNode)
		m_shadowVolumeSceneNode->drop();
	if (m_animationEndCallBack)
		m_animationEndCallBack->drop();
}

void CAnimatedMeshSceneNode::render(void *)
{
	video::IVideoDriver *driver = m_sceneManager->m_unk_14;

	if (!m_unk_118 || !driver)
		return;

	const bool isTransparentPass = m_sceneManager->m_unk_160 == PASS_TRANSPARENT;

	++m_unk_144;

	float frameNr = getFrameNr();
	boost::intrusive_ptr<IMesh> mesh = m_unk_118->getMesh(static_cast<int>(frameNr), 255, m_startFrame, m_endFrame);

	driver->setTransform(static_cast<video::E_TRANSFORMATION_STATE>(1), m_absoluteTransformation);

	if (m_shadowVolumeSceneNode && m_unk_144 == 1)
		m_shadowVolumeSceneNode->updateShadowVolumes();

	for (unsigned int i = 0; i < mesh->getMeshBufferCount(); ++i)
	{
		const bool transparent = m_unk_118->getMaterial(i)->getBlendEnable();
		if (transparent == isTransparentPass)
		{
			CMeshBuffer *buffer = mesh->getMeshBuffer(i).get();
			if (m_renderFromIdentity)
				driver->setTransform(static_cast<video::E_TRANSFORMATION_STATE>(1), core::matrix4());
			driver->setMaterial(m_unk_118->getMaterial(i), m_unk_118->getMaterialVertexAttributeMap(i));
			driver->drawMeshBuffer(buffer);
		}
	}
}

ISceneNode *CAnimatedMeshSceneNode::clone()
{
	CAnimatedMeshSceneNode *node = new CAnimatedMeshSceneNode(m_unk_118, m_id, m_position, m_rotation, m_scale);

	node->cloneMembers(this);

	node->m_unk_118 = m_unk_118;
	node->m_unk_11C = m_unk_11C;
	node->m_startFrame = m_startFrame;
	node->m_endFrame = m_endFrame;
	node->m_framesPerSecond = m_framesPerSecond;
	node->m_frameNr = m_frameNr;
	node->m_unk_130 = m_unk_130;
	node->m_unk_134 = m_unk_134;
	node->m_unk_138 = m_unk_138;
	node->m_looping = m_looping;
	node->m_animationEndCallBack = m_animationEndCallBack;
	node->m_unk_144 = m_unk_144;
	node->m_shadowVolumeSceneNode = m_shadowVolumeSceneNode;
	node->m_unk_14C = m_unk_14C;
	node->m_renderFromIdentity = m_renderFromIdentity;

	return node;
}

bool CAnimatedMeshSceneNode::onRegisterSceneNode()
{
	m_unk_144 = 0;
	int transparentCount = 0;
	int solidCount = 0;
	const unsigned int count = getMaterialCount();

	// Count transparent and solid materials in this scene node.
	for (unsigned int i = 0; i < count; ++i)
	{
		if (m_unk_118->getMaterial(i)->getBlendEnable())
			++transparentCount;
		else
			++solidCount;

		if (solidCount && transparentCount)
			break;
	}

	if (solidCount)
		m_sceneManager->registerNodeForRendering(this, 0, 0, static_cast<E_SCENE_NODE_RENDER_PASS>(PASS_SOLID), 0, LAST_IN_ORDER);

	if (transparentCount)
		m_sceneManager->registerNodeForRendering(this, 0, 0, static_cast<E_SCENE_NODE_RENDER_PASS>(PASS_TRANSPARENT), 0, LAST_IN_ORDER);

	if (m_unk_118 && (m_unk_108 & FLAG_SHADOW_CASTER))
		m_sceneManager->registerNodeForRendering(this, 0, 0, static_cast<E_SCENE_NODE_RENDER_PASS>(PASS_SHADOW_CASTER), 0, LAST_IN_ORDER);

	return true;
}


void CAnimatedMeshSceneNode::deserializeAttributes(io::IAttributes *in, io::SAttributeReadWriteOptions *options)
{
	ISceneNode::deserializeAttributes(in, options);

	const CMeshCache *meshCache = m_sceneManager->m_meshCache;
	const core::stringc oldMesh = meshCache->getMeshFilename(boost::intrusive_ptr<const IAnimatedMesh>(m_unk_118));
	const core::stringc newMesh = in->getString("Mesh");
	m_looping = in->getBool("Looping");
	m_framesPerSecond = in->getFloat("FramesPerSecond");

	if (newMesh != "" && oldMesh != newMesh)
	{
		boost::intrusive_ptr<IAnimatedMesh> mesh = m_sceneManager->getMesh(newMesh.c_str());
		if (mesh)
			setMesh(mesh);
	}
}

CAnimatedMeshSceneNode::CAnimatedMeshSceneNode(const boost::intrusive_ptr<IAnimatedMesh> &mesh, int id, const core::vector3df &position,
	const core::quaternion &rotation, const core::vector3df &scale)
	: IAnimatedMeshSceneNode(id, position, rotation, scale), m_unk_11C(0), m_startFrame(0), m_endFrame(0), m_framesPerSecond(0.025f),
	  m_frameNr(0.0f), m_unk_130(0), m_unk_134(0.0f), m_unk_138(0.0f), m_looping(true), m_animationEndCallBack(0), m_unk_144(0),
	  m_shadowVolumeSceneNode(0), m_renderFromIdentity(false)
{
	m_unk_11C = os::Timer::getTime();
	setMesh(mesh);
}

void CAnimatedMeshSceneNode::setMesh(const boost::intrusive_ptr<IAnimatedMesh> &mesh)
{
	if (!mesh)
		return; // won't set null mesh

	m_unk_118 = mesh;

	// get start and end frame
	setFrameLoop(0, m_unk_118->getFrameCount());
}

CShadowVolumeSceneNode *CAnimatedMeshSceneNode::addShadowVolumeSceneNode(const boost::intrusive_ptr<const IMesh> &shadowMesh, int id,
	bool zfailmethod, float infinity)
{
	boost::intrusive_ptr<const IMesh> mesh = shadowMesh;

	if (!(m_sceneManager->m_unk_14->m_unk_74 & CAPABILITY_STENCIL))
		return 0;

	if (m_shadowVolumeSceneNode)
	{
		os::Printer::log("This node already has a shadow.", static_cast<ELOG_LEVEL>(2));
		return 0;
	}

	if (!mesh)
		mesh = m_unk_118; // if null is given, use the mesh of node

	video::IVideoDriver *driver = m_sceneManager->m_unk_14;
	m_shadowVolumeSceneNode = new CShadowVolumeSceneNode(driver, mesh, id,
		static_cast<E_SHADOW_VOLUME_TYPE>(zfailmethod ? 0x20 : 0x10), infinity);
	addChild(m_shadowVolumeSceneNode);
	m_shadowVolumeSceneNode->drop();
	return m_shadowVolumeSceneNode;
}

static inline const CMeshCache *getMeshCacheOf(const CAnimatedMeshSceneNode *node)
{
	return node->m_sceneManager->m_meshCache;
}

void CAnimatedMeshSceneNode::serializeAttributes(io::IAttributes *out, io::SAttributeReadWriteOptions *options) const
{
	ISceneNode::serializeAttributes(out, options);

	out->addString("Mesh", getMeshCacheOf(this)->getMeshFilename(boost::intrusive_ptr<const IAnimatedMesh>(m_unk_118)));
	out->addBool("Looping", m_looping);
	out->addFloat("FramesPerSecond", m_framesPerSecond);
}

//! Sets the frame numbers between the animation is looped.
bool CAnimatedMeshSceneNode::setFrameLoop(int begin, int end)
{
	const int maxFrameCount = m_unk_118->getFrameCount() - 1;
	if (end < begin)
	{
		m_startFrame = core::s32_clamp(end, 0, maxFrameCount);
		m_endFrame = core::s32_clamp(begin, m_startFrame, maxFrameCount);
	}
	else
	{
		m_startFrame = core::s32_clamp(begin, 0, maxFrameCount);
		m_endFrame = core::s32_clamp(end, m_startFrame, maxFrameCount);
	}
	setCurrentFrame(static_cast<float>(m_startFrame));

	return true;
}

unsigned int CAnimatedMeshSceneNode::getMaterialCount() const
{
	return m_unk_118 ? m_unk_118->getMeshBufferCount() : 0;
}

const core::aabbox3df &CAnimatedMeshSceneNode::getBoundingBox() const
{
	return m_unk_118->getBoundingBox();
}

boost::intrusive_ptr<video::CMaterial> CAnimatedMeshSceneNode::getMaterial(unsigned int i) const
{
	if (i < getMaterialCount())
		return m_unk_118->getMaterial(i);
	return 0;
}

//! Sets the current frame. From now on the animation is played from this frame.
void CAnimatedMeshSceneNode::setCurrentFrame(float frame)
{
	// if you pass an out of range value, we just clamp it
	m_frameNr = core::clamp(frame, static_cast<float>(m_startFrame), static_cast<float>(m_endFrame));

	m_unk_11C = os::Timer::getTime() - static_cast<int>((m_frameNr - m_startFrame) / m_framesPerSecond);
}

bool CAnimatedMeshSceneNode::removeChild(ISceneNode *child)
{
	if (child && m_shadowVolumeSceneNode == child)
	{
		m_shadowVolumeSceneNode->drop();
		m_shadowVolumeSceneNode = 0;
		return true;
	}

	return ISceneNode::removeChild(child);
}

void CAnimatedMeshSceneNode::onAnimate(unsigned int timeMs)
{
	m_frameNr = buildFrameNr(timeMs);
	ISceneNode::onAnimate(timeMs);
}

void CAnimatedMeshSceneNode::setRenderFromIdentity(bool on)
{
	m_renderFromIdentity = on;
}

void CAnimatedMeshSceneNode::setAnimationEndCallback(IAnimationEndCallBack *callback)
{
	if (m_animationEndCallBack)
		m_animationEndCallBack->drop();

	m_animationEndCallBack = callback;

	if (m_animationEndCallBack)
		m_animationEndCallBack->grab();
}

void CAnimatedMeshSceneNode::setLoopMode(bool playAnimationLooped)
{
	m_looping = playAnimationLooped;
}

//! sets the speed with which the animation is played
void CAnimatedMeshSceneNode::setAnimationSpeed(float framesPerSecond)
{
	m_framesPerSecond = framesPerSecond * 0.001f;
}

int CAnimatedMeshSceneNode::getEndFrame() const
{
	return m_endFrame;
}

int CAnimatedMeshSceneNode::getStartFrame() const
{
	return m_startFrame;
}

float CAnimatedMeshSceneNode::buildFrameNr(unsigned int timeMs)
{
	if (m_unk_134 != 0.0f)
	{
		m_unk_138 = static_cast<float>(timeMs - m_unk_11C) * m_unk_134;
		if (m_unk_138 > 1.0f)
		{
			m_unk_134 = 0.0f;
			m_unk_138 = 0.0f;
		}
	}

	if (m_startFrame == m_endFrame)
		return static_cast<float>(m_startFrame); // support for non animated meshes
	if (m_framesPerSecond == 0.0f)
		return static_cast<float>(m_startFrame);

	if (m_looping)
	{
		const int lengthInMs = __builtin_abs(static_cast<int>((m_endFrame - m_startFrame) / m_framesPerSecond));
		if (m_framesPerSecond > 0.0f) // forwards
			return m_startFrame + ((timeMs - m_unk_11C) % lengthInMs) * m_framesPerSecond;
		else // backwards
			return m_endFrame - ((timeMs - m_unk_11C) % lengthInMs) * -m_framesPerSecond;
	}

	float frame;
	if (m_framesPerSecond > 0.0f) // forwards
	{
		const float deltaFrame = (timeMs - m_unk_11C) * m_framesPerSecond;
		frame = m_startFrame + deltaFrame;
		if (frame > static_cast<float>(m_endFrame))
		{
			frame = static_cast<float>(m_endFrame);
			if (m_animationEndCallBack)
				m_animationEndCallBack->onAnimationEnd(this);
		}
	}
	else // backwards
	{
		const float deltaFrame = (timeMs - m_unk_11C) * -m_framesPerSecond;
		frame = m_endFrame - deltaFrame;
		if (frame < static_cast<float>(m_startFrame))
		{
			frame = static_cast<float>(m_startFrame);
			if (m_animationEndCallBack)
				m_animationEndCallBack->onAnimationEnd(this);
		}
	}

	return frame;
}

float CAnimatedMeshSceneNode::getFrameNr() const
{
	return m_frameNr;
}

}
}
