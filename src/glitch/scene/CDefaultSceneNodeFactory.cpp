// Copyright (C) 2002-2008 Nikolaus Gebhardt
// This file is part of the "Irrlicht Engine", version 1.5. It is altered: changed as in the engine of the game.
// For conditions of distribution and use, see copyright notice in irrlicht.h

#include "glitch/scene/CDefaultSceneNodeFactory.h"
#include "glitch/scene/CAnimatedMeshSceneNode.h"
#include "glitch/scene/CBillboardSceneNode.h"
#include "glitch/scene/CCameraSceneNode.h"
#include "glitch/scene/CDummyTransformationSceneNode.h"
#include "glitch/scene/CEmptySceneNode.h"
#include "glitch/scene/CLightSceneNode.h"
#include "glitch/scene/CMeshSceneNode.h"
#include "glitch/scene/CParticleSystemSceneNode.h"
#include "glitch/scene/CSceneCollisionManager.h"
#include "glitch/scene/CSceneManager.h"
#include "glitch/scene/CSceneNodeAnimatorCameraFPS.h"
#include "glitch/scene/CSceneNodeAnimatorCameraMaya.h"
#include "glitch/scene/CSkyBoxSceneNode.h"
#include "glitch/scene/CTerrainSceneNode.h"
#include "glitch/scene/CTextSceneNode.h"
#include "glitch/io/IFileSystem.h"
#include "glitch/ps/PSConstants.h"
#include "glitch/collada/IMesh.h"
#include "glitch/scene/IMesh.h"
#include "glitch/scene/ISceneNode.h"
#include "glitch/video/SColor.h"
#include <cfloat>
#include "glitch/irrEnums.h"
#include "glitch/irrNames.h"
#include "glitch/irrString.h"
#include "glitch/scene/IAnimatedMesh.h"
#include "glitch/video/ITexture.h"

namespace glitch { namespace scene {
boost::intrusive_ptr<glitch::scene::IMesh> createSphereMesh(unsigned int, glitch::video::IVideoDriver *, float, unsigned int, unsigned int);
boost::intrusive_ptr<glitch::scene::IMesh> createCubeMesh(unsigned int, glitch::video::IVideoDriver *, float);
}}

namespace glitch { namespace scene {

namespace {

const unsigned int StandardVertexAttributes = 1 << video::EVA_POSITION | 1 << video::EVA_TEX_COORD0 | 1 << video::EVA_NORMAL | 1 << video::EVA_COLOR0;

}

CDefaultSceneNodeFactory::CDefaultSceneNodeFactory(CSceneManager *manager, gui::ICursorControl *cursorControl, const boost::intrusive_ptr<io::IFileSystem> &fileSystem)
	: m_sceneManager(manager), m_cursorControl(cursorControl), m_unk_1C(fileSystem)
{
	m_unk_8.push_back(SSceneNodeTypePair(ESNT_CUBE, "cube"));
	m_unk_8.push_back(SSceneNodeTypePair(ESNT_SPHERE, "sphere"));
	m_unk_8.push_back(SSceneNodeTypePair(ESNT_TEXT, "text"));
	m_unk_8.push_back(SSceneNodeTypePair(ESNT_TERRAIN, "terrain"));
	m_unk_8.push_back(SSceneNodeTypePair(ESNT_SKY_BOX, "skyBox"));
	m_unk_8.push_back(SSceneNodeTypePair(ESNT_SHADOW_VOLUME, "shadowVolume"));
	m_unk_8.push_back(SSceneNodeTypePair(ESNT_MESH, "mesh"));
	m_unk_8.push_back(SSceneNodeTypePair(ESNT_LIGHT, "light"));
	m_unk_8.push_back(SSceneNodeTypePair(ESNT_EMPTY, "empty"));
	m_unk_8.push_back(SSceneNodeTypePair(ESNT_DUMMY_TRANSFORMATION, "dummyTransformation"));
	m_unk_8.push_back(SSceneNodeTypePair(ESNT_CAMERA, "camera"));
	m_unk_8.push_back(SSceneNodeTypePair(ESNT_BILLBOARD, "billBoard"));
	m_unk_8.push_back(SSceneNodeTypePair(ESNT_ANIMATED_MESH, "animatedMesh"));
	m_unk_8.push_back(SSceneNodeTypePair(ESNT_PARTICLE_SYSTEM, "particleSystem"));
	m_unk_8.push_back(SSceneNodeTypePair(ESNT_CAMERA_MAYA, "cameraMaya"));
	m_unk_8.push_back(SSceneNodeTypePair(ESNT_CAMERA_FPS, "cameraFPS"));
}

ISceneNode *CDefaultSceneNodeFactory::addSceneNode(E_SCENE_NODE_TYPE type, ISceneNode *parent)
{
	ISceneNode *node = 0;

	switch(type)
	{
	case ESNT_CUBE:
		node = new CMeshSceneNode(createCubeMesh(StandardVertexAttributes, m_sceneManager->m_unk_14, 1.0f), -1, core::vector3df(), core::quaternion(), core::vector3df(1,1,1));
		break;
	case ESNT_SPHERE:
		node = new CMeshSceneNode(createSphereMesh(StandardVertexAttributes, m_sceneManager->m_unk_14, 5.0f, 16, 16), -1, core::vector3df(), core::quaternion(), core::vector3df(1,1,1));
		break;
	case ESNT_TEXT:
		{
			CSceneCollisionManager *collisionManager = m_sceneManager->m_sceneCollisionManager;
			node = new CTextSceneNode(-1, 0, collisionManager, core::vector3df(), L"example", video::SColor(100,255,255,255));
		}
		break;
	case ESNT_TERRAIN:
		node = new CTerrainSceneNode(m_unk_1C, -1, 4, 17, ETPS_17, core::vector3df(), core::quaternion(), core::vector3df(1,1,1));
		break;
	case ESNT_SKY_BOX:
		{
			video::IVideoDriver *driver = m_sceneManager->m_unk_14;
			node = new CSkyBoxSceneNode(driver, 0, 0, 0, 0, 0, 0, -1);
		}
		break;
	case ESNT_MESH:
		{
			boost::intrusive_ptr<IMesh> mesh;
			node = new CMeshSceneNode(mesh, -1, core::vector3df(), core::quaternion(), core::vector3df(1,1,1));
		}
		break;
	case ESNT_LIGHT:
		node = new CLightSceneNode(true);
		break;
	case ESNT_EMPTY:
		node = new CEmptySceneNode(-1);
		break;
	case ESNT_DUMMY_TRANSFORMATION:
		node = new CDummyTransformationSceneNode(-1);
		break;
	case ESNT_CAMERA:
		{
			CCameraSceneNode *camera = new CCameraSceneNode(-1, core::vector3df(), core::vector3df(0,0,100), false);
			node = camera;
			m_sceneManager->setActiveCamera(camera);
		}
		break;
	case ESNT_CAMERA_MAYA:
		{
			CCameraSceneNode *camera = new CCameraSceneNode(-1, core::vector3df(), core::vector3df(0,0,100), false);
			node = camera;
			ISceneNodeAnimator *animator = new CSceneNodeAnimatorCameraMaya(m_cursorControl);
			camera->addAnimator(animator);
			animator->drop();
			m_sceneManager->setActiveCamera(camera);
		}
		break;
	case ESNT_CAMERA_FPS:
		{
			CCameraSceneNode *camera = new CCameraSceneNode(-1, core::vector3df(), core::vector3df(0,0,100), false);
			node = camera;
			ISceneNodeAnimator *animator = new CSceneNodeAnimatorCameraFPS(m_cursorControl, 100.0f, 500.0f);
			camera->addAnimator(animator);
			animator->drop();
			m_sceneManager->setActiveCamera(camera);
		}
		break;
	case ESNT_BILLBOARD:
		{
			video::IVideoDriver *driver = m_sceneManager->m_unk_14;
			node = new CBillboardSceneNode(driver, -1, core::vector3df(), core::dimension2df(), video::SColor(255,255,255,255), video::SColor(255,255,255,255));
		}
		break;
	case ESNT_ANIMATED_MESH:
		node = new CAnimatedMeshSceneNode(0, -1, core::vector3df(), core::quaternion(), core::vector3df(1,1,1));
		break;
	case ESNT_PARTICLE_SYSTEM:
		node = new CParticleSystemSceneNode(true, -1, core::vector3df(), core::vector3df(), core::vector3df(1,1,1));
		break;
	default:
		return 0;
	}

	if (node && parent)
	{
		parent->addChild(node);
		node->drop();
	}
	return node;
}

const char *CDefaultSceneNodeFactory::getCreateableSceneNodeTypeName(E_SCENE_NODE_TYPE type) const
{
	for (unsigned int i=0; i<m_unk_8.size(); ++i)
		if (m_unk_8[i].m_unk_0 == type)
			return m_unk_8[i].m_unk_4.c_str();

	return 0;
}

unsigned int CDefaultSceneNodeFactory::getCreatableSceneNodeTypeCount() const
{
	return m_unk_8.size();
}

E_SCENE_NODE_TYPE CDefaultSceneNodeFactory::getCreateableSceneNodeType(unsigned int idx) const
{
	if (idx<m_unk_8.size())
		return m_unk_8[idx].m_unk_0;
	else
		return ESNT_UNKNOWN;
}

const char *CDefaultSceneNodeFactory::getCreateableSceneNodeTypeName(unsigned int idx) const
{
	if (idx<m_unk_8.size())
		return m_unk_8[idx].m_unk_4.c_str();
	else
		return 0;
}

glitch::scene::ISceneNode *CDefaultSceneNodeFactory::addSceneNode(const char *typeName, glitch::scene::ISceneNode *parent)
{
	return addSceneNode( getTypeFromName(typeName), parent );
}

glitch::scene::E_SCENE_NODE_TYPE CDefaultSceneNodeFactory::getTypeFromName(const char *name) const
{
	for (unsigned int i=0; i<m_unk_8.size(); ++i)
		if (m_unk_8[i].m_unk_4 == name)
			return m_unk_8[i].m_unk_0;

	return ESNT_UNKNOWN;
}

}}
