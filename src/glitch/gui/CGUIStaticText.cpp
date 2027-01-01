// Copyright (C) 2002-2008 Nikolaus Gebhardt
// This file is part of the "Irrlicht Engine", version 1.5. It is altered: changed as in the engine of the game.
// For conditions of distribution and use, see copyright notice in irrlicht.h

#include "glitch/gui/CGUIStaticText.h"
#include "glitch/gui/IGUIElement_bodies.h"
#include "glitch/video/C2DDriver.h"
#include "glitch/io/IAttributes.h"
#include "glitch/gui/IGUIElement.h"
#include "glitch/gui/IGUIEnvironment.h"
#include "glitch/gui/IGUIFont.h"
#include "glitch/gui/IGUISkin.h"
#include "glitch/gui/IGUIStaticText.h"
#include "glitch/video/IVideoDriver.h"
#include "glitch/io/SAttributeReadWriteOptions.h"
#include "glitch/video/SColor.h"
#include "glitch/irrEnums.h"
#include "glitch/irrNames.h"
#include "glitch/irrString.h"

namespace glitch { namespace gui {

// inline in the headers of the original
HEADER_INLINE IGUIStaticText::IGUIStaticText(IGUIEnvironment *environment, IGUIElement *parent, int id, core::recti rectangle)
	: IGUIElement(EGUIET_STATIC_TEXT, environment, parent, id, rectangle)
{
}

HEADER_INLINE IGUIStaticText::~IGUIStaticText()
{
}

void CGUIStaticText::draw()
{
	if (!m_visible)
		return;

	IGUISkin* skin = m_cguiEnvironment->getSkin();
	if (!skin)
		return;
	video::IVideoDriver* driver = m_cguiEnvironment->getVideoDriver();

	core::recti frameRect(m_unk_24);

	// draw background

	if (m_drawBackground)
	{
		video::C2DDriver::draw2DRectangle(driver, m_unk_DB, frameRect, &m_unk_34);
	}

	// draw the border

	if (m_drawBorder)
	{
		skin->draw3DSunkenPane(this, video::SColor(0, 0, 0, 0), true, false, frameRect, &m_unk_34);
		frameRect.UpperLeftCorner.X += skin->getSize(EGUIDS_TEXT_DISTANCE_X);
	}

	// draw the text
	if (m_text.size())
	{
		IGUIFont* font = m_overrideFont;
		if (!m_overrideFont)
			font = skin->getFont();

		if (font)
		{
			if (!m_isWordWrapEnabled)
			{
				if (m_vTextAlign == EGUIA_LOWER_RIGHT)
				{
					frameRect.UpperLeftCorner.Y = frameRect.LowerRightCorner.Y - 
						font->getDimension(L"A").Height - font->getKerningHeight();
				}
				if (m_hTextAlign == EGUIA_LOWER_RIGHT)
				{
					frameRect.UpperLeftCorner.X = frameRect.LowerRightCorner.X - 
						font->getDimension(m_text.c_str()).Width;
				}

				font->draw(m_text.c_str(), frameRect,
					m_isOverrideColorEnabled ? m_overrideColor : skin->getColor(m_enabled ? EGUIDC_BUTTON_TEXT : EGUIDC_GRAY_TEXT),
					m_hTextAlign == EGUIA_CENTER, m_vTextAlign == EGUIA_CENTER, &m_unk_34);
			}
			else
			{
				if (font != m_referenceCounted)
					breakText();

				core::recti r = frameRect;
				int height = font->getDimension(L"A").Height + font->getKerningHeight();
				int totalHeight = height * m_unk_BC.size() + font->getTracking() * (m_unk_BC.size() - 1);
				if (m_vTextAlign == EGUIA_CENTER)
				{
					r.UpperLeftCorner.Y = r.getCenter().Y - (totalHeight / 2);
				}
				else if (m_vTextAlign == EGUIA_LOWER_RIGHT)
				{
					r.UpperLeftCorner.Y = r.LowerRightCorner.Y - totalHeight;
				}

				for (unsigned int i=0; i<m_unk_BC.size(); ++i)
				{
					if (m_hTextAlign == EGUIA_LOWER_RIGHT)
					{
						r.UpperLeftCorner.X = frameRect.LowerRightCorner.X - 
							font->getDimension(m_unk_BC[i].c_str()).Width;
					}

					font->draw(m_unk_BC[i].c_str(), r,
						m_isOverrideColorEnabled ? m_overrideColor : skin->getColor(m_enabled ? EGUIDC_BUTTON_TEXT : EGUIDC_GRAY_TEXT),
						m_hTextAlign == EGUIA_CENTER, false, &m_unk_34);

					r.LowerRightCorner.Y += height + font->getTracking();
					r.UpperLeftCorner.Y += height + font->getTracking();
				}
			}
		}
	}

	IGUIElement::draw();
}

void CGUIStaticText::setOverrideFont(glitch::gui::IGUIFont *font)
{
	if (m_overrideFont == font)
		return;

	if (m_overrideFont)
		m_overrideFont->drop();

	m_overrideFont = font;

	if (m_overrideFont)
		m_overrideFont->grab();

	breakText();
}

void CGUIStaticText::setWordWrap(bool enable)
{
	m_isWordWrapEnabled = enable;
	breakText();
}

void CGUIStaticText::setText(const wchar_t *text)
{
	IGUIElement::setText(text);
	breakText();
}

void CGUIStaticText::updateAbsolutePosition()
{
	IGUIElement::updateAbsolutePosition();
	breakText();
}

void CGUIStaticText::breakText()
{
	IGUISkin* skin = m_cguiEnvironment->getSkin();

	if (!m_isWordWrapEnabled || !skin)
		return;

	m_unk_BC.clear();

	IGUIFont* font = m_overrideFont;
	if (!m_overrideFont)
		font = skin->getFont();

	if (!font)
		return;

	m_referenceCounted = font;

	core::stringw line;
	core::stringw word;
	core::stringw whitespace;
	int size = m_text.size();
	int length = 0;
	int elWidth = m_unk_14.getWidth() - 6;
	wchar_t c;

	for (int i=0; i<size; ++i)
	{
		c = m_text[i];
		bool lineBreak = false;

		if (c == L'\r') // Mac or Windows breaks
		{
			lineBreak = true;
			if (m_text.begin()[i+1] == L'\n') // Windows breaks
			{
				m_text.erase(i+1);
				--size;
			}
			c = ' ';
		}
		else if (c == L'\n') // Unix breaks
		{
			lineBreak = true;
			c = ' ';
		}

		if (c == L' ' || c == L'-' || c == 0 || i == (size-1))
		{
			if (word.size() || i == (size-1))
			{
				// here comes the next whitespace, look if
				// we can break the last word to the next line.
				int whitelgth = font->getDimension(whitespace.c_str()).Width;
				int worldlgth = font->getDimension(word.c_str()).Width;

				if (i == (size-1))
				{
					// the last character belongs to the word
					core::stringw last(L"");
					last += c;
					worldlgth += font->getDimension(last.c_str()).Width;
				}

				length += whitelgth + worldlgth;

				if (length >= elWidth)
				{
					// break to next line
					if (whitespace == L"-")
						line += whitespace;
					m_unk_BC.push_back(line);
					line = word;
					length = worldlgth;
				}
				else
				{
					// add word to line
					line += whitespace;
					line += word;
				}

				word = L"";
				whitespace = L"";
			}

			whitespace += c;

			// compute line break
			if (lineBreak)
			{
				line += whitespace;
				line += word;
				m_unk_BC.push_back(line);
				line = L"";
				word = L"";
				whitespace = L"";
				length = 0;
			}
		}
		else
		{
			// yippee this is a word..
			word += c;
		}
	}

	line += whitespace;
	line += word;
	m_unk_BC.push_back(line);
}

CGUIStaticText::~CGUIStaticText()
{
	if (m_overrideFont)
		m_overrideFont->drop();
}

void CGUIStaticText::deserializeAttributes(glitch::io::IAttributes *in, glitch::io::SAttributeReadWriteOptions *options)
{
	IGUIStaticText::deserializeAttributes(in,options);

	m_drawBorder = in->getBool("Border");
	m_overrideColor = in->getColor("OverrideColor");

	enableOverrideColor(in->getBool("OverrideColorEnabled"));
	setWordWrap(in->getBool("WordWrap"));
	m_drawBackground = in->getBool("Background");

	setTextAlignment( (EGUI_ALIGNMENT) in->getEnum("HTextAlign", GUIAlignmentNames),
                      (EGUI_ALIGNMENT) in->getEnum("VTextAlign", GUIAlignmentNames));

	// OverrideFont = in->getFont("OverrideFont");
}

CGUIStaticText::CGUIStaticText(const wchar_t *text, bool border, glitch::gui::IGUIEnvironment *environment, glitch::gui::IGUIElement *parent, int id, const glitch::core::recti &rectangle, bool background)
: IGUIStaticText(environment, parent, id, rectangle), m_drawBorder(border), 
	m_hTextAlign(EGUIA_UPPER_LEFT), m_vTextAlign(EGUIA_UPPER_LEFT),
	m_isOverrideColorEnabled(false), m_isWordWrapEnabled(false), m_drawBackground(background),
	m_overrideColor(video::SColor(101,255,255,255)), m_unk_DB(video::SColor(101,210,210,210)),
	m_overrideFont(0), m_referenceCounted(0)
{

	m_text = text ? text : L"";
	if (environment && environment->getSkin())
	{
		m_unk_DB = environment->getSkin()->getColor(gui::EGUIDC_3_DFACE);
	}
}

void CGUIStaticText::serializeAttributes(glitch::io::IAttributes *out, glitch::io::SAttributeReadWriteOptions *options) const
{
	IGUIStaticText::serializeAttributes(out,options);

	out->addBool	("Border",              m_drawBorder);
	out->addBool	("OverrideColorEnabled",m_isOverrideColorEnabled);
	out->addBool	("WordWrap",		m_isWordWrapEnabled);
	out->addBool	("Background",          m_drawBackground);
	out->addColor	("OverrideColor",       m_overrideColor);
	out->addEnum("HTextAlign", static_cast<int>(m_hTextAlign), GUIAlignmentNames);
	out->addEnum("VTextAlign", static_cast<int>(m_vTextAlign), GUIAlignmentNames);

	// out->addFont ("OverrideFont",	OverrideFont);
}

int CGUIStaticText::getTextHeight() const
{
	IGUISkin* skin = m_cguiEnvironment->getSkin();

	if (!skin)
		return 0;

	IGUIFont* font = m_overrideFont;
	if (!m_overrideFont)
		font = skin->getFont();

	if (!font)
		return 0;

	int height = font->getDimension(L"A").Height + font->getKerningHeight();

	if (m_isWordWrapEnabled)
		height *= m_unk_BC.size();

	return height;
}

int CGUIStaticText::getTextWidth() const
{
	IGUIFont * font = m_overrideFont;

	if(!m_overrideFont)
	{
		IGUISkin * skin = m_cguiEnvironment->getSkin();
		if(skin)
			font = skin->getFont();
	}

	if(!font)
		return 0;

	if(m_isWordWrapEnabled)
	{
		int widest = 0;

		for(unsigned int line = 0; line < m_unk_BC.size(); ++line)
		{
			int width = font->getDimension(m_unk_BC[line].c_str()).Width;

			if(width > widest)
				widest = width;
		}

		return widest;
	}
	else
	{
		return font->getDimension(m_text.c_str()).Width;
	}
}

bool CGUIStaticText::isWordWrapEnabled() const
{
		return m_isWordWrapEnabled;
}

bool CGUIStaticText::isOverrideColorEnabled() const
{
		return m_isOverrideColorEnabled;
}

void CGUIStaticText::enableOverrideColor(bool enable)
{
	m_isOverrideColorEnabled = enable;
}

const glitch::video::SColor &CGUIStaticText::getOverrideColor() const
{
	return m_overrideColor;
}

void CGUIStaticText::setTextAlignment(glitch::gui::EGUI_ALIGNMENT horizontal, glitch::gui::EGUI_ALIGNMENT vertical)
{
	m_hTextAlign = horizontal;
	m_vTextAlign = vertical;
}

void CGUIStaticText::setDrawBorder(bool draw)
{
	m_drawBorder = draw;
}

void CGUIStaticText::setDrawBackground(bool draw)
{
	m_drawBackground = draw;
}

void CGUIStaticText::setBackgroundColor(glitch::video::SColor color)
{
	m_unk_DB = color;
	m_drawBackground = true;
}

void CGUIStaticText::setOverrideColor(glitch::video::SColor color)
{
	m_overrideColor = color;
	m_isOverrideColorEnabled = true;
}

glitch::gui::IGUIFont *CGUIStaticText::getOverrideFont() const
{
	return m_overrideFont;
}

}}
