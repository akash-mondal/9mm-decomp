// Copyright (C) 2002-2008 Nikolaus Gebhardt
// This file is part of the "Irrlicht Engine", version 1.5. It is altered: changed as in the engine of the game.
// For conditions of distribution and use, see copyright notice in irrlicht.h

#include "glitch/gui/CGUIMeshViewer.h"
#include "glitch/video/CMaterial.h"
#include "glitch/scene/IAnimatedMesh.h"
#include "glitch/gui/IGUIElement.h"
#include "glitch/gui/IGUIEnvironment.h"
#include "glitch/gui/IGUIMeshViewer.h"
#include "glitch/gui/IGUISkin.h"
#include "glitch/collada/IMesh.h"
#include "glitch/scene/IMesh.h"
#include "glitch/video/IVideoDriver.h"
#include "glitch/SEvent.h"
#include "glitch/os/Timer.h"
#include "glitch/irrEnums.h"
#include "glitch/irrNames.h"
#include "glitch/irrString.h"
#include "functions.h"
#include "globals.h"

namespace glitch { namespace gui {

CGUIMeshViewer::~CGUIMeshViewer()
{
}

bool CGUIMeshViewer::onEvent(const glitch::SEvent &event)
{
	return IGUIElement::onEvent(event);
}

void CGUIMeshViewer::setMesh(const boost::intrusive_ptr<glitch::scene::IAnimatedMesh> &mesh)
{

	m_mesh = mesh;
	if (!m_mesh)
		return;
	else
		m_mesh->grab();

	/* This might be used for proper transformation etc.
	core::vector3df center(0.0f,0.0f,0.0f);
	core::aabbox3d<float> box;

	box = Mesh->getMesh(0)->getBoundingBox();
	center = (box.MaxEdge + box.MinEdge) / 2;
	*/
}

CGUIMeshViewer::CGUIMeshViewer(glitch::gui::IGUIEnvironment *environment, glitch::gui::IGUIElement *parent, int id, glitch::core::recti rectangle)
: IGUIMeshViewer(environment, parent, id, rectangle), m_mesh(0)
{
}

void CGUIMeshViewer::setMaterial(const boost::intrusive_ptr<glitch::video::CMaterial> &material)
{
	m_unk_BC = material;
}

boost::intrusive_ptr<glitch::scene::IAnimatedMesh> CGUIMeshViewer::getMesh() const
{
	return m_mesh;
}

boost::intrusive_ptr<glitch::video::CMaterial> CGUIMeshViewer::getMaterial() const
{
	return m_unk_BC;
}

}}
