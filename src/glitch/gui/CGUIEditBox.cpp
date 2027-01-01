// Copyright (C) 2002-2008 Nikolaus Gebhardt
// This file is part of the "Irrlicht Engine", version 1.5. It is altered: changed as in the engine of the game.
// For conditions of distribution and use, see copyright notice in irrlicht.h

#include "glitch/gui/CGUIEditBox.h"
#include "glitch/gui/IGUIElement_bodies.h"
#include "glitch/io/IAttributes.h"
#include "glitch/gui/IGUIEditBox.h"
#include "glitch/gui/IGUIElement.h"
#include "glitch/gui/IGUIEnvironment.h"
#include "glitch/gui/IGUIFont.h"
#include "glitch/gui/IGUISkin.h"
#include "glitch/io/SAttributeReadWriteOptions.h"
#include "glitch/video/SColor.h"
#include "glitch/SEvent.h"
#include "glitch/os/Timer.h"
#include "glitch/irrEnums.h"
#include "glitch/irrNames.h"
#include "glitch/irrString.h"
#include "glitch/IOSOperator.h"
#include "glitch/gui/IGUIToolBar.h"

namespace glitch { namespace core {
glitch::core::stringc stringw2stringc(const glitch::core::stringw &);
glitch::core::stringc stringw2stringc(const wchar_t *);
}}

namespace glitch { namespace core {
stringw stringc2stringw(const char *);
}}

namespace glitch { namespace gui {

// inline in the headers of the original
HEADER_INLINE IGUIEditBox::IGUIEditBox(IGUIEnvironment *environment, IGUIElement *parent, int id, core::recti rectangle)
	: IGUIElement(EGUIET_EDIT_BOX, environment, parent, id, rectangle)
{
}

HEADER_INLINE IGUIEditBox::~IGUIEditBox()
{
}

CGUIEditBox::CGUIEditBox(const wchar_t *text, bool border, glitch::gui::IGUIEnvironment *environment, glitch::gui::IGUIElement *parent, int id, const glitch::core::recti &rectangle)
: IGUIEditBox(environment, parent, id, rectangle), m_unk_BC(false),
	m_unk_BD(border), m_unk_BE(false), m_unk_C0(0), m_unk_C4(0),
	m_overrideColor(video::SColor(101,255,255,255)),
	m_unk_CC(0), m_unk_D0(0), m_unk_DC(0), m_unk_E0(0), m_unk_E4(0), m_max(0),
	m_isWordWrapEnabled(false), m_multiLine(false), m_autoScroll(true), m_isPasswordBox(false),
	m_unk_F0(L'*'),
	m_hTextAlign(EGUIA_UPPER_LEFT), m_vTextAlign(EGUIA_CENTER),
	m_unk_114(0,0,1,1), m_unk_124(rectangle)

{

	m_text = text ? text : L"";

	m_iosOperator = environment->getOSOperator();

	if (m_iosOperator)
		m_iosOperator->grab();

	// this element can be tabbed to
	setTabStop(true);
	setTabOrder(-1);

	IGUISkin *skin = m_cguiEnvironment->getSkin();
	if (m_unk_BD && skin)
	{
		m_unk_124.UpperLeftCorner.X += skin->getSize(EGUIDS_TEXT_DISTANCE_X)+1;
		m_unk_124.UpperLeftCorner.Y += skin->getSize(EGUIDS_TEXT_DISTANCE_Y)+1;
		m_unk_124.LowerRightCorner.X -= skin->getSize(EGUIDS_TEXT_DISTANCE_X)+1;
		m_unk_124.LowerRightCorner.Y -= skin->getSize(EGUIDS_TEXT_DISTANCE_Y)+1;
	}

	breakText();
	calculateScrollPos();
}

void CGUIEditBox::setOverrideFont(glitch::gui::IGUIFont *font)
{
	if (m_unk_CC)
		m_unk_CC->drop();

	m_unk_CC = font;

	if (m_unk_CC)
		m_unk_CC->grab();

	breakText();
}

void CGUIEditBox::setWordWrap(bool enable)
{
	m_isWordWrapEnabled = enable;
	breakText();
}

void CGUIEditBox::updateAbsolutePosition()
{
	IGUIElement::updateAbsolutePosition();
	breakText();
}

bool CGUIEditBox::onEvent(const glitch::SEvent &event)
{
	if (m_enabled)
	{

		switch(event.m_unk_0)
		{
		case EET_GUI_EVENT:
			if (event.m_unk_10 == EGET_ELEMENT_FOCUS_LOST)
			{
				if (event.m_iguiElement == this)
				{
					m_unk_BC = false;
					m_unk_C0 = 0;
					m_unk_C4 = 0;
				}
			}
			break;
		case EET_KEY_INPUT_EVENT:
			if (processKey(event))
				return true;
			break;
		case EET_MOUSE_INPUT_EVENT:
			if (processMouse(event))
				return true;
			break;
		default:
			break;
		}
	}

	return IGUIElement::onEvent(event);
}

void CGUIEditBox::draw()
{
	if (!m_visible)
		return;

	bool focus = m_cguiEnvironment->hasFocus(this);

	IGUISkin* skin = m_cguiEnvironment->getSkin();
	if (!skin)
		return;

	m_unk_124 = m_unk_24;

	// draw the border

	if (m_unk_BD)
	{
		skin->draw3DSunkenPane(this, skin->getColor(EGUIDC_WINDOW),
			false, true, m_unk_124, &m_unk_34);

		m_unk_124.UpperLeftCorner.X += skin->getSize(EGUIDS_TEXT_DISTANCE_X)+1;
		m_unk_124.UpperLeftCorner.Y += skin->getSize(EGUIDS_TEXT_DISTANCE_Y)+1;
		m_unk_124.LowerRightCorner.X -= skin->getSize(EGUIDS_TEXT_DISTANCE_X)+1;
		m_unk_124.LowerRightCorner.Y -= skin->getSize(EGUIDS_TEXT_DISTANCE_Y)+1;
	}
	core::recti localClipRect = m_unk_124;
	localClipRect.clipAgainst(m_unk_34);

	// draw the text

	IGUIFont* font = m_unk_CC;
	if (!m_unk_CC)
		font = skin->getFont();

	int cursorLine = 0;
	int charcursorpos = 0;

	if (font)
	{
		if (m_unk_D0 != font)
			breakText();

		// calculate cursor pos

		core::stringw *txtLine = &m_text;
		int startPos = 0;

		core::stringw s, s2;

		// get mark position
		bool ml = (!m_isPasswordBox && (m_isWordWrapEnabled || m_multiLine));
		int realmbgn = m_unk_C0 < m_unk_C4 ? m_unk_C0 : m_unk_C4;
		int realmend = m_unk_C0 < m_unk_C4 ? m_unk_C4 : m_unk_C0;
		int hlineStart = ml ? getLineFromPos(realmbgn) : 0;
		int hlineCount = ml ? getLineFromPos(realmend) - hlineStart + 1 : 1;
		int lineCount  = ml ? m_unk_FC.size() : 1;

		// Save the override color information.
		// Then, alter it if the edit box is disabled.
		bool prevOver = m_unk_BE;
		video::SColor prevColor = m_overrideColor;

		if (m_text.size())
		{
			if (!m_enabled && !m_unk_BE)
			{
				m_unk_BE = true;
				m_overrideColor = skin->getColor(EGUIDC_GRAY_TEXT);
			}

			for (int i=0; i < lineCount; ++i)
			{
				setTextRect(i);

				// clipping test - don't draw anything outside the visible area
				core::recti c = localClipRect;
				c.clipAgainst(m_unk_114);
				if (!c.isValid())
					continue;

				// get current line
				if (m_isPasswordBox)
				{
					if (m_unk_FC.size() != 1)
					{
						m_unk_FC.clear();
						m_unk_FC.push_back(core::stringw());
					}
					if (m_unk_FC[0].size() != m_text.size())
					{
						m_unk_FC[0] = m_text;
						for (unsigned int q = 0; q < m_text.size(); ++q)
						{
							m_unk_FC[0] [q] = m_unk_F0;
						}
					}
					txtLine = &m_unk_FC[0];
					startPos = 0;
				}
				else
				{
					txtLine = ml ? &m_unk_FC[i] : &m_text;
					startPos = ml ? m_unk_108[i] : 0;
				}


				// draw normal text
				font->draw(txtLine->c_str(), m_unk_114,
					m_unk_BE ? m_overrideColor : skin->getColor(EGUIDC_BUTTON_TEXT),
					false, true, &localClipRect);

				// draw mark and marked text
				if (focus && m_unk_C0 != m_unk_C4 && i >= hlineStart && i < hlineStart + hlineCount)
				{

					int mbegin = 0, mend = 0;
					int lineStartPos = 0, lineEndPos = txtLine->size();

					if (i == hlineStart)
					{
						// highlight start is on this line
						s = txtLine->substr(0, realmbgn - startPos);
						mbegin = font->getDimension(s.c_str()).Width;
						lineStartPos = realmbgn - startPos;
					}
					if (i == hlineStart + hlineCount - 1)
					{
						// highlight end is on this line
						s2 = txtLine->substr(0, realmend - startPos);
						mend = font->getDimension(s2.c_str()).Width;
						lineEndPos = (int)s2.size();
					}
					else
						mend = font->getDimension(txtLine->c_str()).Width;

					m_unk_114.UpperLeftCorner.X += mbegin;
					m_unk_114.LowerRightCorner.X = m_unk_114.UpperLeftCorner.X + mend - mbegin;

					// draw mark
					skin->draw2DRectangle(this, skin->getColor(EGUIDC_HIGHLIGHT), m_unk_114, &localClipRect);

					// draw marked text
					s = txtLine->substr(lineStartPos, lineEndPos - lineStartPos);

					if (s.size())
						font->draw(s.c_str(), m_unk_114,
							m_unk_BE ? m_overrideColor : skin->getColor(EGUIDC_HIGHLIGHT_TEXT),
							false, true, &localClipRect);

				}
			}

			// Return the override color information to its previous settings.
			m_unk_BE = prevOver;
			m_overrideColor = prevColor;
		}

		// draw cursor

		if (m_isWordWrapEnabled || m_multiLine)
		{
			cursorLine = getLineFromPos(m_unk_DC);
			txtLine = &m_unk_FC[cursorLine];
			startPos = m_unk_108[cursorLine];
		}
		s = txtLine->substr(0,m_unk_DC-startPos);
		charcursorpos = font->getDimension(s.c_str()).Width;

		if (focus && (os::Timer::getTime() - m_unk_D8) % 700 < 350)
		{
			setTextRect(cursorLine);
			m_unk_114.UpperLeftCorner.X += charcursorpos;

			font->draw(L"_", m_unk_114,
				m_unk_BE ? m_overrideColor : skin->getColor(EGUIDC_BUTTON_TEXT),
				false, true, &localClipRect);
		}
	}

	// draw children
	IGUIElement::draw();
}

void CGUIEditBox::setText(const wchar_t *text)
{
	m_text = text;
	m_unk_DC = 0;
	m_unk_E0 = 0;
	m_unk_C0 = 0;
	m_unk_C4 = 0;
	breakText();
}

void CGUIEditBox::breakText()
{
	IGUISkin* skin = m_cguiEnvironment->getSkin();

	if ((!m_isWordWrapEnabled && !m_multiLine) || !skin)
		return;

	m_unk_FC.clear(); // need to reallocate :/
	m_unk_108.resize(0);

	IGUIFont* font = m_unk_CC;
	if (!m_unk_CC)
		font = skin->getFont();

	if (!font)
		return;

	m_unk_D0 = font;

	core::stringw line;
	core::stringw word;
	core::stringw whitespace;
	int lastLineStart = 0;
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
			c = ' ';
			if (m_text[i+1] == L'\n') // Windows breaks
			{
				m_text.erase(i+1, 1);
				--size;
			}
		}
		else if (c == L'\n') // Unix breaks
		{
			lineBreak = true;
			c = ' ';
		}

		// don't break if we're not a multi-line edit box
		if (!m_multiLine)
			lineBreak = false;

		if (c == L' ' || c == 0 || i == (size-1))
		{
			if (word.size())
			{
				// here comes the next whitespace, look if
				// we can break the last word to the next line.
				int whitelgth = font->getDimension(whitespace.c_str()).Width;
				int worldlgth = font->getDimension(word.c_str()).Width;

				if (m_isWordWrapEnabled && length + worldlgth + whitelgth > elWidth)
				{
					// break to next line
					length = worldlgth;
					m_unk_FC.push_back(line);
					m_unk_108.push_back(lastLineStart);
					lastLineStart = i - (int)word.size();
					line = word;
				}
				else
				{
					// add word to line
					line += whitespace;
					line += word;
					length += whitelgth + worldlgth;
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
				m_unk_FC.push_back(line);
				m_unk_108.push_back(lastLineStart);
				lastLineStart = i+1;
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
	m_unk_FC.push_back(line);
	m_unk_108.push_back(lastLineStart);

	// the text can be shorter than before
	if (static_cast<unsigned int>(m_unk_DC) > m_text.size())
		m_unk_DC = m_text.size();
}

void CGUIEditBox::serializeAttributes(glitch::io::IAttributes *out, glitch::io::SAttributeReadWriteOptions *options) const
{
	// IGUIEditBox::serializeAttributes(out,options);

	out->addBool  ("OverrideColorEnabled",m_unk_BE );
	out->addColor ("OverrideColor",       m_overrideColor);
	// out->addFont("OverrideFont",OverrideFont);
	out->addInt   ("MaxChars",            m_max);
	out->addBool  ("WordWrap",            m_isWordWrapEnabled);
	out->addBool  ("MultiLine",           m_multiLine);
	out->addBool  ("AutoScroll",          m_autoScroll);
	out->addBool  ("PasswordBox",         m_isPasswordBox);
	core::stringw ch = L" ";
	*ch.begin() = m_unk_F0;
	out->addString("PasswordChar",        ch.c_str());
	out->addEnum("HTextAlign", static_cast<int>(m_hTextAlign), GUIAlignmentNames);
	out->addEnum("VTextAlign", static_cast<int>(m_vTextAlign), GUIAlignmentNames);

	IGUIEditBox::serializeAttributes(out,options);
}

void CGUIEditBox::setMax(unsigned int max)
{
	m_max = max;

	if (m_text.size() > m_max && m_max != 0)
		m_text = m_text.substr(0, m_max);
}

void CGUIEditBox::deserializeAttributes(glitch::io::IAttributes *in, glitch::io::SAttributeReadWriteOptions *options)
{
	IGUIEditBox::deserializeAttributes(in,options);

	setOverrideColor(in->getColor("OverrideColor"));
	enableOverrideColor(in->getBool("OverrideColorEnabled"));
	setMax(in->getInt("MaxChars"));
	setWordWrap(in->getBool("WordWrap"));
	setMultiLine(in->getBool("MultiLine"));
	setAutoScroll(in->getBool("AutoScroll"));
	core::stringw ch = in->getStringW("PasswordChar");

	if (!ch.size())
		setPasswordBox(in->getBool("PasswordBox"));
	else
		setPasswordBox(in->getBool("PasswordBox"), *ch.begin());

	setTextAlignment( (EGUI_ALIGNMENT) in->getEnum("HTextAlign", GUIAlignmentNames),
                      (EGUI_ALIGNMENT) in->getEnum("VTextAlign", GUIAlignmentNames));

	// setOverrideFont(in->getFont("OverrideFont"));
}

CGUIEditBox::~CGUIEditBox()
{
	if (m_unk_CC)
		m_unk_CC->drop();

	if (m_iosOperator)
		m_iosOperator->drop();
}

bool CGUIEditBox::processMouse(const glitch::SEvent &event)
{
	switch(event.m_mouseEvent)
	{
	case glitch::EMIE_LMOUSE_LEFT_UP:
		if (m_cguiEnvironment->hasFocus(this))
		{
			m_unk_DC = getCursorPos(event.m_mouseX, event.m_mouseY);
			if (m_unk_BC)
				m_unk_C4 = m_unk_DC;
			m_unk_BC = false;
			calculateScrollPos();
			return true;
		}
		break;
	case glitch::EMIE_MOUSE_MOVED:
		{
			if (m_unk_BC)
			{
				m_unk_DC = getCursorPos(event.m_mouseX, event.m_mouseY);
				m_unk_C4 = m_unk_DC;
				calculateScrollPos();
				return true;
			}
		}
		break;
	case EMIE_LMOUSE_PRESSED_DOWN:
		if (!m_cguiEnvironment->hasFocus(this))
		{
			m_unk_D8 = os::Timer::getTime();
			m_unk_BC = true;
			m_unk_DC = getCursorPos(event.m_mouseX, event.m_mouseY);
			m_unk_C0 = m_unk_DC;
			m_unk_C4 = m_unk_DC;
			calculateScrollPos();
			return true;
		}
		else
		{
			if (!m_unk_34.isPointInside(
				core::position2d<int>(event.m_mouseX, event.m_mouseY)))
			{
				return false;
			}
			else
			{
				// move cursor
				m_unk_DC = getCursorPos(event.m_mouseX, event.m_mouseY);

				if (!m_unk_BC)
					m_unk_C0 = m_unk_DC;

				m_unk_BC = true;
				m_unk_C4 = m_unk_DC;
				calculateScrollPos();
				return true;
			}
		}
	default:
		break;
	}

	return false;
}

void CGUIEditBox::calculateScrollPos()
{
	if (!m_autoScroll)
		return;

	// calculate horizontal scroll position
	int cursLine = getLineFromPos(m_unk_DC);
	setTextRect(cursLine);

	// don't do horizontal scrolling when wordwrap is enabled.
	if (!m_isWordWrapEnabled)
	{
		// get cursor position
		IGUIFont* font = m_unk_CC;
		IGUISkin* skin = m_cguiEnvironment->getSkin();
		if (!m_unk_CC)
			font = skin->getFont();

		core::stringw *txtLine = m_multiLine ? &m_unk_FC[cursLine] : &m_text;
		int cPos = m_multiLine ? m_unk_DC - m_unk_108[cursLine] : m_unk_DC;

		int cStart = m_unk_114.UpperLeftCorner.X + m_unk_E0 +
			font->getDimension(txtLine->substr(0, cPos).c_str()).Width;

		int cEnd = cStart + font->getDimension(L"_ ").Width;

		if (m_unk_124.LowerRightCorner.X < cEnd)
			m_unk_E0 = cEnd - m_unk_124.LowerRightCorner.X;
		else if (m_unk_124.UpperLeftCorner.X > cStart)
			m_unk_E0 = cStart - m_unk_124.UpperLeftCorner.X;
		else
			m_unk_E0 = 0;

		// todo: adjust scrollbar

	}

	// vertical scroll position
	if (m_unk_124.LowerRightCorner.Y < m_unk_114.LowerRightCorner.Y + m_unk_E4)
		m_unk_E4 = m_unk_114.LowerRightCorner.Y - m_unk_124.LowerRightCorner.Y + m_unk_E4;

	else if (m_unk_124.UpperLeftCorner.Y > m_unk_114.UpperLeftCorner.Y + m_unk_E4)
		m_unk_E4 = m_unk_114.UpperLeftCorner.Y - m_unk_124.UpperLeftCorner.Y + m_unk_E4;
	else
		m_unk_E4 = 0;

	// todo: adjust scrollbar
}

void CGUIEditBox::setPasswordBox(bool passwordBox, wchar_t passwordChar)
{
	m_isPasswordBox = passwordBox;
	if (m_isPasswordBox)
	{
		m_unk_F0 = passwordChar;
		setMultiLine(false);
		setWordWrap(false);
		m_unk_FC.clear();
	}
}

glitch::core::dimension2d<int> CGUIEditBox::getTextDimension()
{
	core::recti ret;

	setTextRect(0);
	ret = m_unk_114;

	for (unsigned int i=1; i < m_unk_FC.size(); ++i)
	{
		setTextRect(i);
		ret.addInternalPoint(core::position2d<int>(m_unk_114.UpperLeftCorner.X, m_unk_114.UpperLeftCorner.Y));
		ret.addInternalPoint(core::position2d<int>(m_unk_114.LowerRightCorner.X, m_unk_114.LowerRightCorner.Y));
	}

	return ret.getSize();
}

int CGUIEditBox::getLineFromPos(int pos)
{
	if (!m_isWordWrapEnabled && !m_multiLine)
		return 0;

	int i=0;
	while (i < (int)m_unk_108.size())
	{
		if (m_unk_108[i] > pos)
			return i-1;
		++i;
	}
	return (int)m_unk_108.size() - 1;
}

int CGUIEditBox::getCursorPos(int x, int y)
{
	IGUIFont* font = m_unk_CC;
	IGUISkin* skin = m_cguiEnvironment->getSkin();
	if (!m_unk_CC)
		font = skin->getFont();

	unsigned int lineCount = 1;

	if (m_isWordWrapEnabled || m_multiLine)
		lineCount = m_unk_FC.size();

	core::stringw *txtLine=0;
	int startPos=0;
	x+=3;

	for (unsigned int i=0; i < lineCount; ++i)
	{
		setTextRect(i);
		if (i == 0 && y < m_unk_114.UpperLeftCorner.Y)
			y = m_unk_114.UpperLeftCorner.Y;
		if (i == lineCount - 1 && y > m_unk_114.LowerRightCorner.Y )
			y = m_unk_114.LowerRightCorner.Y;

		// is it inside this region?
		if (y >= m_unk_114.UpperLeftCorner.Y && y <= m_unk_114.LowerRightCorner.Y)
		{
			// we've found the clicked line
			txtLine = (m_isWordWrapEnabled || m_multiLine) ? &m_unk_FC[i] : &m_text;
			startPos = (m_isWordWrapEnabled || m_multiLine) ? m_unk_108[i] : 0;
			break;
		}
	}

	if (x < m_unk_114.UpperLeftCorner.X)
		x = m_unk_114.UpperLeftCorner.X;

	int idx = font->getCharacterFromPos(txtLine->c_str(), x - m_unk_114.UpperLeftCorner.X);

	// click was on or left of the line
	if (idx != -1)
		return idx + startPos;

	// click was off the right edge of the line, go to end.
	return txtLine->size() + startPos;
}

void CGUIEditBox::setTextRect(int line)
{
	core::dimension2di d;
	int lineCount = 1;

	IGUIFont* font = m_unk_CC;
	IGUISkin* skin = m_cguiEnvironment->getSkin();
	if (!font)
		font = skin->getFont();

	// get text dimension
	if (m_isWordWrapEnabled || m_multiLine)
	{
		lineCount = m_unk_FC.size();
		d = font->getDimension(m_unk_FC[line].c_str());
	}
	else
	{
		d = font->getDimension(m_text.c_str());
		d.Height = getAbsolutePosition().getHeight();
	}
	d.Height += font->getKerningHeight();

	// justification
	switch (m_hTextAlign)
	{
	case EGUIA_CENTER:
		// align to h centre
		m_unk_114.UpperLeftCorner.X = (m_unk_124.getWidth()/2) - (d.Width/2);
		m_unk_114.LowerRightCorner.X = (m_unk_124.getWidth()/2) + (d.Width/2);
		break;
	case EGUIA_LOWER_RIGHT:
		// align to right edge
		m_unk_114.UpperLeftCorner.X = m_unk_124.getWidth() - d.Width;
		m_unk_114.LowerRightCorner.X = m_unk_124.getWidth();
		break;
	default:
		// align to left edge
		m_unk_114.UpperLeftCorner.X = 0;
		m_unk_114.LowerRightCorner.X = d.Width;

	}

	switch (m_vTextAlign)
	{
	case EGUIA_CENTER:
		// align to v centre
		m_unk_114.UpperLeftCorner.Y =
			(m_unk_124.getHeight()/2) - (lineCount*d.Height)/2 + d.Height*line;
		break;
	case EGUIA_LOWER_RIGHT:
		// align to bottom edge
		m_unk_114.UpperLeftCorner.Y =
			m_unk_124.getHeight() - lineCount*d.Height + d.Height*line;
		break;
	default:
		// align to top edge
		m_unk_114.UpperLeftCorner.Y = d.Height*line;
		break;
	}

	m_unk_114.UpperLeftCorner.X  -= m_unk_E0;
	m_unk_114.LowerRightCorner.X -= m_unk_E0;
	m_unk_114.UpperLeftCorner.Y  -= m_unk_E4;
	m_unk_114.LowerRightCorner.Y = m_unk_114.UpperLeftCorner.Y + d.Height;

	m_unk_114 += core::position2d<int>(m_unk_124.UpperLeftCorner.X, m_unk_124.UpperLeftCorner.Y);

}


unsigned int CGUIEditBox::getMax() const
{
	return m_max;
}

bool CGUIEditBox::isAutoScrollEnabled() const
{
		return m_autoScroll;
}

void CGUIEditBox::setAutoScroll(bool enable)
{
	m_autoScroll = enable;
}

void CGUIEditBox::setTextAlignment(glitch::gui::EGUI_ALIGNMENT horizontal, glitch::gui::EGUI_ALIGNMENT vertical)
{
	m_hTextAlign = horizontal;
	m_vTextAlign = vertical;
}

bool CGUIEditBox::isPasswordBox() const
{
		return m_isPasswordBox;
}

bool CGUIEditBox::isMultiLineEnabled() const
{
		return m_multiLine;
}

void CGUIEditBox::setMultiLine(bool enable)
{
	m_multiLine = enable;
}

bool CGUIEditBox::isWordWrapEnabled() const
{
		return m_isWordWrapEnabled;
}

void CGUIEditBox::enableOverrideColor(bool enable)
{
	m_unk_BE = enable;
}

void CGUIEditBox::setDrawBorder(bool border)
{
	m_unk_BD = border;
}

void CGUIEditBox::setOverrideColor(glitch::video::SColor color)
{
	m_overrideColor = color;
	m_unk_BE = true;
}

void CGUIEditBox::inputChar(wchar_t c)
{
	if (!m_enabled)
		return;

	if (c != 0)
	{
		if (m_text.size() < m_max || m_max == 0)
		{
			core::stringw s;

			if (m_unk_C0 != m_unk_C4)
			{
				// replace marked text
				int realmbgn = m_unk_C0 < m_unk_C4 ? m_unk_C0 : m_unk_C4;
				int realmend = m_unk_C0 < m_unk_C4 ? m_unk_C4 : m_unk_C0;

				s = m_text.substr(0, realmbgn);
				const wchar_t text[2] = { c, 0 };
				s.append(text);
				s.append( m_text.substr(realmend, m_text.size()-realmend) );
				m_text = s;
				m_unk_DC = realmbgn+1;
			}
			else
			{
				// add new character
				s = m_text.substr(0, m_unk_DC);
				const wchar_t text[2] = { c, 0 };
				s.append(text);
				s.append( m_text.substr(m_unk_DC, m_text.size()-m_unk_DC) );
				m_text = s;
				++m_unk_DC;
			}

			m_unk_D8 = os::Timer::getTime();
			m_unk_C0 = 0;
			m_unk_C4 = 0;
		}
	}
	breakText();
}

bool CGUIEditBox::processKey(const glitch::SEvent &event)
{
	if (!event.m_isKeyPressed)
		return false;

	bool textChanged = false;

	// control shortcut handling

	if (event.m_isControl)
	{
		switch(event.m_key)
		{
		case KEY_KEY_A:
			// select all
			m_unk_C0 = 0;
			m_unk_C4 = m_text.size();
			break;
		case KEY_KEY_C:
			// copy to clipboard
			if (!m_isPasswordBox && m_iosOperator && m_unk_C0 != m_unk_C4)
			{
				int realmbgn = m_unk_C0 < m_unk_C4 ? m_unk_C0 : m_unk_C4;
				int realmend = m_unk_C0 < m_unk_C4 ? m_unk_C4 : m_unk_C0;

				const core::stringc s = core::stringw2stringc(m_text.substr(realmbgn, realmend - realmbgn).c_str());
				m_iosOperator->copyToClipboard(s.c_str());
			}
			break;
		case KEY_KEY_X:
			// cut to the clipboard
			if (!m_isPasswordBox && m_iosOperator && m_unk_C0 != m_unk_C4)
			{
				int realmbgn = m_unk_C0 < m_unk_C4 ? m_unk_C0 : m_unk_C4;
				int realmend = m_unk_C0 < m_unk_C4 ? m_unk_C4 : m_unk_C0;

				// copy
				const core::stringc sc = core::stringw2stringc(m_text.substr(realmbgn, realmend - realmbgn).c_str());
				m_iosOperator->copyToClipboard(sc.c_str());

				if (m_enabled)
				{
					// delete
					core::stringw s;
					s = m_text.substr(0, realmbgn);
					s.append( m_text.substr(realmend, m_text.size()-realmend) );
					m_text = s;

					m_unk_DC = realmbgn;
					m_unk_C0 = 0;
					m_unk_C4 = 0;
					textChanged = true;
				}
			}
			break;
		case KEY_KEY_V:
			if ( !m_enabled )
				break;

			// paste from the clipboard
			if (m_iosOperator)
			{
				int realmbgn = m_unk_C0 < m_unk_C4 ? m_unk_C0 : m_unk_C4;
				int realmend = m_unk_C0 < m_unk_C4 ? m_unk_C4 : m_unk_C0;

				// add new character
				const char* p = m_iosOperator->getTextFromClipboard();
				if (p)
				{
					core::stringw s = m_text.substr(0, m_unk_DC);
					if (m_unk_C0 == m_unk_C4)
					{
						// insert text
						s.append(core::stringc2stringw(p));
						s.append( m_text.substr(m_unk_DC, m_text.size()-m_unk_DC) );

						if (!m_max || s.size()<=m_max) // thx to Fish FH for fix
						{
							m_text = s;
							s = core::stringc2stringw(p);
							m_unk_DC += s.size();
						}
					}
					else
					{
						// replace text

						core::stringw s = m_text.substr(0, realmbgn);
						s.append(core::stringc2stringw(p));
						s.append( m_text.substr(realmend, m_text.size()-realmend) );

						if (!m_max || s.size()<=m_max)  // thx to Fish FH for fix
						{
							m_text = s;
							s = core::stringc2stringw(p);
							m_unk_DC = realmbgn + s.size();
						}
					}
				}

				m_unk_C0 = 0;
				m_unk_C4 = 0;
				textChanged = true;
			}
			break;
		case KEY_HOME:
			// move/highlight to start of text
			if (event.m_isShift)
			{
				m_unk_C4 = m_unk_DC;
				m_unk_C0 = 0;
				m_unk_DC = 0;
			}
			else
			{
				m_unk_DC = 0;
				m_unk_C0 = 0;
				m_unk_C4 = 0;
			}
			break;
		case KEY_END:
			// move/highlight to end of text
			if (event.m_isShift)
			{
				m_unk_C0 = m_unk_DC;
				m_unk_C4 = m_text.size();
				m_unk_DC = 0;
			}
			else
			{
				m_unk_DC = m_text.size();
				m_unk_C0 = 0;
				m_unk_C4 = 0;
			}
			break;
		default:
			return false;
		}
	}

	// default keyboard handling

	if (!event.m_isControl)
	switch(event.m_key)
	{
	case KEY_END:
		{
			int p = m_text.size();
			if (m_isWordWrapEnabled || m_multiLine)
			{
				p = getLineFromPos(m_unk_DC);
				p = m_unk_108[p] + (int)m_unk_FC[p].size();
				if (p > 0 && (m_text[p-1] == L'\r' || m_text[p-1] == L'\n' ))
					p-=1;
			}

			if (event.m_isShift)
			{
				if (m_unk_C0 == m_unk_C4)
					m_unk_C0 = m_unk_DC;

				m_unk_C4 = p;
			}
			else
			{
				m_unk_C0 = 0;
				m_unk_C4 = 0;
			}
			m_unk_DC = p;
			m_unk_D8 = os::Timer::getTime();
		}
		break;
	case KEY_HOME:
		{

			int p = 0;
			if (m_isWordWrapEnabled || m_multiLine)
			{
				p = getLineFromPos(m_unk_DC);
				p = m_unk_108[p];
			}

			if (event.m_isShift)
			{
				if (m_unk_C0 == m_unk_C4)
					m_unk_C0 = m_unk_DC;
				m_unk_C4 = p;
			}
			else
			{
				m_unk_C0 = 0;
				m_unk_C4 = 0;
			}
			m_unk_DC = p;
			m_unk_D8 = os::Timer::getTime();
		}
		break;
	case KEY_RETURN:
		if (m_multiLine)
		{
			inputChar(L'\n');
		}
		else
		{
			SEvent e;
			e.m_unk_0 = EET_GUI_EVENT;
			e.m_iguiElement = this;
			e.m_cguiModalScreen = 0;
			e.m_unk_10 = EGET_EDITBOX_ENTER;
			m_iguiElement->onEvent(e);
		}
		break;
	case KEY_LEFT:

		if (event.m_isShift)
		{
			if (m_unk_DC > 0)
			{
				if (m_unk_C0 == m_unk_C4)
					m_unk_C0 = m_unk_DC;

				m_unk_C4 = m_unk_DC-1;
			}
		}
		else
		{
			m_unk_C0 = 0;
			m_unk_C4 = 0;
		}

		if (m_unk_DC > 0) m_unk_DC--;
		m_unk_D8 = os::Timer::getTime();
		break;

	case KEY_RIGHT:
		if (event.m_isShift)
		{
			if (m_text.size() > (unsigned int)m_unk_DC)
			{
				if (m_unk_C0 == m_unk_C4)
					m_unk_C0 = m_unk_DC;

				m_unk_C4 = m_unk_DC+1;
			}
		}
		else
		{
			m_unk_C0 = 0;
			m_unk_C4 = 0;
		}

		if (m_text.size() > (unsigned int)m_unk_DC) m_unk_DC++;
		m_unk_D8 = os::Timer::getTime();
		break;
	case KEY_UP:
		if (m_multiLine || (m_isWordWrapEnabled && m_unk_FC.size() > 1) )
		{
			int lineNo = getLineFromPos(m_unk_DC);
			int mb = (m_unk_C0 == m_unk_C4) ? m_unk_DC : (m_unk_C0 > m_unk_C4 ? m_unk_C0 : m_unk_C4);
			if (lineNo > 0)
			{
				int cp = m_unk_DC - m_unk_108[lineNo];
				if ((int)m_unk_FC[lineNo-1].size() < cp)
					m_unk_DC = m_unk_108[lineNo-1] + (int)m_unk_FC[lineNo-1].size()-1;
				else
					m_unk_DC = m_unk_108[lineNo-1] + cp;
			}

			if (event.m_isShift)
			{
				m_unk_C0 = mb;
				m_unk_C4 = m_unk_DC;
			}
			else
			{
				m_unk_C0 = 0;
				m_unk_C4 = 0;
			}

		}
		else
		{
			return false;
		}
		break;
	case KEY_DOWN:
		if (m_multiLine || (m_isWordWrapEnabled && m_unk_FC.size() > 1) )
		{
			int lineNo = getLineFromPos(m_unk_DC);
			int mb = (m_unk_C0 == m_unk_C4) ? m_unk_DC : (m_unk_C0 < m_unk_C4 ? m_unk_C0 : m_unk_C4);
			if (lineNo < (int)m_unk_FC.size()-1)
			{
				int cp = m_unk_DC - m_unk_108[lineNo];
				if ((int)m_unk_FC[lineNo+1].size() < cp)
					m_unk_DC = m_unk_108[lineNo+1] + m_unk_FC[lineNo+1].size()-1;
				else
					m_unk_DC = m_unk_108[lineNo+1] + cp;
			}

			if (event.m_isShift)
			{
				m_unk_C0 = mb;
				m_unk_C4 = m_unk_DC;
			}
			else
			{
				m_unk_C0 = 0;
				m_unk_C4 = 0;
			}

		}
		else
		{
			return false;
		}
		break;

	case KEY_BACK:
		if ( !this->m_enabled )
			break;

		if (m_text.size())
		{
			core::stringw s;

			if (m_unk_C0 != m_unk_C4)
			{
				// delete marked text
				int realmbgn = m_unk_C0 < m_unk_C4 ? m_unk_C0 : m_unk_C4;
				int realmend = m_unk_C0 < m_unk_C4 ? m_unk_C4 : m_unk_C0;

				s = m_text.substr(0, realmbgn);
				s.append( m_text.substr(realmend, m_text.size()-realmend) );
				m_text = s;

				m_unk_DC = realmbgn;
			}
			else
			{
				// delete text behind cursor
				if (m_unk_DC>0)
					s = m_text.substr(0, m_unk_DC-1);
				else
					s = L"";
				s.append( m_text.substr(m_unk_DC, m_text.size()-m_unk_DC) );
				m_text = s;
				--m_unk_DC;
			}

			if (m_unk_DC < 0)
				m_unk_DC = 0;
			m_unk_D8 = os::Timer::getTime();
			m_unk_C0 = 0;
			m_unk_C4 = 0;
			textChanged = true;
		}
		break;
	case KEY_DELETE:
		if ( !this->m_enabled )
			break;

		if (m_text.size() != 0)
		{
			core::stringw s;

			if (m_unk_C0 != m_unk_C4)
			{
				// delete marked text
				int realmbgn = m_unk_C0 < m_unk_C4 ? m_unk_C0 : m_unk_C4;
				int realmend = m_unk_C0 < m_unk_C4 ? m_unk_C4 : m_unk_C0;

				s = m_text.substr(0, realmbgn);
				s.append( m_text.substr(realmend, m_text.size()-realmend) );
				m_text = s;

				m_unk_DC = realmbgn;
			}
			else
			{
				// delete text before cursor
				s = m_text.substr(0, m_unk_DC);
				s.append( m_text.substr(m_unk_DC+1, m_text.size()-m_unk_DC-1) );
				m_text = s;
			}

			if (m_unk_DC > (int)m_text.size())
				m_unk_DC = (int)m_text.size();

			m_unk_D8 = os::Timer::getTime();
			m_unk_C0 = 0;
			m_unk_C4 = 0;
			textChanged = true;
		}
		break;

	case KEY_ESCAPE:
	case KEY_TAB:
	case KEY_SHIFT:
	case KEY_F1:
	case KEY_F2:
	case KEY_F3:
	case KEY_F4:
	case KEY_F5:
	case KEY_F6:
	case KEY_F7:
	case KEY_F8:
	case KEY_F9:
	case KEY_F10:
	case KEY_F11:
	case KEY_F12:
	case KEY_F13:
	case KEY_F14:
	case KEY_F15:
	case KEY_F16:
	case KEY_F17:
	case KEY_F18:
	case KEY_F19:
	case KEY_F20:
	case KEY_F21:
	case KEY_F22:
	case KEY_F23:
	case KEY_F24:
		// ignore these keys
		return false;

	default:
		inputChar(event.m_keyChar);
		break;
	}

	// break the text if it has changed
	if (textChanged)
		breakText();

	calculateScrollPos();

	return true;
}

}}
