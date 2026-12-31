// Copyright (C) 2002-2008 Nikolaus Gebhardt
// This file is based on the "Irrlicht Engine" and was changed for Glitch.
// For conditions of distribution and use, see copyright notice in irrlicht.h
// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "glitch/scene/CDefaultSceneNodeAnimatorFactory.h"
#include "functions.h"
#include "glitch/core/quaternion.h"
#include "glitch/core/vector3d.h"
#include "glitch/gui/ICursorControl.h"
#include "glitch/os/Timer.h"
#include "glitch/ps/PSHalf.h"
#include "glitch/scene/CSceneNodeAnimatorCameraFPS.h"
#include "glitch/scene/CSceneNodeAnimatorCameraMaya.h"
#include "glitch/scene/CSceneNodeAnimatorCollisionResponse.h"
#include "glitch/scene/CSceneNodeAnimatorDelete.h"
#include "glitch/scene/CSceneNodeAnimatorFlyCircle.h"
#include "glitch/scene/CSceneNodeAnimatorFlyStraight.h"
#include "glitch/scene/CSceneNodeAnimatorFollowSpline.h"
#include "glitch/scene/CSceneNodeAnimatorRotation.h"
#include "glitch/scene/CSceneNodeAnimatorTexture.h"
#include "glitch/scene/ISceneNode.h"
#include "glitch/video/ITexture.h"
#include "globals.h"
#include "glitch/irrNames.h"
#include <cstring>

namespace glitch { namespace scene {

CDefaultSceneNodeAnimatorFactory::CDefaultSceneNodeAnimatorFactory(CSceneManager *sceneManager, gui::ICursorControl *cursorControl)
	: m_sceneManager(sceneManager), m_cursorControl(cursorControl)
{
	if (m_cursorControl)
		m_cursorControl->grab();
}

ISceneNodeAnimator *CDefaultSceneNodeAnimatorFactory::createSceneNodeAnimator(const char *typeName, ISceneNode *target)
{
	return createSceneNodeAnimator(getTypeFromName(typeName), target);
}

const char *CDefaultSceneNodeAnimatorFactory::getCreateableSceneNodeAnimatorTypeName(unsigned int index) const
{
	if (index < 9)
		return SceneNodeAnimatorTypeNames[index];
	else
		return 0;
}

const char *CDefaultSceneNodeAnimatorFactory::getCreateableSceneNodeAnimatorTypeName(E_SCENE_NODE_ANIMATOR_TYPE type) const
{
	// the enumeration is in the order of the names
	if (static_cast<int>(type) < 9)
		return SceneNodeAnimatorTypeNames[type];
	else
		return 0;
}

E_SCENE_NODE_ANIMATOR_TYPE CDefaultSceneNodeAnimatorFactory::getTypeFromName(const char *name) const
{
	for (unsigned int i = 0; SceneNodeAnimatorTypeNames[i]; ++i)
		if (!strcmp(name, SceneNodeAnimatorTypeNames[i]))
			return static_cast<E_SCENE_NODE_ANIMATOR_TYPE>(i);

	return static_cast<E_SCENE_NODE_ANIMATOR_TYPE>(10);
}

}}

glitch::scene::E_SCENE_NODE_ANIMATOR_TYPE glitch::scene::CDefaultSceneNodeAnimatorFactory::getCreateableSceneNodeAnimatorType(unsigned int value) const
{
    if (value <= 8) {
        return static_cast<glitch::scene::E_SCENE_NODE_ANIMATOR_TYPE>(value);
    }
    return static_cast<glitch::scene::E_SCENE_NODE_ANIMATOR_TYPE>(10);
}

unsigned int glitch::scene::CDefaultSceneNodeAnimatorFactory::getCreatableSceneNodeAnimatorTypeCount() const
{
    return 9;
}

glitch::scene::CDefaultSceneNodeAnimatorFactory::~CDefaultSceneNodeAnimatorFactory()
{
    if (m_cursorControl) {
        m_cursorControl->drop();
    }
}

glitch::scene::ISceneNodeAnimator *glitch::scene::CDefaultSceneNodeAnimatorFactory::createSceneNodeAnimator(glitch::scene::E_SCENE_NODE_ANIMATOR_TYPE type, glitch::scene::ISceneNode *target)
{
    ISceneNodeAnimator *animator = 0;

    switch (type) {
    case ESNAT_FLY_CIRCLE:
        animator = new CSceneNodeAnimatorFlyCircle(os::Timer::getTime(), core::vector3df(0.0f, 0.0f, 0.0f), 10.0f, 0.001f, core::vector3df(0.0f, 1.0f, 0.0f));
        break;
    case ESNAT_FLY_STRAIGHT:
        animator = new CSceneNodeAnimatorFlyStraight(core::vector3df(0.0f, 0.0f, 0.0f), core::vector3df(100.0f, 100.0f, 100.0f), 10000, true, os::Timer::getTime());
        break;
    case ESNAT_FOLLOW_SPLINE: {
        std::vector<core::vector3df, core::SAllocator<core::vector3df> > points;
        points.push_back(core::vector3df(0.0f, 0.0f, 0.0f));
        points.push_back(core::vector3df(10.0f, 5.0f, 10.0f));
        animator = new CSceneNodeAnimatorFollowSpline(0, points);
        break;
    }
    case ESNAT_ROTATION:
        animator = new CSceneNodeAnimatorRotation(os::Timer::getTime(), core::vector3df(0.3f, 0.0f, 0.0f));
        break;
    case ESNAT_TEXTURE: {
        animator = new CSceneNodeAnimatorTexture(std::vector<boost::intrusive_ptr<video::ITexture>, core::SAllocator<boost::intrusive_ptr<video::ITexture> > >(), 250, true, os::Timer::getTime());
        break;
    }
    case ESNAT_DELETION:
        animator = new CSceneNodeAnimatorDelete(m_sceneManager, os::Timer::getTime() + 5000);
        break;
    case ESNAT_COLLISION_RESPONSE:
        animator = new CSceneNodeAnimatorCollisionResponse(m_sceneManager, 0, target, core::vector3df(30.0f, 60.0f, 30.0f), core::vector3df(0.0f, -100.0f, 0.0f), core::vector3df(0.0f, 0.0f, 0.0f), 0.0005f);
        break;
    case ESNAT_CAMERA_FPS:
        animator = new CSceneNodeAnimatorCameraFPS(m_cursorControl, 100.0f, 500.0f);
        break;
    case ESNAT_CAMERA_MAYA:
        animator = new CSceneNodeAnimatorCameraMaya(m_cursorControl);
        break;
    default:
        break;
    }

    if (animator && target) {
        target->addAnimator(animator);
    }
    return animator;
}
