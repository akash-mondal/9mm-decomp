// Copyright (C) 2002-2008 Nikolaus Gebhardt
// This file is part of the "Irrlicht Engine", version 1.5. It is altered: changed as in the engine of the game.
// For conditions of distribution and use, see copyright notice in irrlicht.h

#include "glitch/gui/CGUIFont.h"
#include "glitch/video/CImage.h"
#include "glitch/gui/IGUIEnvironment.h"
#include "glitch/gui/IGUISpriteBank.h"
#include "glitch/io/IIrrXMLReader.h"
#include "glitch/io/IReadFile.h"
#include "glitch/IReferenceCounted.h"
#include "glitch/os/Printer.h"
#include "glitch/core/SAllocator.h"
#include "glitch/video/SColor.h"
#include "glitch/gui/SGUISprite.h"
#include "glitch/gui/SGUISpriteFrame.h"
#include "glitch/irrEnums.h"
#include "glitch/irrNames.h"
#include "glitch/irrString.h"
#include "glitch/video/IVideoDriver.h"
#include "glitch/core/rect.h"
#include "glitch/core/position2d.h"
#include "glitch/video/ITexture.h"
#include "functions.h"
#include "globals.h"

namespace glitch { namespace gui {

CGUIFont::~CGUIFont()
{
	if (m_videoDriver)
		m_videoDriver->drop();

	if (m_spriteBank)
		m_spriteBank->drop();
}

void CGUIFont::draw(const wchar_t *text, const glitch::core::recti &position, glitch::video::SColor color, bool hcenter, bool vcenter, const glitch::core::recti *clip)
{
	if (!m_videoDriver)
		return;

	core::dimension2d<int> textDimension;
	core::position2d<int> offset = core::position2d<int>(position.m_unk_0, position.m_unk_4);

	if (hcenter || vcenter || clip)
		textDimension = getDimension(text);

	if (hcenter)
		offset.X = ((position.getWidth() - textDimension.Width)>>1) + offset.X;

	if (vcenter)
		offset.Y = ((position.getHeight() - textDimension.Height)>>1) + offset.Y;

	if (clip)
	{
		core::recti clippedRect(offset, textDimension);
		clippedRect.clipAgainst(*clip);
		if (!clippedRect.isValid())
			return;
	}

	while(*text)
	{
		SFontArea& area = m_unk_8[getAreaFromCharacter(*text)];

		offset.X += area.m_unk_0;

		m_spriteBank->draw2DSprite(area.m_unk_C, offset, clip, color);

		offset.X += area.m_unk_8 + area.m_unk_4 + m_kerningWidth;

		++text;
	}
}

glitch::core::dimension2d<int> CGUIFont::getDimension(const wchar_t *text) const
{
	core::dimension2d<int> dim(0, 0);
	core::dimension2d<int> thisLine(0, m_unk_3C);

	for (const wchar_t* p = text; *p; ++p)
	{
		bool lineBreak=false;
		if (*p == L'\r') // Mac or Windows breaks
		{
			lineBreak = true;
			if (p[1] == L'\n') // Windows breaks
				++p;
		}
		else if (*p == L'\n') // Unix breaks
		{
			lineBreak = true;
		}
		if (lineBreak)
		{
			dim.Height += thisLine.Height;
			if (dim.Width < thisLine.Width)
				dim.Width = thisLine.Width;
			thisLine.Width = 0;
			continue;
		}

		const SFontArea &area = m_unk_8[getAreaFromCharacter(*p)];

		thisLine.Width += area.m_unk_0;
		thisLine.Width += area.m_unk_8 + area.m_unk_4 + m_kerningWidth;
	}

	dim.Height += thisLine.Height;
	if (dim.Width < thisLine.Width)
		dim.Width = thisLine.Width;

	return dim;
}

int CGUIFont::getKerningWidth(const wchar_t *thisLetter, const wchar_t *previousLetter) const
{
	int ret = m_kerningWidth;

	if (thisLetter)
	{
		ret += m_unk_8[getAreaFromCharacter(*thisLetter)].m_unk_4;

		if (previousLetter)
		{
			ret += m_unk_8[getAreaFromCharacter(*previousLetter)].m_unk_0;
		}
	}

	return ret;
}

unsigned int CGUIFont::getSpriteNoFromChar(const wchar_t *c) const
{
	return m_unk_8[getAreaFromCharacter(*c)].m_unk_C;
}

int CGUIFont::getCharacterFromPos(const wchar_t *text, int pixel_x) const
{
	int x = 0;
	int idx = 0;

	while (text[idx])
	{
		const SFontArea& a = m_unk_8[getAreaFromCharacter(text[idx])];

		x += a.m_unk_8 + a.m_unk_4 + a.m_unk_0;

		if (x >= pixel_x)
			return idx;

		++idx;
	}

	return -1;
}

glitch::gui::IGUISpriteBank *CGUIFont::getSpriteBank() const
{
	return m_spriteBank;
}

int CGUIFont::getKerningHeight() const
{
	return m_kerningHeight;
}

void CGUIFont::setKerningHeight(int kerning)
{
	m_kerningHeight = kerning;
}

void CGUIFont::setKerningWidth(int kerning)
{
	m_kerningWidth = kerning;
}

void CGUIFont::setMaxHeight()
{
	m_unk_3C = 0;
	int t;

	std::vector<core::recti, glitch::core::SAllocator<core::recti > >& p = m_spriteBank->getPositions();

	for (unsigned int i=0; i<p.size(); ++i)
	{
		t = p[i].getHeight();
		if (t>m_unk_3C)
			m_unk_3C = t;
	}

}

CGUIFont::CGUIFont(glitch::gui::IGUIEnvironment *env, const char *filename)
: m_videoDriver(0), m_spriteBank(0), m_iguiEnvironment(env), m_unk_38(0),
	m_unk_3C(0), m_kerningWidth(0), m_kerningHeight(0)
{

	if (m_iguiEnvironment)
	{
		// don't grab environment, to avoid circular references
		m_videoDriver = m_iguiEnvironment->getVideoDriver();

		m_spriteBank = m_iguiEnvironment->addEmptySpriteBank(filename);
		if (m_spriteBank)
			m_spriteBank->grab();
	}

	if (m_videoDriver)
		m_videoDriver->grab();
}

}}

void glitch::gui::CGUIFont::drawInTexture(const char *a1, const boost::intrusive_ptr<glitch::video::ITexture> &a2, glitch::core::recti a3, glitch::video::SColor a4, bool a5, bool a6)
{
}

void glitch::gui::CGUIFont::drawInTexture(const wchar_t *a1, const boost::intrusive_ptr<glitch::video::ITexture> &a2, glitch::core::recti a3, glitch::video::SColor a4, bool a5, bool a6)
{
}

void glitch::gui::CGUIFont::draw(const char *text, const glitch::core::recti &recti2, glitch::video::SColor color, bool enabled, bool enabled2, const glitch::core::recti *recti3)
{
}
