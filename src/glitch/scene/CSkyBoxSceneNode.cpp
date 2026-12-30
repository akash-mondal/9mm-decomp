// Copyright (C) 2002-2008 Nikolaus Gebhardt
// This file is part of the "Irrlicht Engine", version 1.5. It is altered: changed as in the engine of the game.
// For conditions of distribution and use, see copyright notice in irrlicht.h

#include "glitch/scene/CSkyBoxSceneNode.h"
#include "glitch/video/CMaterial.h"
#include "glitch/scene/CSceneManager.h"
#include "glitch/scene/ISceneNode.h"
#include "glitch/irrEnums.h"
#include "glitch/irrNames.h"
#include "glitch/irrString.h"

namespace glitch { namespace scene {

E_SCENE_NODE_TYPE glitch::scene::CSkyBoxSceneNode::getType() const
{
    return static_cast<glitch::scene::E_SCENE_NODE_TYPE>(0x5f796b73);
}

boost::intrusive_ptr<glitch::video::CMaterial> CSkyBoxSceneNode::getMaterial(unsigned int i) const
{
	return m_unk_134[i];
}

unsigned int CSkyBoxSceneNode::getMaterialCount() const
{
	return 6;
}

const glitch::core::aabbox3df &CSkyBoxSceneNode::getBoundingBox() const
{
	return m_boundingBox;
}

}}
