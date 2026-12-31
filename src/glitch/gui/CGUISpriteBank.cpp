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
#include "glitch/video/IVideoDriver.h"

namespace glitch { namespace gui {

void CGUISpriteBank::setTexture(unsigned int index, const boost::intrusive_ptr<glitch::video::ITexture> &texture)
{
	while (index > m_unk_20.size())
		m_unk_20.push_back(0);

	m_unk_20[index] = texture;
}

CGUISpriteBank::~CGUISpriteBank()
{
	// drop textures
	for (unsigned int i=0; i<m_unk_20.size(); ++i)
		m_unk_20[i] = 0;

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

void CGUISpriteBank::draw2DSprite(unsigned int index, const glitch::core::position2d<int> &pos, const glitch::core::recti *clip, const glitch::video::SColor &color, unsigned int starttime, unsigned int currenttime, bool loop, bool center)
{
	if (m_sprites[index].m_unk_0.empty() || index >= m_sprites.size())
		return;

	// work out frame number
	unsigned int frame = 0;
	if (m_sprites[index].m_unk_C)
	{
		unsigned int f = ((currenttime - starttime) / m_sprites[index].m_unk_C);
		if (loop)
			frame = f % m_sprites[index].m_unk_0.size();
		else
			frame = (f >= m_sprites[index].m_unk_0.size()) ? m_sprites[index].m_unk_0.size()-1 : f;
	}

	boost::intrusive_ptr<video::ITexture> tex = m_unk_20[m_sprites[index].m_unk_0[frame].m_unk_0];
	if (!tex)
		return;

	const unsigned int rn = m_sprites[index].m_unk_0[frame].m_unk_4;
	if (rn >= m_positions.size())
		return;

	const core::recti& r = m_positions[rn];

	if (center)
	{
		core::position2d<int> p = pos;
		p -= r.getSize() / 2;
		video::C2DDriver::draw2DImage(m_videoDriver, tex, p, r, clip, color, true);
	}
	else
	{
		video::C2DDriver::draw2DImage(m_videoDriver, tex, pos, r, clip, color, true);
	}
}

void CGUISpriteBank::addTexture(const boost::intrusive_ptr<glitch::video::ITexture> &texture)
{
	m_unk_20.push_back(texture);
}

}}
