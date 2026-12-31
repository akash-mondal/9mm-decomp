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
#include "glitch/core/quaternion.h"
#include "glitch/scene/CCameraSceneNode.h"
#include "glitch/scene/CSceneManager.h"
#include "glitch/scene/ISceneCollisionManager.h"
#include "glitch/video/CMaterial.h"
#include "glitch/video/IVideoDriver.h"

namespace glitch { namespace scene {

E_SCENE_NODE_TYPE glitch::scene::CTextSceneNode::getType() const
{
    return static_cast<glitch::scene::E_SCENE_NODE_TYPE>(0x74786574);
}

DEFINED_IN_HEADER(ITextSceneNode::ITextSceneNode(int id, const core::vector3df &position)
	: ISceneNode(id, position, core::quaternion(), core::vector3df(1.0f, 1.0f, 1.0f))
{
})

CTextSceneNode::CTextSceneNode(int id, gui::IGUIFont *font, ISceneCollisionManager *collisionManager, const core::vector3df &position, const wchar_t *text, video::SColor color)
	: ITextSceneNode(id, position), m_unk_11C(text), m_textColor(color), m_iguiFont(font), m_sceneCollisionManager(collisionManager),
	  m_boundingBox(-1.0f), m_unk_130(-1.0f), m_unk_134(-1.0f), m_unk_138(1.0f), m_unk_13C(1.0f), m_unk_140(1.0f)
{
	if (m_iguiFont)
		m_iguiFont->grab();

	setAutomaticCulling(static_cast<E_CULLING_TYPE>(0));
}

bool CTextSceneNode::onRegisterSceneNode()
{
	m_sceneManager->registerNodeForRendering(this, 0, 0, static_cast<E_SCENE_NODE_RENDER_PASS>(8), 0, 0x7fffffff);
	return true;
}

void CTextSceneNode::render(void *)
{
	if (!m_iguiFont || !m_sceneCollisionManager)
		return;

	core::position2d<int> position;
	position = m_sceneCollisionManager->getScreenCoordinatesFrom3DPosition(getAbsolutePosition(), m_sceneManager->m_cameraSceneNode);

	m_sceneManager->m_unk_14->beginScene2D();
	core::recti area(position, core::dimension2d<int>(1, 1));
	m_iguiFont->draw(m_unk_11C.c_str(), area, m_textColor, true, true);
	m_sceneManager->m_unk_14->endScene2D();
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
