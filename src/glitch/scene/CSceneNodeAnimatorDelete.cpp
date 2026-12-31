// Copyright (C) 2002-2008 Nikolaus Gebhardt
// This file is part of the "Irrlicht Engine", version 1.5. It is altered: changed as in the engine of the game.
// For conditions of distribution and use, see copyright notice in irrlicht.h

#include "glitch/scene/CSceneNodeAnimatorDelete.h"
#include "glitch/scene/CSceneManager.h"
#include "glitch/scene/ISceneNode.h"
#include <cfloat>
#include "glitch/irrEnums.h"
#include "glitch/irrNames.h"
#include "glitch/irrString.h"

namespace glitch { namespace scene {

E_SCENE_NODE_ANIMATOR_TYPE glitch::scene::CSceneNodeAnimatorDelete::getType() const
{
    return static_cast<glitch::scene::E_SCENE_NODE_ANIMATOR_TYPE>(5);
}

ISceneNodeAnimator *CSceneNodeAnimatorDelete::createClone()
{
	return new CSceneNodeAnimatorDelete(m_sceneManager, m_unk_C);
}

CSceneNodeAnimatorDelete::~CSceneNodeAnimatorDelete()
{
}

CSceneNodeAnimatorDelete::CSceneNodeAnimatorDelete(glitch::scene::CSceneManager *manager, unsigned int time)
: m_unk_C(time), m_sceneManager(manager)
{
}

void CSceneNodeAnimatorDelete::animateNode(glitch::scene::ISceneNode *node, unsigned int timeMs)
{
	if (timeMs > m_unk_C && node && m_sceneManager)
	{
		// don't delete if scene manager is attached to an editor
		io::IAttributes &parameters = m_sceneManager->m_attributes;
		if (!parameters.getBool("IRR_Editor"))
			m_sceneManager->addToDeletionQueue(node);
	}
}

}}
