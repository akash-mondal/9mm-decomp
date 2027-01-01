// Copyright (C) 2002-2008 Nikolaus Gebhardt
// This file is part of the "Irrlicht Engine", version 1.5. It is altered: changed as in the engine of the game.
// For conditions of distribution and use, see copyright notice in irrlicht.h

#include "glitch/gui/CGUIListBox.h"
#include "glitch/gui/CGUIScrollBar.h"
#include "glitch/io/IAttributes.h"
#include "glitch/gui/IGUIElement.h"
#include "glitch/gui/IGUIEnvironment.h"
#include "glitch/gui/IGUIElement_bodies.h"
#include "glitch/gui/IGUIListBox.h"
#include "glitch/gui/IGUISkin.h"
#include "glitch/gui/IGUISpriteBank.h"
#include "glitch/io/SAttributeReadWriteOptions.h"
#include "glitch/video/SColor.h"
#include "glitch/SEvent.h"
#include "glitch/os/Timer.h"
#include "glitch/irrEnums.h"
#include "glitch/irrNames.h"
#include "glitch/irrString.h"
#include "glitch/gui/IGUIFont.h"
#include "glitch/gui/SGUISprite.h"

namespace glitch { namespace core {

// counts the characters that differ; upper case letters only match those before them in the table
HEADER_INLINE int wcsicmp(const wchar_t *a, const wchar_t *b)
{
	int length = wcslen(a);
	int difference = length - wcslen(b);
	if (difference == 0)
	{
		for (int i = 0; i != length; ++i)
			if (a[i] != b[i] && b[i] != a[i] - 'A' && a[i] != b[i] - 'A')
				++difference;
	}
	return difference;
}

} }

namespace glitch { namespace gui {

// inline in the headers of the original
HEADER_INLINE IGUIListBox::IGUIListBox(IGUIEnvironment *environment, IGUIElement *parent, int id, core::recti rectangle)
	: IGUIElement(EGUIET_LIST_BOX, environment, parent, id, rectangle)
{
}

HEADER_INLINE IGUIListBox::~IGUIListBox()
{
}

CGUIListBox::~CGUIListBox()
{
	if (m_cguiScrollBar)
		m_cguiScrollBar->drop();

	if (m_referenceCounted)
		m_referenceCounted->drop();

	if (m_iguiSpriteBank)
		m_iguiSpriteBank->drop();
}

bool CGUIListBox::onEvent(const glitch::SEvent &event)
{
	if (m_enabled)
	{
		switch(event.m_unk_0)
		{
		case EET_KEY_INPUT_EVENT:
			if (event.m_isKeyPressed &&
				(event.m_key == KEY_DOWN ||
				event.m_key == KEY_UP   ||
				event.m_key == KEY_HOME ||
				event.m_key == KEY_END  ||
				event.m_key == KEY_NEXT ||
				event.m_key == KEY_PRIOR ) )
			{
				int oldSelected = m_selected;
				switch (event.m_key)
				{
					case KEY_DOWN:
						m_selected += 1;
						break;
					case KEY_UP:
						m_selected -= 1;
						break;
					case KEY_HOME:
						m_selected = 0;
						break;
					case KEY_END:
						m_selected = (int)m_unk_BC.size()-1;
						break;
					case KEY_NEXT:
						m_selected += m_unk_24.getHeight() / m_unk_CC;
						break;
					case KEY_PRIOR:
						m_selected -= m_unk_24.getHeight() / m_unk_CC;
						break;
					default:
						break;
				}
				if (m_selected >= (int)m_unk_BC.size())
					m_selected = m_unk_BC.size() - 1;
				else
				if (m_selected<0)
					m_selected = 0;

				recalculateScrollPos();

				// post the news

				if (oldSelected != m_selected && m_iguiElement && !m_unk_E4 && !m_moveOverSelect)
				{
					SEvent e;
					e.m_unk_0 = EET_GUI_EVENT;
					e.m_iguiElement = this;
					e.m_cguiModalScreen = 0;
					e.m_unk_10 = EGET_LISTBOX_CHANGED;
					m_iguiElement->onEvent(e);
				}

				return true;
			}
			else
			if (!event.m_isKeyPressed && ( event.m_key == KEY_RETURN || event.m_key == KEY_SPACE ) )
			{
				if (m_iguiElement)
				{
					SEvent e;
					e.m_unk_0 = EET_GUI_EVENT;
					e.m_iguiElement = this;
					e.m_cguiModalScreen = 0;
					e.m_unk_10 = EGET_LISTBOX_SELECTED_AGAIN;
					m_iguiElement->onEvent(e);
				}
				return true;
			}
			else if (event.m_isKeyPressed && event.m_keyChar)
			{
				// change selection based on text as it is typed.
				unsigned int now = os::Timer::getTime();

				if (now - m_unk_F4 < 500)
				{
					// add to key buffer if it isn't a key repeat
					if (!(m_unk_F0.size() == 1 && m_unk_F0[0] == event.m_keyChar))
					{
						m_unk_F0 += L" ";
						m_unk_F0[m_unk_F0.size()-1] = event.m_keyChar;
					}
				}
				else
				{
					m_unk_F0 = L" ";
					*m_unk_F0.begin() = event.m_keyChar;
				}
				m_unk_F4 = now;

				// find the selected item, starting at the current selection
				int start = m_selected;
				// dont change selection if the key buffer matches the current item
				if (m_selected > -1 && m_unk_F0.size() > 1)
				{
					if (m_unk_BC[m_selected].m_unk_0.size() >= m_unk_F0.size() &&
						core::wcsicmp(m_unk_F0.c_str(), m_unk_BC[m_selected].m_unk_0.substr(0,m_unk_F0.size()).c_str()) == 0)
						return true;
				}

				int current;
				for (current = start+1; current < (int)m_unk_BC.size(); ++current)
				{
					if (m_unk_BC[current].m_unk_0.size() >= m_unk_F0.size())
					{
						if (core::wcsicmp(m_unk_F0.c_str(), m_unk_BC[current].m_unk_0.substr(0,m_unk_F0.size()).c_str()) == 0)
						{
							if (m_iguiElement && m_selected != current && !m_unk_E4 && !m_moveOverSelect)
							{
								SEvent e;
								e.m_unk_0 = EET_GUI_EVENT;
								e.m_iguiElement = this;
								e.m_cguiModalScreen = 0;
								e.m_unk_10 = EGET_LISTBOX_CHANGED;
								m_iguiElement->onEvent(e);
							}
							setSelected(current);
							return true;
						}
					}
				}
				for (current = 0; current <= start; ++current)
				{
					if (m_unk_BC[current].m_unk_0.size() >= m_unk_F0.size())
					{
						// the original has the comparison the wrong way round here
						if (core::wcsicmp(m_unk_F0.c_str(), m_unk_BC[current].m_unk_0.substr(0,m_unk_F0.size()).c_str()) != 0)
						{
							if (m_iguiElement && m_selected != current && !m_unk_E4 && !m_moveOverSelect)
							{
								m_selected = current;
								SEvent e;
								e.m_unk_0 = EET_GUI_EVENT;
								e.m_iguiElement = this;
								e.m_cguiModalScreen = 0;
								e.m_unk_10 = EGET_LISTBOX_CHANGED;
								m_iguiElement->onEvent(e);
							}
							setSelected(current);
							return true;
						}
					}
				}

				return true;
			}
			break;

		case EET_GUI_EVENT:
			switch(event.m_unk_10)
			{
			case gui::EGET_SCROLL_BAR_CHANGED:
				if (event.m_iguiElement == m_cguiScrollBar)
					return true;
				break;
			case gui::EGET_ELEMENT_FOCUS_LOST:
				{
					if (event.m_iguiElement == this)
						m_unk_E4 = false;
				}
			default:
			break;
			}
			break;

		case EET_MOUSE_INPUT_EVENT:
			{
				core::position2d<int> p(event.m_mouseX, event.m_mouseY);

				switch((int)event.m_mouseEvent)
				{
				case EMIE_MOUSE_WHEEL:
					m_cguiScrollBar->setPos(m_cguiScrollBar->getPos() + (int)event.m_wheel*-10);
					return true;

				case EMIE_LMOUSE_PRESSED_DOWN:
				{
					m_unk_E4 = true;
					return true;
				}

				case EMIE_LMOUSE_LEFT_UP:
				{
					m_unk_E4 = false;

					if (isPointInside(p))
						selectNew(event.m_mouseY);

					return true;
				}

				case EMIE_MOUSE_MOVED:
					if (m_unk_E4 || m_moveOverSelect)
					{
						if (isPointInside(p))
						{
							selectNew(event.m_mouseY, true);
							return true;
						}
					}
				default:
				break;
				}
			}
			break;
		case EET_LOG_TEXT_EVENT:
		case EET_USER_EVENT:
		case EET_JOYSTICK_INPUT_EVENT:
			break;
		}
	}

	return IGUIElement::onEvent(event);
}

void CGUIListBox::deserializeAttributes(glitch::io::IAttributes *in, glitch::io::SAttributeReadWriteOptions *options)
{
	clear();

	m_drawBack        = in->getBool("DrawBack");
	m_moveOverSelect  = in->getBool("MoveOverSelect");
	m_isAutoScrollEnabled      = in->getBool("AutoScroll");

	IGUIListBox::deserializeAttributes(in,options);

	const int count = in->getInt("ItemCount");
	for (int i=0; i<count; ++i)
	{
		core::stringc label("text");
		ListItem item;

		label += i;
		item.m_unk_0 = in->getStringW(label.c_str());

		addItem(item.m_unk_0.c_str(), item.m_unk_4);

		for ( unsigned int c=0; c < EGUI_LBC_COUNT; ++c )
		{
			core::stringc useColorLabel, colorLabel;
			if ( !getSerializationLabels((EGUI_LISTBOX_COLOR)c, useColorLabel, colorLabel) )
				return;
			label = useColorLabel; label += i;
			m_unk_BC[i].m_unk_8[c].Use = in->getBool(label.c_str());
			if ( m_unk_BC[i].m_unk_8[c].Use )
			{
				label = colorLabel; label += i;
				m_unk_BC[i].m_unk_8[c].Color = in->getColor(label.c_str());
			}
		}
	}
}

void CGUIListBox::serializeAttributes(glitch::io::IAttributes *out, glitch::io::SAttributeReadWriteOptions *options) const
{
	IGUIListBox::serializeAttributes(out,options);

	// todo: out->addString	("IconBank",		IconBank->getName?);
	out->addBool    ("DrawBack",        m_drawBack);
	out->addBool    ("MoveOverSelect",  m_moveOverSelect);
	out->addBool    ("AutoScroll",      m_isAutoScrollEnabled);

	out->addInt("ItemCount", m_unk_BC.size());
	for (unsigned int i=0;i<m_unk_BC.size(); ++i)
	{
		core::stringc label("text");
		label += i;
		out->addString(label.c_str(), m_unk_BC[i].m_unk_0.c_str() );

		for ( int c=0; c < (int)EGUI_LBC_COUNT; ++c )
		{
			core::stringc useColorLabel, colorLabel;
			if ( !getSerializationLabels((EGUI_LISTBOX_COLOR)c, useColorLabel, colorLabel) )
				return;
			label = useColorLabel; label += i;
			if ( m_unk_BC[i].m_unk_8[c].Use )
			{
				out->addBool(label.c_str(), true );
				label = colorLabel; label += i;
				out->addColor(label.c_str(), m_unk_BC[i].m_unk_8[c].Color);
			}
			else
			{
				out->addBool(label.c_str(), false );
			}
		}
	}
}

int CGUIListBox::insertItem(unsigned int index, const wchar_t *text, int icon)
{
	ListItem i;
	i.m_unk_0 = text;
	i.m_unk_4 = icon;

	m_unk_BC.insert(m_unk_BC.begin() + index, i);
	recalculateItemHeight();
	recalculateItemWidth(icon);

	return index;
}

void CGUIListBox::swapItems(unsigned int index1, unsigned int index2)
{
	if ( index1 >= m_unk_BC.size() || index2 >= m_unk_BC.size() )
		return;

	ListItem dummmy = m_unk_BC[index1];
	m_unk_BC[index1] = m_unk_BC[index2];
	m_unk_BC[index2] = dummmy;
}

void CGUIListBox::clear()
{
	m_unk_BC.clear();
	m_unk_D4 = 0;
	m_selected = -1;

	if (m_cguiScrollBar)
		m_cguiScrollBar->setPos(0);

	recalculateItemHeight();
}

unsigned int CGUIListBox::addItem(const wchar_t *text, int icon)
{
	ListItem i;
	i.m_unk_0 = text;
	i.m_unk_4 = icon;

	m_unk_BC.push_back(i);
	recalculateItemHeight();
	recalculateItemWidth(icon);

	return m_unk_BC.size() - 1;
}

void CGUIListBox::removeItem(unsigned int id)
{
	if (id >= m_unk_BC.size())
		return;

	if ((unsigned int)m_selected==id)
	{
		m_selected = -1;
	}
	else if ((unsigned int)m_selected > id)
	{
		m_selected -= 1;
		m_unk_E8 = os::Timer::getTime();
	}

	m_unk_BC.erase(m_unk_BC.begin() + id);

	recalculateItemHeight();
}

void CGUIListBox::setItem(unsigned int index, const wchar_t *text, int icon)
{
	if ( index >= m_unk_BC.size() )
		return;

	m_unk_BC[index].m_unk_0 = text;
	m_unk_BC[index].m_unk_4 = icon;

	recalculateItemHeight();
	recalculateItemWidth(icon);
}

bool CGUIListBox::getSerializationLabels(glitch::gui::EGUI_LISTBOX_COLOR colorType, glitch::core::stringc &useColorLabel, glitch::core::stringc &colorLabel) const
{
	switch ( colorType )
	{
	case EGUI_LBC_TEXT:
		useColorLabel = "UseColText";
		colorLabel = "ColText";
		break;
	case EGUI_LBC_TEXT_HIGHLIGHT:
		useColorLabel = "UseColTextHl";
		colorLabel = "ColTextHl";
		break;
	case EGUI_LBC_ICON:
		useColorLabel = "UseColIcon";
		colorLabel = "ColIcon";
		break;
	case EGUI_LBC_ICON_HIGHLIGHT:
		useColorLabel = "UseColIconHl";
		colorLabel = "ColIconHl";
		break;
	default:
		return false;
	}
	return true;
}

void CGUIListBox::draw()
{
	if (!m_visible)
		return;

	recalculateItemHeight(); // if the font changed

	IGUISkin* skin = m_cguiEnvironment->getSkin();

	core::recti* clipRect = 0;

	// draw background
	core::recti frameRect(m_unk_24);

	// draw items

	core::recti clientClip(m_unk_24);
	clientClip.UpperLeftCorner.Y += 1;
	clientClip.UpperLeftCorner.X += 1;
	if (m_cguiScrollBar->isVisible())
		clientClip.LowerRightCorner.X = m_unk_24.LowerRightCorner.X - skin->getSize(EGUIDS_SCROLL_BAR_SIZE);
	clientClip.LowerRightCorner.Y -= 1;
	clientClip.clipAgainst(m_unk_34);

	skin->draw3DSunkenPane(this, skin->getColor(EGUIDC_3_DHIGHLIGHT), true,
		m_drawBack, frameRect, &clientClip);

	if (clipRect)
		clientClip.clipAgainst(*clipRect);

	frameRect = m_unk_24;
	frameRect.UpperLeftCorner.X += 1;
	if (m_cguiScrollBar->isVisible())
		frameRect.LowerRightCorner.X = m_unk_24.LowerRightCorner.X - skin->getSize(EGUIDS_SCROLL_BAR_SIZE);

	frameRect.LowerRightCorner.Y = m_unk_24.UpperLeftCorner.Y + m_unk_CC;

	frameRect.UpperLeftCorner.Y -= m_cguiScrollBar->getPos();
	frameRect.LowerRightCorner.Y -= m_cguiScrollBar->getPos();

	bool hl = (m_unk_F8 || m_cguiEnvironment->hasFocus(this) || m_cguiEnvironment->hasFocus(m_cguiScrollBar));

	for (int i=0; i<(int)m_unk_BC.size(); ++i)
	{
		if (frameRect.LowerRightCorner.Y >= m_unk_24.UpperLeftCorner.Y &&
			frameRect.UpperLeftCorner.Y <= m_unk_24.LowerRightCorner.Y)
		{
			if (i == m_selected && hl)
				skin->draw2DRectangle(this, skin->getColor(EGUIDC_HIGHLIGHT), frameRect, &clientClip);

			core::recti textRect = frameRect;
			textRect.UpperLeftCorner.X += 3;

			if (m_referenceCounted)
			{
				if (m_iguiSpriteBank && (m_unk_BC[i].m_unk_4 > -1))
				{
					core::position2d<int> iconPos = core::position2d<int>(textRect.UpperLeftCorner.X, textRect.UpperLeftCorner.Y);
					iconPos.Y += textRect.getHeight() / 2;
					iconPos.X += m_unk_D4/2;

					if ( i==m_selected && hl )
					{
						m_iguiSpriteBank->draw2DSprite( (unsigned int)m_unk_BC[i].m_unk_4, iconPos, &clientClip,
							hasItemOverrideColor(i, EGUI_LBC_ICON_HIGHLIGHT) ?
							getItemOverrideColor(i, EGUI_LBC_ICON_HIGHLIGHT) : getItemDefaultColor(EGUI_LBC_ICON_HIGHLIGHT),
							m_unk_E8, os::Timer::getTime(), false, true);
					}
					else
					{
						m_iguiSpriteBank->draw2DSprite( (unsigned int)m_unk_BC[i].m_unk_4, iconPos, &clientClip,
							hasItemOverrideColor(i, EGUI_LBC_ICON) ? getItemOverrideColor(i, EGUI_LBC_ICON) : getItemDefaultColor(EGUI_LBC_ICON),
							0 , (i==m_selected) ? os::Timer::getTime() : 0, false, true);
					}
				}

				textRect.UpperLeftCorner.X += m_unk_D4+3;

				if ( i==m_selected && hl )
				{
					m_referenceCounted->draw(m_unk_BC[i].m_unk_0.c_str(), textRect,
						hasItemOverrideColor(i, EGUI_LBC_TEXT_HIGHLIGHT) ?
						getItemOverrideColor(i, EGUI_LBC_TEXT_HIGHLIGHT) : getItemDefaultColor(EGUI_LBC_TEXT_HIGHLIGHT),
						false, true, &clientClip);
				}
				else
				{
					m_referenceCounted->draw(m_unk_BC[i].m_unk_0.c_str(), textRect,
						hasItemOverrideColor(i, EGUI_LBC_TEXT) ? getItemOverrideColor(i, EGUI_LBC_TEXT) : getItemDefaultColor(EGUI_LBC_TEXT),
						false, true, &clientClip);
				}

				textRect.UpperLeftCorner.X -= m_unk_D4+3;
			}
		}

		frameRect.UpperLeftCorner.Y += m_unk_CC;
		frameRect.LowerRightCorner.Y += m_unk_CC;
	}

	IGUIElement::draw();
}

CGUIListBox::CGUIListBox(glitch::gui::IGUIEnvironment *environment, glitch::gui::IGUIElement *parent, int id, glitch::core::recti rectangle, bool clip, bool drawBack, bool moveOverSelect)
: IGUIListBox(environment, parent, id, rectangle), m_selected(-1), m_unk_CC(0),
	m_unk_D0(0), m_unk_D4(0), m_referenceCounted(0), m_iguiSpriteBank(0),
	m_cguiScrollBar(0), m_unk_E4(false), m_drawBack(drawBack),
	m_moveOverSelect(moveOverSelect), m_unk_E8(0), m_isAutoScrollEnabled(true),
	m_unk_F0(), m_unk_F4(0), m_unk_F8(true)
{

	IGUISkin* skin = m_cguiEnvironment->getSkin();
	const int s = skin->getSize(EGUIDS_SCROLL_BAR_SIZE);

	m_cguiScrollBar = new CGUIScrollBar(false, m_cguiEnvironment, this, 0,
		core::recti(m_unk_14.getWidth() - s, 0, m_unk_14.getWidth(), m_unk_14.getHeight()),
		!clip);
	m_cguiScrollBar->setSubElement(true);
	m_cguiScrollBar->setTabStop(false);
	m_cguiScrollBar->setAlignment(EGUIA_LOWER_RIGHT, EGUIA_LOWER_RIGHT, EGUIA_UPPER_LEFT, EGUIA_LOWER_RIGHT);
	m_cguiScrollBar->setVisible(false);
	m_cguiScrollBar->drop();

	m_cguiScrollBar->setPos(0);
	m_cguiScrollBar->grab();

	setNotClipped(!clip);

	// this element can be tabbed to
	setTabStop(true);
	setTabOrder(-1);

	updateAbsolutePosition();
}

glitch::video::SColor CGUIListBox::getItemDefaultColor(glitch::gui::EGUI_LISTBOX_COLOR colorType) const
{
	IGUISkin* skin = m_cguiEnvironment->getSkin();
	if ( !skin )
		return video::SColor();

	switch ( colorType )
	{
		case EGUI_LBC_TEXT:
			return skin->getColor(EGUIDC_BUTTON_TEXT);
		case EGUI_LBC_TEXT_HIGHLIGHT:
			return skin->getColor(EGUIDC_HIGHLIGHT_TEXT);
		case EGUI_LBC_ICON:
			return skin->getColor(EGUIDC_ICON);
		case EGUI_LBC_ICON_HIGHLIGHT:
			return skin->getColor(EGUIDC_ICON_HIGHLIGHT);
		default:
			return video::SColor();
	}
}

void CGUIListBox::setSpriteBank(glitch::gui::IGUISpriteBank *bank)
{
	if (m_iguiSpriteBank)
		m_iguiSpriteBank->drop();

	m_iguiSpriteBank = bank;
	if (m_iguiSpriteBank)
		m_iguiSpriteBank->grab();
}

void CGUIListBox::setItemOverrideColor(unsigned int index, glitch::gui::EGUI_LISTBOX_COLOR colorType, const glitch::video::SColor &color)
{
	if ( index >= m_unk_BC.size() || colorType < 0 || colorType >= EGUI_LBC_COUNT )
		return;

	m_unk_BC[index].m_unk_8[colorType].Use = true;
	m_unk_BC[index].m_unk_8[colorType].Color = color;
}

void CGUIListBox::clearItemOverrideColor(unsigned int index, glitch::gui::EGUI_LISTBOX_COLOR colorType)
{
	if ( index >= m_unk_BC.size() || colorType < 0 || colorType >= EGUI_LBC_COUNT )
		return;

	m_unk_BC[index].m_unk_8[colorType].Use = false;
}

bool CGUIListBox::hasItemOverrideColor(unsigned int index, glitch::gui::EGUI_LISTBOX_COLOR colorType) const
{
	if ( index >= m_unk_BC.size() || colorType < 0 || colorType >= EGUI_LBC_COUNT )
		return false;

	return m_unk_BC[index].m_unk_8[colorType].Use;
}

glitch::video::SColor CGUIListBox::getItemOverrideColor(unsigned int index, glitch::gui::EGUI_LISTBOX_COLOR colorType) const
{
	if ( (unsigned int)index >= m_unk_BC.size() || colorType < 0 || colorType >= EGUI_LBC_COUNT )
		return video::SColor();

	return m_unk_BC[index].m_unk_8[colorType].Color;
}

const wchar_t *CGUIListBox::getListItem(unsigned int id) const
{
	if (id>=m_unk_BC.size())
		return 0;

	return m_unk_BC[id].m_unk_0.c_str();
}

int CGUIListBox::getIcon(unsigned int id) const
{
	if (id>=m_unk_BC.size())
		return -1;

	return m_unk_BC[id].m_unk_4;
}

unsigned int CGUIListBox::getItemCount() const
{
	return m_unk_BC.size();
}

void CGUIListBox::setSelected(int id)
{
	if ((unsigned int)id>=m_unk_BC.size())
		m_selected = -1;
	else
		m_selected = id;

	m_unk_E8 = os::Timer::getTime();

	recalculateScrollPos();
}

void CGUIListBox::setItemOverrideColor(unsigned int index, const glitch::video::SColor &color)
{
	for ( unsigned int c=0; c < EGUI_LBC_COUNT; ++c )
	{
		m_unk_BC[index].m_unk_8[c].Use = true;
		m_unk_BC[index].m_unk_8[c].Color = color;
	}
}

void CGUIListBox::clearItemOverrideColor(unsigned int index)
{
	for (unsigned int c=0; c < (unsigned int)EGUI_LBC_COUNT; ++c )
	{
		m_unk_BC[index].m_unk_8[c].Use = false;
	}
}

void CGUIListBox::selectNew(int ypos, bool onlyHover)
{
	unsigned int now = os::Timer::getTime();
	int oldSelected = m_selected;

	// find new selected item.
	if (m_unk_CC!=0)
		m_selected = ((ypos - m_unk_24.UpperLeftCorner.Y - 1) + m_cguiScrollBar->getPos()) / m_unk_CC;

	if (m_selected<0)
		m_selected = 0;
	else
	if ((unsigned int)m_selected >= m_unk_BC.size())
		m_selected = m_unk_BC.size() - 1;

	recalculateScrollPos();

	// post the news
	if (m_iguiElement && !onlyHover)
	{
		SEvent event;
		event.m_unk_0 = EET_GUI_EVENT;
		event.m_iguiElement = this;
		event.m_cguiModalScreen = 0;
		event.m_unk_10 = (m_selected == oldSelected && now < m_unk_E8 + 500) ? EGET_LISTBOX_SELECTED_AGAIN : EGET_LISTBOX_CHANGED;
		m_iguiElement->onEvent(event);
	}
	m_unk_E8 = now;
}

void CGUIListBox::recalculateItemWidth(int icon)
{
	if (m_iguiSpriteBank && icon > -1 &&
		m_iguiSpriteBank->getSprites().size() > (unsigned int)icon &&
		m_iguiSpriteBank->getSprites()[(unsigned int)icon].m_unk_0.size())
	{
		unsigned int rno = m_iguiSpriteBank->getSprites()[(unsigned int)icon].m_unk_0[0].m_unk_4;
		if (m_iguiSpriteBank->getPositions().size() > rno)
		{
			const int w = m_iguiSpriteBank->getPositions()[rno].getWidth();
			if (w > m_unk_D4)
				m_unk_D4 = w;
		}
	}
}

bool CGUIListBox::isAutoScrollEnabled() const
{
		return m_isAutoScrollEnabled;
}

void CGUIListBox::setAutoScrollEnabled(bool scroll)
{
	m_isAutoScrollEnabled = scroll;
}

void CGUIListBox::recalculateScrollPos()
{
	if (!m_isAutoScrollEnabled)
		return;

	const int selPos = (m_selected == -1 ? m_unk_D0 : m_selected * m_unk_CC) - m_cguiScrollBar->getPos();

	if (selPos < 0)
	{
		m_cguiScrollBar->setPos(m_cguiScrollBar->getPos() + selPos);
	}
	else
	if (selPos > m_unk_24.getHeight() - m_unk_CC)
	{
		m_cguiScrollBar->setPos(m_cguiScrollBar->getPos() + selPos - m_unk_24.getHeight() + m_unk_CC);
	}
}

void CGUIListBox::updateAbsolutePosition()
{
	IGUIElement::updateAbsolutePosition();

	recalculateItemHeight();
}

int CGUIListBox::getSelected() const
{
	return m_selected;
}

void CGUIListBox::recalculateItemHeight()
{
	IGUISkin* skin = m_cguiEnvironment->getSkin();

	if (m_referenceCounted != skin->getFont())
	{
		if (m_referenceCounted)
			m_referenceCounted->drop();

		m_referenceCounted = skin->getFont();
		m_unk_CC = 0;

		if (m_referenceCounted)
		{
			m_unk_CC = m_referenceCounted->getDimension(L"A").Height + 4;
			m_referenceCounted->grab();
		}
	}

	m_unk_D0 = m_unk_CC * m_unk_BC.size();
	m_cguiScrollBar->setMax(m_unk_D0 - m_unk_24.getHeight());

	if ( m_unk_D0 <= m_unk_24.getHeight() )
		m_cguiScrollBar->setVisible(false);
	else
		m_cguiScrollBar->setVisible(true);
}

unsigned int CGUIListBox::addItem(const wchar_t *text)
{
	return addItem(text, -1);
}

}}
