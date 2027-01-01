// Copyright (C) 2002-2008 Nikolaus Gebhardt
// This file is part of the "Irrlicht Engine", version 1.5. It is altered: changed as in the engine of the game.
// For conditions of distribution and use, see copyright notice in irrlicht.h

#include "glitch/gui/CGUIScrollBar.h"
#include "glitch/gui/CGUIButton.h"
#include "glitch/io/IAttributes.h"
#include "glitch/gui/IGUIElement.h"
#include "glitch/gui/IGUIEnvironment.h"
#include "glitch/gui/IGUIScrollBar.h"
#include "glitch/gui/IGUISkin.h"
#include "glitch/gui/IGUISpriteBank.h"
#include "glitch/io/SAttributeReadWriteOptions.h"
#include "glitch/video/SColor.h"
#include "glitch/SEvent.h"
#include "glitch/os/Timer.h"
#include "glitch/irrEnums.h"
#include "glitch/irrNames.h"
#include "glitch/irrString.h"

namespace glitch { namespace gui {

// inline in the headers of the original
HEADER_INLINE IGUIScrollBar::IGUIScrollBar(IGUIEnvironment *environment, IGUIElement *parent, int id, core::recti rectangle)
	: IGUIElement(EGUIET_SCROLL_BAR, environment, parent, id, rectangle)
{
}

HEADER_INLINE IGUIScrollBar::~IGUIScrollBar()
{
}

CGUIScrollBar::~CGUIScrollBar()
{
	if (m_unk_BC)
		m_unk_BC->drop();

	if (m_cguiButton)
		m_cguiButton->drop();
}

void CGUIScrollBar::deserializeAttributes(glitch::io::IAttributes *in, glitch::io::SAttributeReadWriteOptions *options)
{
	IGUIScrollBar::deserializeAttributes(in,options);

	m_horizontal = in->getBool("Horizontal");
	setMax(in->getInt("Max"));
	setPos(in->getInt("Value"));
	setSmallStep(in->getInt("SmallStep"));
	setLargeStep(in->getInt("LargeStep"));

	refreshControls();
}

bool CGUIScrollBar::onEvent(const glitch::SEvent &event)
{
	if (m_enabled)
	{

		switch(event.m_unk_0)
		{
		case EET_KEY_INPUT_EVENT:
			if (event.m_isKeyPressed)
			{
				const int oldPos = m_pos;
				bool absorb = true;
				switch (event.m_key)
				{
				case KEY_LEFT:
				case KEY_UP:
					setPos(m_pos-m_smallStep);
					break;
				case KEY_RIGHT:
				case KEY_DOWN:
					setPos(m_pos+m_smallStep);
					break;
				case KEY_HOME:
					setPos(0);
					break;
				case KEY_PRIOR:
					setPos(m_pos-m_largeStep);
					break;
				case KEY_END:
					setPos(m_max);
					break;
				case KEY_NEXT:
					setPos(m_pos+m_largeStep);
					break;
				default:
					absorb = false;
				}

				if (m_pos != oldPos)
				{
					SEvent newEvent;
					newEvent.m_unk_0 = EET_GUI_EVENT;
					newEvent.m_iguiElement = this;
					newEvent.m_cguiModalScreen = 0;
					newEvent.m_unk_10 = EGET_SCROLL_BAR_CHANGED;
					m_iguiElement->onEvent(newEvent);
				}
				if (absorb)
					return true;
			}
			break;
		case EET_GUI_EVENT:
			if (event.m_unk_10 == EGET_BUTTON_CLICKED)
			{
				if (event.m_iguiElement == m_unk_BC)
					setPos(m_pos-m_smallStep);
				else
				if (event.m_iguiElement == m_cguiButton)
					setPos(m_pos+m_smallStep);

				SEvent newEvent;
				newEvent.m_unk_0 = EET_GUI_EVENT;
				newEvent.m_iguiElement = this;
				newEvent.m_cguiModalScreen = 0;
				newEvent.m_unk_10 = EGET_SCROLL_BAR_CHANGED;
				m_iguiElement->onEvent(newEvent);

				return true;
			}
			else
			if (event.m_unk_10 == EGET_ELEMENT_FOCUS_LOST)
			{
				if (event.m_iguiElement == this)
					m_unk_D4 = false;
			}
			break;
		case EET_MOUSE_INPUT_EVENT:
			switch(static_cast<int>(event.m_mouseEvent))
			{
			case EMIE_MOUSE_WHEEL:
				if (m_cguiEnvironment->hasFocus(this))
				{ // thanks to a bug report by REAPER
					setPos(getPos() + (int)event.m_wheel* -m_smallStep);
					SEvent newEvent;
					newEvent.m_unk_0 = EET_GUI_EVENT;
					newEvent.m_iguiElement = this;
					newEvent.m_cguiModalScreen = 0;
					newEvent.m_unk_10 = EGET_SCROLL_BAR_CHANGED;
					m_iguiElement->onEvent(newEvent);
					return true;
				}
				break;
			case EMIE_LMOUSE_PRESSED_DOWN:
			{
				if (m_unk_34.isPointInside(core::position2d<int>(event.m_mouseX, event.m_mouseY)))
				{
					m_unk_D4 = true;
					m_unk_D6 = m_unk_C4.isPointInside(core::position2d<int>(event.m_mouseX, event.m_mouseY));
					m_unk_D7 = !m_unk_D6;
					m_unk_F0 = getPosFromMousePos(event.m_mouseX, event.m_mouseY);
					return true;
				}
				break;
			}
			case EMIE_LMOUSE_LEFT_UP:
			case EMIE_MOUSE_MOVED:
				if (m_unk_D4)
				{
					if (event.m_mouseEvent == EMIE_LMOUSE_LEFT_UP)
						m_unk_D4 = false;

					const int newPos = getPosFromMousePos(event.m_mouseX, event.m_mouseY);
					const int oldPos = m_pos;

					if (!m_unk_D6)
					{
						const core::position2d<int> point(event.m_mouseX, event.m_mouseY);
						if (m_unk_34.UpperLeftCorner.X <= point.X && m_unk_34.UpperLeftCorner.Y <= point.Y && m_unk_34.LowerRightCorner.X >= point.X && m_unk_34.LowerRightCorner.Y >= point.Y)
						{
							m_unk_D6 = m_unk_C4.isPointInside(core::position2d<int>(event.m_mouseX, event.m_mouseY));
							m_unk_D7 = !m_unk_D6;
						}
						else
						{
							m_unk_D7 = false;
							if (event.m_mouseEvent == EMIE_MOUSE_MOVED)
								return true;
						}
					}
					
					if (m_unk_D6)
					{
						setPos(newPos);
					}
					else
					{
						m_unk_F0 = newPos;
					}

					if (m_pos != oldPos && m_iguiElement)
					{
						SEvent newEvent;
						newEvent.m_unk_0 = EET_GUI_EVENT;
						newEvent.m_iguiElement = this;
						newEvent.m_cguiModalScreen = 0;
						newEvent.m_unk_10 = EGET_SCROLL_BAR_CHANGED;
						m_iguiElement->onEvent(newEvent);
					}
					return true;
				}
				break;
			default:
				break;
			}
			break;
		default:
			break;
		}
	}

	return IGUIElement::onEvent(event);
}

void CGUIScrollBar::serializeAttributes(glitch::io::IAttributes *out, glitch::io::SAttributeReadWriteOptions *options) const
{
	IGUIScrollBar::serializeAttributes(out,options);

	out->addBool("Horizontal",	m_horizontal);
	out->addInt ("Value",		m_pos);
	out->addInt ("Max",		m_max);
	out->addInt ("SmallStep",	m_smallStep);
	out->addInt ("LargeStep",	m_largeStep);
}

CGUIScrollBar::CGUIScrollBar(bool horizontal, glitch::gui::IGUIEnvironment *environment, glitch::gui::IGUIElement *parent, int id, glitch::core::recti rectangle, bool noclip)
: IGUIScrollBar(environment, parent, id, rectangle), m_unk_BC(0),
	m_cguiButton(0), m_unk_D4(false), m_horizontal(horizontal),
	m_unk_D6(false), m_unk_D7(false), m_pos(0), m_unk_DC(0),
	m_unk_E0(0), m_max(100), m_smallStep(10), m_largeStep(50), m_unk_F0(0),
	m_unk_F4(0)
{

	refreshControls();

	setNotClipped(noclip);

	// this element can be tabbed to
	setTabStop(true);
	setTabOrder(-1);

	setPos(0);
}

void CGUIScrollBar::draw()
{
	if (!m_visible)
		return;

	IGUISkin* skin = m_cguiEnvironment->getSkin();
	if (!skin)
		return;

	unsigned int now = os::Timer::getRealTime();

	if (m_unk_D4 && !m_unk_D6 && m_unk_D7 && now > m_unk_F4 + 200)
	{
		m_unk_F4 = now;

		const int oldPos = m_pos;

		if (m_unk_F0 >= m_pos + m_largeStep)
			setPos(m_pos + m_largeStep);
		else 
		if (m_unk_F0 <= m_pos - m_largeStep)
			setPos(m_pos - m_largeStep);
		else 
		if (m_unk_F0 >= m_pos - m_largeStep && m_unk_F0 <= m_pos + m_largeStep)
			setPos(m_unk_F0);

		if (m_pos != oldPos && m_iguiElement)
		{
			SEvent newEvent;
			newEvent.m_unk_0 = EET_GUI_EVENT;
			newEvent.m_iguiElement = this;
			newEvent.m_cguiModalScreen = 0;
			newEvent.m_unk_10 = EGET_SCROLL_BAR_CHANGED;
			m_iguiElement->onEvent(newEvent);
		}
	}

	m_unk_C4 = m_unk_24;

	// draws the background
	skin->draw2DRectangle(this, skin->getColor(EGUIDC_SCROLL_BAR), m_unk_C4, &m_unk_34);

	if (m_max!=0)
	{
		// recalculate slider rectangle
		if (m_horizontal)
		{
			m_unk_C4.UpperLeftCorner.X = m_unk_24.UpperLeftCorner.X + m_unk_DC + m_unk_14.getHeight() - m_unk_E0/2;
			m_unk_C4.LowerRightCorner.X = m_unk_C4.UpperLeftCorner.X + m_unk_E0;
		}
		else
		{
			m_unk_C4.UpperLeftCorner.Y = m_unk_24.UpperLeftCorner.Y + m_unk_DC + m_unk_14.getWidth() - m_unk_E0/2;
			m_unk_C4.LowerRightCorner.Y = m_unk_C4.UpperLeftCorner.Y + m_unk_E0;
		}

		skin->draw3DButtonPaneStandard(this, m_unk_C4, &m_unk_34);
	}

	// draw buttons
	IGUIElement::draw();
}

void CGUIScrollBar::updateAbsolutePosition()
{
	IGUIElement::updateAbsolutePosition();
	// todo: properly resize
	refreshControls();

	if (m_horizontal)
	{
		const float f = (m_unk_14.getWidth() - ((float)m_unk_14.getHeight()*3.0f)) / (float)m_max;
		m_unk_DC = (int)((m_pos * f) + ((float)m_unk_14.getHeight() * 0.5f));
		m_unk_E0 = m_unk_14.getHeight();
	}
	else
	{
		float f = 0.0f;
		if (m_max != 0)
			f = (m_unk_14.getHeight() - ((float)m_unk_14.getWidth()*3.0f)) / (float)m_max;

		m_unk_DC = (int)((m_pos * f) + ((float)m_unk_14.getWidth() * 0.5f));
		m_unk_E0 = m_unk_14.getWidth();
	}
}

void CGUIScrollBar::refreshControls()
{
	video::SColor color(255,255,255,255);

	IGUISkin* skin = m_cguiEnvironment->getSkin();
	IGUISpriteBank* sprites = 0;

	if (skin)
	{
		sprites = skin->getSpriteBank();
		color = skin->getColor(EGUIDC_WINDOW_SYMBOL);
	}

	if (m_horizontal)
	{
		int h = m_unk_14.getHeight();
		if (!m_unk_BC)
		{
			m_unk_BC = new CGUIButton(m_cguiEnvironment, this, -1, core::recti(0,0, h, h), m_noClip);
			m_unk_BC->setSubElement(true);
			m_unk_BC->setTabStop(false);
		}
		if (sprites)
		{
			m_unk_BC->setSpriteBank(sprites);
			m_unk_BC->setSprite(EGUIBS_0, skin->getIcon(EGUIDI_CURSOR_LEFT), color);
			m_unk_BC->setSprite(static_cast<EGUI_BUTTON_STATE>(1), skin->getIcon(EGUIDI_CURSOR_LEFT), color);
		}
		m_unk_BC->setRelativePosition(core::recti(0,0, h, h));
		m_unk_BC->setAlignment(EGUIA_UPPER_LEFT, EGUIA_UPPER_LEFT, EGUIA_UPPER_LEFT, EGUIA_LOWER_RIGHT);
		if (!m_cguiButton)
		{
			m_cguiButton = new CGUIButton(m_cguiEnvironment, this, -1, core::recti(m_unk_14.getWidth()-h, 0, m_unk_14.getWidth(), h), m_noClip);
			m_cguiButton->setSubElement(true);
			m_cguiButton->setTabStop(false);
		}
		if (sprites)
		{
			m_cguiButton->setSpriteBank(sprites);
			m_cguiButton->setSprite(EGUIBS_0, skin->getIcon(EGUIDI_CURSOR_RIGHT), color);
			m_cguiButton->setSprite(static_cast<EGUI_BUTTON_STATE>(1), skin->getIcon(EGUIDI_CURSOR_RIGHT), color);
		}
		m_cguiButton->setRelativePosition(core::recti(m_unk_14.getWidth()-h, 0, m_unk_14.getWidth(), h));
		m_cguiButton->setAlignment(EGUIA_LOWER_RIGHT, EGUIA_LOWER_RIGHT, EGUIA_UPPER_LEFT, EGUIA_LOWER_RIGHT);
	}
	else
	{
		int w = m_unk_14.getWidth();
		if (!m_unk_BC)
		{
			m_unk_BC = new CGUIButton(m_cguiEnvironment, this, -1, core::recti(0,0, w, w), m_noClip);
			m_unk_BC->setSubElement(true);
			m_unk_BC->setTabStop(false);
		}
		if (sprites)
		{
			m_unk_BC->setSpriteBank(sprites);
			m_unk_BC->setSprite(EGUIBS_0, skin->getIcon(EGUIDI_CURSOR_UP), color);
			m_unk_BC->setSprite(static_cast<EGUI_BUTTON_STATE>(1), skin->getIcon(EGUIDI_CURSOR_UP), color);
		}
		m_unk_BC->setRelativePosition(core::recti(0,0, w, w));
		m_unk_BC->setAlignment(EGUIA_UPPER_LEFT, EGUIA_LOWER_RIGHT, EGUIA_UPPER_LEFT, EGUIA_UPPER_LEFT);
		if (!m_cguiButton)
		{
			m_cguiButton = new CGUIButton(m_cguiEnvironment, this, -1, core::recti(0,m_unk_14.getHeight()-w, w, m_unk_14.getHeight()), m_noClip);
			m_cguiButton->setSubElement(true);
			m_cguiButton->setTabStop(false);
		}
		if (sprites)
		{
			m_cguiButton->setSpriteBank(sprites);
			m_cguiButton->setSprite(EGUIBS_0, skin->getIcon(EGUIDI_CURSOR_DOWN), color);
			m_cguiButton->setSprite(static_cast<EGUI_BUTTON_STATE>(1), skin->getIcon(EGUIDI_CURSOR_DOWN), color);
		}
		m_cguiButton->setRelativePosition(core::recti(0,m_unk_14.getHeight()-w, w, m_unk_14.getHeight()));
		m_cguiButton->setAlignment(EGUIA_UPPER_LEFT, EGUIA_LOWER_RIGHT, EGUIA_LOWER_RIGHT, EGUIA_LOWER_RIGHT);
	}
}

int CGUIScrollBar::getPos() const
{
	return m_pos;
}

void CGUIScrollBar::setMax(int max)
{
	if (max > 0)
		m_max = max;
	else
		m_max = 0;

	bool enable = (m_max != 0);
	m_unk_BC->setEnabled(enable);
	m_cguiButton->setEnabled(enable);
	setPos(m_pos);
}

int CGUIScrollBar::getMax() const
{
	return m_max;
}

void CGUIScrollBar::setLargeStep(int step)
{
	if (step > 0)
		m_largeStep = step;
	else
		m_largeStep = 50;
}

int CGUIScrollBar::getLargeStep() const
{
	return m_largeStep;
}

void CGUIScrollBar::setSmallStep(int step)
{
	if (step > 0)
		m_smallStep = step;
	else
		m_smallStep = 10;
}

int CGUIScrollBar::getSmallStep() const
{
	return m_smallStep;
}

void CGUIScrollBar::setPos(int pos)
{
	if (pos < 0)
		m_pos = 0;
	else if (pos > m_max)
		m_pos = m_max;
	else
		m_pos = pos;

	if (m_horizontal)
	{
		const float f = (m_unk_14.getWidth() - ((float)m_unk_14.getHeight()*3.0f)) / (float)m_max;
		m_unk_DC = (int)((m_pos * f) + ((float)m_unk_14.getHeight() * 0.5f));
		m_unk_E0 = m_unk_14.getHeight();
	}
	else
	{
		float f = 0.0f;
		if (m_max != 0)
			f = (m_unk_14.getHeight() - ((float)m_unk_14.getWidth()*3.0f)) / (float)m_max;

		m_unk_DC = (int)((m_pos * f) + ((float)m_unk_14.getWidth() * 0.5f));
		m_unk_E0 = m_unk_14.getWidth();
	}
}

int CGUIScrollBar::getPosFromMousePos(int x, int y) const
{
	if (m_horizontal)
	{
		const float w = m_unk_14.getWidth() - float(m_unk_14.getHeight())*3.0f;
		const float p = x - m_unk_24.UpperLeftCorner.X - m_unk_14.getHeight()*1.5f;
		return int( p/w * float(m_max) );
	}
	else
	{
		const float h = m_unk_14.getHeight() - float(m_unk_14.getWidth())*3.0f;
		const float p = y - m_unk_24.UpperLeftCorner.Y - m_unk_14.getWidth()*1.5f;
		return int( p/h * float(m_max) );
	}
}

}}
