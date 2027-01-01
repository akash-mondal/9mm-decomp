// Copyright (C) 2002-2008 Nikolaus Gebhardt
// This file is part of the "Irrlicht Engine", version 1.5. It is altered: changed as in the engine of the game.
// For conditions of distribution and use, see copyright notice in irrlicht.h

#include "glitch/gui/CGUIFont.h"
#include "glitch/video/CTextureManager.h"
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

namespace glitch { namespace core {
glitch::core::stringc stringw2stringc(const glitch::core::stringw &);
glitch::core::stringc stringw2stringc(const wchar_t *);
glitch::core::stringw stringc2stringw(const glitch::core::stringc &);
glitch::core::stringw stringc2stringw(const char *);
}}

namespace glitch { namespace gui {

template<typename T> inline T getValue(const T &value) { return value; }

namespace {

const unsigned int CREATE_MIP_MAPS = 0x10; // option of the video driver

}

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
	core::position2d<int> offset;
	offset.X = position.UpperLeftCorner.X;
	offset.Y = position.UpperLeftCorner.Y;

	if (hcenter || vcenter || clip)
		textDimension = getDimension(text);

	if (hcenter)
		offset.X = ((getValue(position.getWidth()) - textDimension.Width)>>1) + offset.X;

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

int CGUIFont::getAreaFromCharacter(wchar_t c) const
{
	std::map<wchar_t, int, std::less<wchar_t>, core::SAllocator<std::pair<const wchar_t, int> > >::const_iterator n = m_unk_14.find(c);
	if (n != m_unk_14.end())
		return n->second;
	else
		return m_unk_38;
}

typedef std::map<wchar_t, int, std::less<wchar_t>, core::SAllocator<std::pair<const wchar_t, int> > > CharacterMap;

void CGUIFont::readPositions16bit(const boost::intrusive_ptr<glitch::video::CImage> &image, int &lowerRightPositions)
{
	core::dimension2d<int> size = image->m_unk_10;

	short *p = reinterpret_cast<short *>(image->m_unk_8);
	if (!p)
	{
		os::Printer::log("Could not lock texture while preparing texture for a font.", ELOGL_3);
		return;
	}

	p[0] |= 0x0001;

	short colorTopLeft = p[0];
	short colorLowerRight = *(p+1);
	short colorBackGround = *(p+2);
	short colorBackGroundTransparent = 0;

	*(p+1) = colorBackGround;

	core::position2d<int> pos(0,0);
	for (pos.Y=0; pos.Y<size.Height; ++pos.Y)
	{
		for (pos.X=0; pos.X<size.Width; ++pos.X)
		{
			const short color = *p;
			if (color == colorTopLeft)
			{
				*p = colorBackGroundTransparent;
				m_spriteBank->getPositions().push_back(core::recti(pos, pos));
			}
			else
			if (color == colorLowerRight)
			{
				if (m_spriteBank->getPositions().size()<=(unsigned int)lowerRightPositions)
				{
					lowerRightPositions = 0;
					return;
				}

				*p = colorBackGroundTransparent;
				core::recti &area = m_spriteBank->getPositions()[lowerRightPositions];
				area.LowerRightCorner.X = pos.X;
				area.LowerRightCorner.Y = pos.Y;
				SGUISpriteFrame f;
				f.m_unk_4 = lowerRightPositions;
				f.m_unk_0 = 0;
				SGUISprite s;
				s.m_unk_C = 0;
				s.m_unk_0.push_back(f);
				s.m_unk_C = 0;
				m_spriteBank->getSprites().push_back(s);
				SFontArea a;
				a.m_unk_8 = 0;
				a.m_unk_4 = 0;
				a.m_unk_0 = 0;
				a.m_unk_C = lowerRightPositions;
				a.m_unk_8 = m_spriteBank->getPositions()[lowerRightPositions].getWidth();
				m_unk_8.push_back(a);
				wchar_t ch = (wchar_t)(lowerRightPositions + 32);
				CharacterMap::iterator end = m_unk_14.end();
				CharacterMap::iterator known = m_unk_14.find(ch);
				if (known != end)
					m_unk_14[ch] = lowerRightPositions;
				else
					m_unk_14.insert(std::pair<wchar_t, int>(ch, lowerRightPositions));

				++lowerRightPositions;
			}
			else
			if (color == colorBackGround)
				*p = colorBackGroundTransparent;
			++p;
		}
	}
}

void CGUIFont::readPositions32bit(const boost::intrusive_ptr<glitch::video::CImage> &image, int &lowerRightPositions)
{
	glitch::video::CImage *img = image.get();
	const core::dimension2d<int> &size = image.get()->m_unk_10;

	unsigned int *p = reinterpret_cast<unsigned int *>(img->m_unk_8);
	if (!p)
	{
		os::Printer::log("Could not lock texture while preparing texture for a font.", ELOGL_3);
		return;
	}

	const int &colorTopLeft = p[0];
	int colorLowerRight = *(p+1);
	int colorBackGround = *(p+2);
	unsigned int colorBackGroundTransparent = 0;

	*(p+1) = colorBackGround;

	core::position2d<int> pos(0,0);
	for (pos.Y=0; pos.Y<size.Height; ++pos.Y)
	{
		for (pos.X=0; pos.X<size.Width; ++pos.X)
		{
			if ( *p == colorTopLeft)
			{
				*p = colorBackGroundTransparent;
				m_spriteBank->getPositions().push_back(core::recti(pos, pos));
			}
			else
			if (*p == colorLowerRight)
			{
				if (m_spriteBank->getPositions().size()<=(unsigned int)lowerRightPositions)
				{
					lowerRightPositions = 0;
					return;
				}

				*p = colorBackGroundTransparent;
				core::recti &area = m_spriteBank->getPositions()[lowerRightPositions];
				area.LowerRightCorner.X = pos.X;
				area.LowerRightCorner.Y = pos.Y;
				SGUISpriteFrame f;
				f.m_unk_4 = lowerRightPositions;
				f.m_unk_0 = 0;
				SGUISprite s;
				s.m_unk_C = 0;
				s.m_unk_0.push_back(f);
				s.m_unk_C = 0;
				m_spriteBank->getSprites().push_back(s);
				SFontArea a;
				a.m_unk_8 = 0;
				a.m_unk_4 = 0;
				a.m_unk_0 = 0;
				a.m_unk_C = lowerRightPositions;
				a.m_unk_8 = m_spriteBank->getPositions()[lowerRightPositions].getWidth();
				m_unk_8.push_back(a);
				wchar_t ch = (wchar_t)(lowerRightPositions + 32);
				CharacterMap::iterator known = m_unk_14.find(ch);
				if (known != m_unk_14.end())
					m_unk_14[ch] = lowerRightPositions;
				else
					m_unk_14.insert(std::pair<wchar_t, int>(ch, lowerRightPositions));

				++lowerRightPositions;
			}
			else
			if (*p == colorBackGround)
			{
				*p = colorBackGroundTransparent;
			}
			++p;
		}
	}
}


bool CGUIFont::loadTexture(const boost::intrusive_ptr<glitch::video::CImage> &image, const char *name)
{
	if (!image)
		return false;

	int lowerRightPositions = 0;

	boost::intrusive_ptr<video::CImage> tmpImage = image;
	switch(image->m_unk_20)
	{
	case video::EPF_R5_G6_B5:
	case video::EPF_A1_R5_G5_B5:
		tmpImage = new video::CImage(video::EPF_R5_G5_B5_A1, image);
	case video::EPF_R5_G5_B5_A1:
		readPositions16bit(tmpImage, lowerRightPositions);
		break;
	case video::EPF_R8_G8_B8:
		tmpImage = new video::CImage(video::EPF_A8_R8_G8_B8, image);
	case video::EPF_A8_R8_G8_B8:
	case video::EPF_B8_G8_R8_A8:
	case video::EPF_R8_G8_B8_A8:
		readPositions32bit(tmpImage, lowerRightPositions);
		break;
	default:
		os::Printer::log("CGUIFont::loadTexture : unsupported image type", ELOGL_3);
		return false;
	}

	m_unk_38 = getAreaFromCharacter(L' ');

	// output warnings
	if (!lowerRightPositions || !m_spriteBank->getSprites().size())
		os::Printer::log("Either no upper or lower corner pixels in the font file. If this font was made using the newly font tool, please load the XML file instead. If not, the font may be corrupted.", ELOGL_3);
	else
	if (lowerRightPositions != (int)m_spriteBank->getPositions().size())
		os::Printer::log("The amount of upper corner pixels and the lower corner pixels is not equal, font file may be corrupted.", ELOGL_3);

	bool ret = ( !m_spriteBank->getSprites().empty() && lowerRightPositions );

	if ( ret )
	{
		const bool mipmap = (m_videoDriver->m_unk_60 & CREATE_MIP_MAPS) != 0;
		m_videoDriver->setOption(CREATE_MIP_MAPS, false);
		boost::intrusive_ptr<video::ITexture> texture = m_videoDriver->m_textureManager->addTexture(name, tmpImage, true, static_cast<video::E_TEXTURE_LAYOUT>(0));
		if (mipmap)
			m_videoDriver->setOption(CREATE_MIP_MAPS, true);
		if (texture)
		{
			texture->setMinFilter(0);
			texture->setMagFilter(0);
		}
		m_spriteBank->addTexture(texture);
	}
	setMaxHeight();

	return ret;
}

bool CGUIFont::load(const char *filename)
{
	if (!m_videoDriver)
		return false;
	return loadTexture(m_videoDriver->m_textureManager->createImageFromFile( filename ),
				filename);
}

bool CGUIFont::load(glitch::io::IReadFile *file)
{
	if (!m_videoDriver)
		return false;

	return loadTexture(m_videoDriver->m_textureManager->createImageFromFile(file),
				file->getFileName());
}

bool CGUIFont::load(glitch::io::IIrrXMLReader<wchar_t, glitch::IReferenceCounted> *xml)
{
	if (!m_spriteBank)
		return false;

	while (xml->read())
	{
		if (io::EXN_ELEMENT == xml->getNodeType())
		{
			if (core::stringw(L"Texture") == xml->getNodeName())
			{
				// add a texture
				core::stringc fn = core::stringw2stringc(xml->getAttributeValue(L"filename"));
				unsigned int i = (unsigned int)xml->getAttributeValueAsInt(L"index");
				core::stringw alpha = xml->getAttributeValue(L"hasAlpha");

				while (i+1 > m_spriteBank->getTextureCount())
					m_spriteBank->addTexture(0);

				// disable mipmaps+filtering
				const unsigned int mipFlags = m_videoDriver->m_unk_60;
				m_videoDriver->setOption(CREATE_MIP_MAPS, false);

				// load texture
				const boost::intrusive_ptr<glitch::video::ITexture> tex = m_videoDriver->m_textureManager->getTexture(fn.c_str(), static_cast<const char *>(0));
				if (tex) {
					tex->setMinFilter(0);
					tex->setMagFilter(0);
				}
				m_spriteBank->setTexture(i, tex);

				// set previous mip-map+filter state
				m_videoDriver->setOption(CREATE_MIP_MAPS, (mipFlags & CREATE_MIP_MAPS) != 0);

				// couldn't load texture, abort.
				if (!m_spriteBank->getTexture(i))
				{
					os::Printer::log("Unable to load all textures in the font, aborting", ELOGL_3);
					return false;
				}
				else
				{
					// colorkey texture rather than alpha channel?
					if (alpha == core::stringw(L"false"))
						m_videoDriver->m_textureManager->makeColorKeyTexture(m_spriteBank->getTexture(i), core::position2d<int>(0,0));
				}
			} 
			else if (core::stringw(L"c") == xml->getNodeName())
			{
				// adding a character to this font
				
				SFontArea a = SFontArea();
				SGUISpriteFrame f;
				SGUISprite s = SGUISprite();
				s.m_unk_C = 0;
				core::recti rectangle;

				
				a.m_unk_0		= xml->getAttributeValueAsInt(L"u");
				a.m_unk_4		= xml->getAttributeValueAsInt(L"o");
				a.m_unk_C		= m_spriteBank->getSprites().size();
				int texno		= xml->getAttributeValueAsInt(L"i");

				// parse rectangle
				core::stringc rectstr	= core::stringw2stringc(xml->getAttributeValue(L"r"));
				wchar_t ch				= xml->getAttributeValue(L"c")[0];

				const char *c = rectstr.c_str();
				int val;
				val = 0;
				while (*c >= '0' && *c <= '9') 
				{ 
					val *= 10; 
					val += *c - '0'; 
					c++;
				}
				rectangle.UpperLeftCorner.X = val;
				while (*c == L' ' || *c == L',') c++;

				val = 0;
				while (*c >= '0' && *c <= '9') 
				{ 
					val *= 10; 
					val += *c - '0'; 
					c++;
				}
				rectangle.UpperLeftCorner.Y = val;
				while (*c == L' ' || *c == L',') c++;

				val = 0;
				while (*c >= '0' && *c <= '9') 
				{ 
					val *= 10; 
					val += *c - '0'; 
					c++;
				}
				rectangle.LowerRightCorner.X = val;
				while (*c == L' ' || *c == L',') c++;

				val = 0;
				while (*c >= '0' && *c <= '9') 
				{ 
					val *= 10; 
					val += *c - '0'; 
					c++;
				}
				rectangle.LowerRightCorner.Y = val;

				m_unk_14.insert(std::make_pair(ch, static_cast<int>(m_unk_8.size())));

				// make frame
				f.m_unk_4 = 	m_spriteBank->getPositions().size();
				f.m_unk_0 = texno;

				// add frame to sprite
				s.m_unk_0.push_back(f);
				s.m_unk_C = 0;

				// add rectangle to sprite bank
				m_spriteBank->getPositions().push_back(rectangle);
				a.m_unk_8 = rectangle.getWidth();

				// add sprite to sprite bank
				m_spriteBank->getSprites().push_back(s);

				// add character to font
				m_unk_8.push_back(a);
			}
		}
	}

	// set bad character
	m_unk_38 = getAreaFromCharacter(L' ');

	setMaxHeight();

	return true;
}

void CGUIFont::drawInTexture(const char *a1, const boost::intrusive_ptr<glitch::video::ITexture> &a2, glitch::core::recti a3, glitch::video::SColor a4, bool a5, bool a6)
{
}

void CGUIFont::drawInTexture(const wchar_t *a1, const boost::intrusive_ptr<glitch::video::ITexture> &a2, glitch::core::recti a3, glitch::video::SColor a4, bool a5, bool a6)
{
}

void CGUIFont::draw(const char *text, const glitch::core::recti &recti2, glitch::video::SColor color, bool enabled, bool enabled2, const glitch::core::recti *recti3)
{
}

void CGUIFont::setTracking(int value)
{
}

int CGUIFont::getTracking() const
{
    return 0;
}

EGUI_FONT_TYPE CGUIFont::getType() const
{
    return EGFT_BITMAP;
}

void CGUIFont::setBorder(unsigned int value, glitch::video::SColor color)
{
}

EGUI_FONT_TYPE IGUIFont::getType() const
{
    return EGFT_CUSTOM;
}

}}
