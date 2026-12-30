// Copyright (C) 2002-2008 Nikolaus Gebhardt
// This file is part of the "Irrlicht Engine", version 1.5. It is altered: changed as in the engine of the game.
// For conditions of distribution and use, see copyright notice in irrlicht.h

#include "glitch/scene/CTextSceneNode.h"
#include "glitch/scene/ISceneNode.h"
#include "glitch/video/SColor.h"
#include "glitch/irrEnums.h"
#include "glitch/irrNames.h"
#include "glitch/irrString.h"
#include "glitch/core/aabbox3d.h"
#include "glitch/gui/IGUIFont.h"

namespace glitch { namespace scene {

E_SCENE_NODE_TYPE glitch::scene::CTextSceneNode::getType() const
{
    return static_cast<glitch::scene::E_SCENE_NODE_TYPE>(0x74786574);
}

CTextSceneNode::~CTextSceneNode()
{
	if (m_iguiFont)
		m_iguiFont->drop();
}

void CTextSceneNode::setText(const wchar_t *text)
{
	m_unk_11C = text;
}

void CTextSceneNode::setTextColor(glitch::video::SColor color)
{
	m_textColor = color;
}

}}



const glitch::core::aabbox3df &glitch::scene::CTextSceneNode::getBoundingBox() const
{
    return *reinterpret_cast<const glitch::core::aabbox3d<float> *>(&m_boundingBox);
}
