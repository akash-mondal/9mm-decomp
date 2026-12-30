// Copyright (C) 2002-2008 Nikolaus Gebhardt
// This file is part of the "Irrlicht Engine", version 1.5. It is altered: changed as in the engine of the game.
// For conditions of distribution and use, see copyright notice in irrlicht.h

#include "glitch/gui/CGUIImage.h"
#include "glitch/video/C2DDriver.h"
#include "glitch/io/IAttributes.h"
#include "glitch/gui/IGUIElement.h"
#include "glitch/gui/IGUIEnvironment.h"
#include "glitch/gui/IGUIImage.h"
#include "glitch/gui/IGUISkin.h"
#include "glitch/video/ITexture.h"
#include "glitch/video/IVideoDriver.h"
#include "glitch/io/SAttributeReadWriteOptions.h"
#include "glitch/video/SColor.h"
#include "glitch/irrEnums.h"
#include "glitch/irrNames.h"
#include "glitch/irrString.h"

namespace glitch { namespace gui {

// inline in the headers of the original
HEADER_INLINE IGUIImage::IGUIImage(IGUIEnvironment *environment, IGUIElement *parent, int id, core::recti rectangle)
	: IGUIElement(EGUIET_IMAGE, environment, parent, id, rectangle)
{
}

HEADER_INLINE IGUIImage::~IGUIImage()
{
}

CGUIImage::~CGUIImage()
{
}

void CGUIImage::deserializeAttributes(glitch::io::IAttributes *in, glitch::io::SAttributeReadWriteOptions *options)
{
	IGUIImage::deserializeAttributes(in,options);

	setImage(in->getTexture("Texture"));
	setUseAlphaChannel(in->getBool("UseAlphaChannel"));
	setColor(in->getColor("Color"));
	setScaleImage(in->getBool("ScaleImage"));
}

void CGUIImage::serializeAttributes(glitch::io::IAttributes *out, glitch::io::SAttributeReadWriteOptions *options) const
{
	IGUIImage::serializeAttributes(out,options);

	out->addTexture	("Texture", m_texture);
	out->addBool	("UseAlphaChannel", m_useAlphaChannel);
	out->addColor	("Color", m_unk_BC);
	out->addBool	("ScaleImage", m_scaleImage);

}

void CGUIImage::setImage(const boost::intrusive_ptr<glitch::video::ITexture> &image)
{
	if (image == m_texture)
		return;


	m_texture = image;

}

CGUIImage::CGUIImage(glitch::gui::IGUIEnvironment *environment, glitch::gui::IGUIElement *parent, int id, glitch::core::recti rectangle)
: IGUIImage(environment, parent, id, rectangle), m_unk_BC(255,255,255,255),
	m_texture(0), m_useAlphaChannel(false), m_scaleImage(false)
{
}

void CGUIImage::draw()
{
	if (!m_visible)
		return;

	IGUISkin* skin = m_cguiEnvironment->getSkin();
	video::IVideoDriver* driver = m_cguiEnvironment->getVideoDriver();

	core::recti rect = m_unk_24;

	if (m_texture)
	{
		if (m_scaleImage)
		{
			const video::SColor Colors[] = {m_unk_BC,m_unk_BC,m_unk_BC,m_unk_BC};

			video::C2DDriver::draw2DImage(driver, m_texture, m_unk_24, 
				core::recti(core::position2d<int>(0,0), m_texture->getSize()),
				&m_unk_34, Colors, m_useAlphaChannel);
		}
		else
		{
			video::C2DDriver::draw2DImage(driver, m_texture, core::position2d<int>(m_unk_24.m_unk_0, m_unk_24.m_unk_4), 
				core::recti(core::position2d<int>(0,0), m_texture->getSize()),
				&m_unk_34, m_unk_BC, m_useAlphaChannel);
		}
	}
	else
	{
		skin->draw2DRectangle(this, skin->getColor(EGUIDC_3_DDARK_SHADOW), m_unk_24, &m_unk_34);
	}

	IGUIElement::draw();
}

bool CGUIImage::isAlphaChannelUsed() const
{
		return m_useAlphaChannel;
}

bool CGUIImage::isImageScaled() const
{
		return m_scaleImage;
}

void CGUIImage::setScaleImage(bool scale)
{
	m_scaleImage = scale;
}

void CGUIImage::setUseAlphaChannel(bool use)
{
	m_useAlphaChannel = use;
}

void CGUIImage::setColor(glitch::video::SColor color)
{
	m_unk_BC = color;
}

}}
