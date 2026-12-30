// Copyright (C) 2002-2008 Nikolaus Gebhardt
// This file is part of the "Irrlicht Engine", version 1.5. It is altered: changed as in the engine of the game.
// For conditions of distribution and use, see copyright notice in irrlicht.h

#include "glitch/scene/CBillboardSceneNode.h"
#include "glitch/collada/CBillboardSceneNode.h"
#include "glitch/video/CMaterial.h"
#include "glitch/io/IAttributes.h"
#include "glitch/scene/IBillboardSceneNode.h"
#include "glitch/scene/ISceneNode.h"
#include "glitch/io/SAttributeReadWriteOptions.h"
#include "glitch/video/SColor.h"
#include <cfloat>
#include "glitch/irrEnums.h"
#include "glitch/irrNames.h"
#include "glitch/irrString.h"
#include "glitch/core/aabbox3d.h"
#include "game/CGameObject.h"
#include "functions.h"
#include "globals.h"

namespace glitch { namespace scene {

void CBillboardSceneNode::deserializeAttributes(glitch::io::IAttributes *in, glitch::io::SAttributeReadWriteOptions *options)
{
	IBillboardSceneNode::deserializeAttributes(in, options);

	m_size.Width = in->getFloat("Width");
	m_size.Height = in->getFloat("Height");
	m_vertices[1].Color = in->getColor( "Shade_Top" );
	m_vertices[0].Color = in->getColor( "Shade_Down" );

	setSize(m_size);
}

void CBillboardSceneNode::serializeAttributes(glitch::io::IAttributes *out, glitch::io::SAttributeReadWriteOptions *options) const
{
	IBillboardSceneNode::serializeAttributes(out, options);

	out->addFloat("Width", m_size.Width);
	out->addFloat("Height", m_size.Height);
	out->addColor ("Shade_Top", m_vertices[1].Color );
	out->addColor ("Shade_Down", m_vertices[0].Color );
}

void CBillboardSceneNode::getColor(glitch::video::SColor &topColor, glitch::video::SColor &bottomColor) const
{
	bottomColor = m_vertices[0].Color;
	topColor = m_vertices[1].Color;
}

void CBillboardSceneNode::setColor(const glitch::video::SColor &topColor, const glitch::video::SColor &bottomColor)
{
	m_vertices[0].Color = bottomColor;
	m_vertices[1].Color = topColor;
	m_vertices[2].Color = topColor;
	m_vertices[3].Color = bottomColor;
}

void CBillboardSceneNode::setColor(const glitch::video::SColor &overallColor)
{
	for(unsigned int vertex = 0; vertex < 4; ++vertex)
		m_vertices[vertex].Color = overallColor;
}

const glitch::core::dimension2df &CBillboardSceneNode::getSize() const
{
	return m_size;
}

unsigned int CBillboardSceneNode::getMaterialCount() const
{
	return 1;
}

void CBillboardSceneNode::setSize(const glitch::core::dimension2df &size)
{
	m_size = size;

	if (m_size.Width == 0.0f)
		m_size.Width = 1.0f;

	if (m_size.Height == 0.0f )
		m_size.Height = 1.0f;

	float avg = (size.Width + size.Height)/6;
	m_boundingBox.MinEdge.set(-avg,-avg,-avg);
	m_boundingBox.MaxEdge.set(avg,avg,avg);
}

const glitch::core::aabbox3df &CBillboardSceneNode::getBoundingBox() const
{
	return m_boundingBox;
}

}}



boost::intrusive_ptr<glitch::video::CMaterial> *glitch::scene::CBillboardSceneNode::getMaterial(unsigned int value)
{
    return &m_material;
}

glitch::scene::CBillboardSceneNode::~CBillboardSceneNode()
{
}
