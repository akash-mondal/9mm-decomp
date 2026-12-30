// Copyright (C) 2002-2008 Nikolaus Gebhardt
// This file is part of the "Irrlicht Engine", version 1.5. It is altered: changed as in the engine of the game.
// For conditions of distribution and use, see copyright notice in irrlicht.h

#include "glitch/gui/CGUISpriteBank.h"
#include "glitch/video/C2DDriver.h"
#include "glitch/gui/IGUIEnvironment.h"
#include "glitch/video/ITexture.h"
#include "glitch/core/SAllocator.h"
#include "glitch/video/SColor.h"
#include "glitch/gui/SGUISprite.h"
#include "glitch/irrEnums.h"
#include "glitch/irrNames.h"
#include "glitch/irrString.h"
#include "functions.h"
#include "globals.h"

namespace glitch { namespace gui {

void CGUISpriteBank::setTexture(unsigned int index, const boost::intrusive_ptr<glitch::video::ITexture> &texture)
{
	while (index > m_unk_20.size())
		m_unk_20.push_back(0);

	if (m_unk_20[index])
		m_unk_20[index]->drop();

	if (texture)
		texture->grab();

	m_unk_20[index] = texture;
}

CGUISpriteBank::~CGUISpriteBank()
{
	// drop textures
	for (unsigned int i=0; i<m_unk_20.size(); ++i)
		if (m_unk_20[i])
			m_unk_20[i]->drop();

	// drop video driver
	if (m_videoDriver)
		m_videoDriver->drop();
}

boost::intrusive_ptr<glitch::video::ITexture> CGUISpriteBank::getTexture(unsigned int index) const
{
	if (index < m_unk_20.size())
		return m_unk_20[index];
	else
		return 0;
}

unsigned int CGUISpriteBank::getTextureCount() const
{
	return m_unk_20.size();
}

std::vector<glitch::gui::SGUISprite, glitch::core::SAllocator<glitch::gui::SGUISprite> > &CGUISpriteBank::getSprites()
{
	return m_sprites;
}

std::vector<glitch::core::recti, glitch::core::SAllocator<glitch::core::recti> > &CGUISpriteBank::getPositions()
{
	return m_positions;
}

CGUISpriteBank::CGUISpriteBank(glitch::gui::IGUIEnvironment *env)
:
	m_iguiEnvironment(env), m_videoDriver(0)
{
	if (m_iguiEnvironment)
	{
		m_videoDriver = m_iguiEnvironment->getVideoDriver();
		if (m_videoDriver)
			m_videoDriver->grab();
	}
}

}}



void glitch::gui::CGUISpriteBank::addTexture(const boost::intrusive_ptr<glitch::video::ITexture> &intrusive_ptr2)
{
    m_unk_20.push_back(intrusive_ptr2);
}
