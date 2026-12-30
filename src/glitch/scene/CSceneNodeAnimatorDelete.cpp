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

CSceneNodeAnimatorDelete::~CSceneNodeAnimatorDelete()
{
}

CSceneNodeAnimatorDelete::CSceneNodeAnimatorDelete(glitch::scene::CSceneManager *manager, unsigned int time)
: m_unk_C(time), m_sceneManager(manager)
{
}

}}
