// Copyright (C) 2002-2008 Nikolaus Gebhardt
// This file is part of the "Irrlicht Engine", version 1.5. It is altered: changed as in the engine of the game.
// For conditions of distribution and use, see copyright notice in irrlicht.h

#include "glitch/gui/CGUITabControl.h"
#include "glitch/video/C2DDriver.h"
#include "glitch/gui/CGUITab.h"
#include "glitch/io/IAttributes.h"
#include "glitch/gui/IGUIElement.h"
#include "glitch/gui/IGUIEnvironment.h"
#include "glitch/gui/IGUIFont.h"
#include "glitch/gui/IGUISkin.h"
#include "glitch/gui/IGUISpriteBank.h"
#include "glitch/gui/IGUITab.h"
#include "glitch/gui/IGUITabControl.h"
#include "glitch/video/IVideoDriver.h"
#include "glitch/io/SAttributeReadWriteOptions.h"
#include "glitch/video/SColor.h"
#include "glitch/SEvent.h"
#include "glitch/irrEnums.h"
#include "glitch/irrNames.h"
#include "glitch/irrString.h"
#include "glitch/gui/IGUIButton.h"

namespace glitch { namespace gui {

// inline in the headers of the original
HEADER_INLINE IGUITab::IGUITab(IGUIEnvironment *environment, IGUIElement *parent, int id, core::recti rectangle)
	: IGUIElement(EGUIET_TAB, environment, parent, id, rectangle)
{
}

HEADER_INLINE IGUITab::~IGUITab()
{
}

HEADER_INLINE IGUITabControl::IGUITabControl(IGUIEnvironment *environment, IGUIElement *parent, int id, core::recti rectangle)
	: IGUIElement(EGUIET_TAB_CONTROL, environment, parent, id, rectangle)
{
}

HEADER_INLINE IGUITabControl::~IGUITabControl()
{
}

FORCE_INLINE void CGUITabControl::scrollLeft()
{
	if ( m_unk_E4 > 0 )
		--m_unk_E4;
	recalculateScrollBar();
}

CGUITab::~CGUITab()
{
}

CGUITabControl::~CGUITabControl()
{
	for (unsigned int i=0; i<m_unk_BC.size(); ++i)
	{
		if (m_unk_BC[i])
			m_unk_BC[i]->drop();
	}

	if (m_unk_D8)
		m_unk_D8->drop();

	if (m_unk_DC)
		m_unk_DC->drop();
}

bool CGUITabControl::onEvent(const glitch::SEvent &event)
{
	if (m_enabled)
	{

		switch(event.m_unk_0)
		{
		case EET_GUI_EVENT:
			switch(event.m_unk_10)
			{
			case EGET_BUTTON_CLICKED:
				if (event.m_iguiElement == m_unk_D8)
				{
					scrollLeft();
					return true;
				}
				else if (event.m_iguiElement == m_unk_DC)
				{
					scrollRight();
					return true;
				}

			break;
			default:
			break;
			}
			break;
		case EET_MOUSE_INPUT_EVENT:
			switch(event.m_mouseEvent)
			{
			case EMIE_LMOUSE_PRESSED_DOWN:
				// todo: dragging tabs around
				return true;
			case EMIE_LMOUSE_LEFT_UP:
				if (selectTab(core::position2d<int>(event.m_mouseX, event.m_mouseY)))
					return true;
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

void CGUITab::deserializeAttributes(glitch::io::IAttributes *in, glitch::io::SAttributeReadWriteOptions *options)
{
	IGUITab::deserializeAttributes(in,options);

	setNumber(in->getInt("TabNumber"));
	setDrawBackground(in->getBool("DrawBackground"));
	setBackgroundColor(in->getColor("BackColor"));
	setTextColor(in->getColor("TextColor"));

	if (m_iguiElement && m_iguiElement->getType() == EGUIET_TAB_CONTROL)
	{
		((CGUITabControl*)m_iguiElement)->addTab(this);
		if (isVisible())
			((CGUITabControl*)m_iguiElement)->setActiveTab(this);
	}
}

void CGUITabControl::deserializeAttributes(glitch::io::IAttributes *in, glitch::io::SAttributeReadWriteOptions *options)
{
	m_border          = in->getBool("Border");
	m_fillBackground  = in->getBool("FillBackground");

	m_activeTab = -1;

	setTabHeight(in->getInt("TabHeight"));

	IGUITabControl::deserializeAttributes(in,options);

	setActiveTab(in->getInt("ActiveTab"));
	setTabVerticalAlignment( static_cast<EGUI_ALIGNMENT>(in->getEnum("TabVerticalAlignment" , GUIAlignmentNames)) );
}

void CGUITab::serializeAttributes(glitch::io::IAttributes *out, glitch::io::SAttributeReadWriteOptions *options) const
{
	IGUITab::serializeAttributes(out,options);

	out->addInt		("TabNumber",		m_unk_BC);
	out->addBool	("DrawBackground",	m_drawBackground);
	out->addColor	("BackColor",		m_backgroundColor);
	out->addColor	("TextColor",		m_textColor);

}

void CGUITabControl::serializeAttributes(glitch::io::IAttributes *out, glitch::io::SAttributeReadWriteOptions *options) const
{
	IGUITabControl::serializeAttributes(out,options);

	out->addInt ("ActiveTab",	m_activeTab);
	out->addBool("Border",		m_border);
	out->addBool("FillBackground",	m_fillBackground);
	out->addInt ("TabHeight",	m_tabHeight);
	out->addEnum("TabVerticalAlignment", static_cast<int>(int(m_tabVerticalAlignment)), GUIAlignmentNames);
}

glitch::gui::IGUITab *CGUITabControl::addTab(const wchar_t *caption, int id)
{
	IGUISkin* skin = m_cguiEnvironment->getSkin();
	if (!skin)
		return 0;

	core::recti r;
	if ( m_tabVerticalAlignment == EGUIA_UPPER_LEFT )
	{
		r.UpperLeftCorner.X = 1;
		r.UpperLeftCorner.Y = m_tabHeight;

		r.LowerRightCorner.X = m_unk_24.getWidth()-1;
		r.LowerRightCorner.Y = m_unk_24.getHeight()-1;
	}
	else
	{
		r.UpperLeftCorner.X = 1;
		r.UpperLeftCorner.Y = 1;

		r.LowerRightCorner.X = m_unk_24.getWidth()-1;
		r.LowerRightCorner.Y = m_unk_24.getHeight()-m_tabHeight;
	}

	CGUITab* tab = new CGUITab(m_unk_BC.size(), m_cguiEnvironment, this, r, id);

	tab->setText(caption);
	tab->setAlignment(EGUIA_UPPER_LEFT, EGUIA_LOWER_RIGHT, EGUIA_UPPER_LEFT, EGUIA_LOWER_RIGHT);
	tab->setVisible(false);
	m_unk_BC.push_back(tab);

	if (m_activeTab == -1)
	{
		m_activeTab = 0;
		tab->setVisible(true);
	}

	recalculateScrollBar();

	return tab;
}

CGUITabControl::CGUITabControl(glitch::gui::IGUIEnvironment *environment, glitch::gui::IGUIElement *parent, const glitch::core::recti &rectangle, bool fillbackground, bool border, int id)
: IGUITabControl(environment, parent, id, rectangle), m_activeTab(-1),
	m_border(border), m_fillBackground(fillbackground), m_unk_CE(false), m_tabHeight(0), m_tabVerticalAlignment(EGUIA_UPPER_LEFT),
	m_unk_D8(0), m_unk_DC(0), m_unk_E0(0), m_unk_E4(0), m_tabExtraWidth(20)
{

	video::SColor color(255,255,255,255);
	IGUISkin* skin = m_cguiEnvironment->getSkin();
	IGUISpriteBank* sprites = 0;

	m_tabHeight = 32;

	if (skin)
	{
		sprites = skin->getSpriteBank();
		color = skin->getColor(EGUIDC_WINDOW_SYMBOL);
		m_tabHeight = skin->getSize(gui::EGUIDS_BUTTON_HEIGHT) + 2;
	}

	m_unk_D8 = m_cguiEnvironment->addButton(core::recti(0,0,10,10), this);

	if (m_unk_D8)
	{
		m_unk_D8->setSpriteBank(sprites);
		m_unk_D8->setSprite(EGUIBS_0, skin->getIcon(EGUIDI_CURSOR_LEFT), color);
		m_unk_D8->setSprite(static_cast<EGUI_BUTTON_STATE>(1), skin->getIcon(EGUIDI_CURSOR_LEFT), color);
		m_unk_D8->setVisible(false);
		m_unk_D8->setSubElement(true);
		m_unk_D8->setAlignment(EGUIA_LOWER_RIGHT, EGUIA_LOWER_RIGHT, EGUIA_UPPER_LEFT, EGUIA_UPPER_LEFT);
		m_unk_D8->setOverrideFont(m_cguiEnvironment->getBuiltInFont());
		m_unk_D8->grab();
	}

	m_unk_DC = m_cguiEnvironment->addButton(core::recti(0,0,10,10), this);

	if (m_unk_DC)
	{
		m_unk_DC->setSpriteBank(sprites);
		m_unk_DC->setSprite(EGUIBS_0, skin->getIcon(EGUIDI_CURSOR_RIGHT), color);
		m_unk_DC->setSprite(static_cast<EGUI_BUTTON_STATE>(1), skin->getIcon(EGUIDI_CURSOR_RIGHT), color);
		m_unk_DC->setVisible(false);
		m_unk_DC->setSubElement(true);
		m_unk_DC->setAlignment(EGUIA_LOWER_RIGHT, EGUIA_LOWER_RIGHT, EGUIA_UPPER_LEFT, EGUIA_UPPER_LEFT);
		m_unk_DC->setOverrideFont(m_cguiEnvironment->getBuiltInFont());		
		m_unk_DC->grab();
	}

	setTabVerticalAlignment(EGUIA_UPPER_LEFT);
}

void CGUITabControl::draw()
{
	if (!m_visible)
		return;

	IGUISkin* skin = m_cguiEnvironment->getSkin();
	if (!skin)
		return;

	IGUIFont* font = skin->getFont();
	video::IVideoDriver* driver = m_cguiEnvironment->getVideoDriver();

	core::recti frameRect(m_unk_24);

	if (m_unk_BC.empty())
		video::C2DDriver::draw2DRectangle(driver, skin->getColor(EGUIDC_3_DHIGHLIGHT), frameRect, &m_unk_34);

	if (!font)
		return;
	
	if ( m_tabVerticalAlignment == EGUIA_UPPER_LEFT )
	{
		frameRect.UpperLeftCorner.Y += 2;
		frameRect.LowerRightCorner.Y = frameRect.UpperLeftCorner.Y + m_tabHeight;
	}
	else
	{
		frameRect.UpperLeftCorner.Y = frameRect.LowerRightCorner.Y - m_tabHeight - 1;
		frameRect.LowerRightCorner.Y -= 2;
	}

	core::recti tr;
	int pos = frameRect.UpperLeftCorner.X + 2;

	// left and right pos of the active tab
	int left = 0;
	int right = 0;

	CGUITab *activeTab = 0;

	for (unsigned int i=m_unk_E4; i<m_unk_BC.size(); ++i)
	{
		// get Text
		const wchar_t* text = 0;
		if (m_unk_BC[i])
			text = m_unk_BC[i]->getText();

		// get text length
		int len = font->getDimension(text).Width + m_tabExtraWidth;

		frameRect.LowerRightCorner.X += len;

		frameRect.UpperLeftCorner.X = pos;
		frameRect.LowerRightCorner.X = frameRect.UpperLeftCorner.X + len;

		if ( m_unk_CE && pos > frameRect.LowerRightCorner.X )
			break;

		pos += len;

		if ((int)i == m_activeTab)
		{
			left = frameRect.UpperLeftCorner.X;
			right = frameRect.LowerRightCorner.X;
			activeTab = m_unk_BC[i];
		}
		else
		{
			skin->draw3DTabButton(this, false, frameRect, &m_unk_34, m_tabVerticalAlignment);

			// draw text
			font->draw(text, frameRect, m_unk_BC[i]->getTextColor(),
				true, true, &m_unk_34);
		}
	}

	// draw active tab
	if (left != 0 && right != 0 && activeTab != 0)
	{		
		// draw upper highlight frame
		if ( m_tabVerticalAlignment == EGUIA_UPPER_LEFT )
		{
			frameRect.UpperLeftCorner.X = left-2;
			frameRect.LowerRightCorner.X = right+2;
			frameRect.UpperLeftCorner.Y -= 2;

			skin->draw3DTabButton(this, true, frameRect, &m_unk_34, m_tabVerticalAlignment);
			
			// draw text
			font->draw(activeTab->getText(), frameRect, activeTab->getTextColor(),
				true, true, &m_unk_34);

			tr.UpperLeftCorner.X = m_unk_24.UpperLeftCorner.X;
			tr.LowerRightCorner.X = left - 1;
			tr.UpperLeftCorner.Y = frameRect.LowerRightCorner.Y - 1;
			tr.LowerRightCorner.Y = frameRect.LowerRightCorner.Y;
			video::C2DDriver::draw2DRectangle(driver, skin->getColor(EGUIDC_3_DHIGHLIGHT), tr, &m_unk_34);

			tr.UpperLeftCorner.X = right;
			tr.LowerRightCorner.X = m_unk_24.LowerRightCorner.X;
			video::C2DDriver::draw2DRectangle(driver, skin->getColor(EGUIDC_3_DHIGHLIGHT), tr, &m_unk_34);
		}
		else
		{

			frameRect.UpperLeftCorner.X = left-2;
			frameRect.LowerRightCorner.X = right+2;
			frameRect.LowerRightCorner.Y += 2;

			skin->draw3DTabButton(this, true, frameRect, &m_unk_34, m_tabVerticalAlignment);
			
			// draw text
			font->draw(activeTab->getText(), frameRect, activeTab->getTextColor(),
				true, true, &m_unk_34);

			tr.UpperLeftCorner.X = m_unk_24.UpperLeftCorner.X;
			tr.LowerRightCorner.X = left - 1;
			tr.UpperLeftCorner.Y = frameRect.UpperLeftCorner.Y - 1;
			tr.LowerRightCorner.Y = frameRect.UpperLeftCorner.Y;
			video::C2DDriver::draw2DRectangle(driver, skin->getColor(EGUIDC_3_DDARK_SHADOW), tr, &m_unk_34);

			tr.UpperLeftCorner.X = right;
			tr.LowerRightCorner.X = m_unk_24.LowerRightCorner.X;
			video::C2DDriver::draw2DRectangle(driver, skin->getColor(EGUIDC_3_DDARK_SHADOW), tr, &m_unk_34);
		}
	}
	else
	{
		if ( m_tabVerticalAlignment == EGUIA_UPPER_LEFT )
		{
			tr.UpperLeftCorner.X = m_unk_24.UpperLeftCorner.X;
			tr.LowerRightCorner.X = m_unk_24.LowerRightCorner.X;
			tr.UpperLeftCorner.Y = frameRect.LowerRightCorner.Y - 1;
			tr.LowerRightCorner.Y = frameRect.LowerRightCorner.Y;
			video::C2DDriver::draw2DRectangle(driver, skin->getColor(EGUIDC_3_DHIGHLIGHT), tr, &m_unk_34);
		}
		else
		{
			tr.UpperLeftCorner.X = m_unk_24.UpperLeftCorner.X;
			tr.LowerRightCorner.X = 1000;
			tr.UpperLeftCorner.Y = frameRect.UpperLeftCorner.Y - 1;
			tr.LowerRightCorner.Y = frameRect.UpperLeftCorner.Y;
			video::C2DDriver::draw2DRectangle(driver, skin->getColor(EGUIDC_3_DDARK_SHADOW), tr, &m_unk_34);
		}
	}

	skin->draw3DTabBody(this, m_border, m_fillBackground, m_unk_24, &m_unk_34, m_tabHeight, m_tabVerticalAlignment);

	IGUIElement::draw();
}

bool CGUITabControl::setActiveTab(int idx)
{
	if ((unsigned int)idx >= m_unk_BC.size())
		return false;

	bool changed = (m_activeTab != idx);

	m_activeTab = idx;

	for (int i=0; i<(int)m_unk_BC.size(); ++i)
		if (m_unk_BC[i])
			m_unk_BC[i]->setVisible( i == m_activeTab );

	if (changed)
	{
		SEvent event;
		event.m_unk_0 = EET_GUI_EVENT;
		event.m_iguiElement = this;
		event.m_cguiModalScreen = 0;
		event.m_unk_10 = EGET_TAB_CHANGED;
		m_iguiElement->onEvent(event);		
	}

	return true;
}

bool CGUITabControl::setActiveTab(glitch::gui::IGUIElement *tab)
{
	for (int i=0; i<(int)m_unk_BC.size(); ++i)
		if (m_unk_BC[i] == tab)
			return setActiveTab(i);
	return false;
}

void CGUITabControl::removeChild(glitch::gui::IGUIElement *child)
{
	bool isTab = false;
	unsigned int i=0;

	while (i<m_unk_BC.size())
	{
		if (m_unk_BC[i] == child)
		{
			m_unk_BC[i]->drop();
			m_unk_BC.erase(m_unk_BC.begin() + i);
			isTab = true;
		}
		else
			++i;
	}

	if (isTab)
	{
		for (i=0; i<m_unk_BC.size(); ++i)
			if (m_unk_BC[i])
				m_unk_BC[i]->setNumber(i);
	}

	IGUIElement::removeChild(child);

	recalculateScrollBar();
}

void CGUITabControl::addTab(glitch::gui::CGUITab *tab)
{
	if (!tab)
		return;

	// check if its already added
	for (unsigned int i=0; i < m_unk_BC.size(); ++i)
	{
		if (m_unk_BC[i] == tab)
			return;
	}

	tab->grab();

	if (tab->getNumber() == -1)
		tab->setNumber((int)m_unk_BC.size());

	while (tab->getNumber() >= (int)m_unk_BC.size())
		m_unk_BC.push_back(0);

	if (m_unk_BC[tab->getNumber()])
	{
		m_unk_BC.push_back(m_unk_BC[tab->getNumber()]);
		m_unk_BC[m_unk_BC.size()-1]->setNumber(m_unk_BC.size());
	}
	m_unk_BC[tab->getNumber()] = tab;

	if (m_activeTab == -1)
		m_activeTab = tab->getNumber();


	if (tab->getNumber() == m_activeTab)
	{
		setActiveTab(m_activeTab);
	}
}

int CGUITabControl::getTabCount() const
{
	return m_unk_BC.size();
}

glitch::gui::IGUITab *CGUITabControl::getTab(int idx) const
{
	if ((unsigned int)idx >= m_unk_BC.size())
		return 0;

	return m_unk_BC[idx];
}

void CGUITabControl::updateAbsolutePosition()
{
	IGUIElement::updateAbsolutePosition();
	recalculateScrollBar();
}

int CGUITabControl::getActiveTab() const
{
	return m_activeTab;
}

glitch::gui::EGUI_ALIGNMENT CGUITabControl::getTabVerticalAlignment() const
{
	return m_tabVerticalAlignment;
}

void CGUITabControl::setTabVerticalAlignment(glitch::gui::EGUI_ALIGNMENT alignment)
{
	m_tabVerticalAlignment = alignment;

	IGUISkin* skin = m_cguiEnvironment->getSkin();
	int ButtonSize = 16;
	if (skin)
	{
		ButtonSize = skin->getSize(EGUIDS_WINDOW_BUTTON_WIDTH);
		if (ButtonSize > m_tabHeight)
			ButtonSize = m_tabHeight;
	}

	m_unk_E0 = int(float(ButtonSize) * 2.5f);
	int ButtonX = m_unk_14.getWidth() - m_unk_E0 - 1;
	int ButtonY = 0;

	if (m_tabVerticalAlignment == EGUIA_UPPER_LEFT)
	{
		ButtonY = (m_tabHeight / 2) - (ButtonSize / 2);
		m_unk_D8->setAlignment(EGUIA_LOWER_RIGHT, EGUIA_LOWER_RIGHT, EGUIA_UPPER_LEFT, EGUIA_UPPER_LEFT);
		m_unk_DC->setAlignment(EGUIA_LOWER_RIGHT, EGUIA_LOWER_RIGHT, EGUIA_UPPER_LEFT, EGUIA_UPPER_LEFT);
	}
	else
	{
		ButtonY = m_unk_14.getHeight() - (m_tabHeight / 2) - (ButtonSize / 2);
		m_unk_D8->setAlignment(EGUIA_LOWER_RIGHT, EGUIA_LOWER_RIGHT, EGUIA_LOWER_RIGHT, EGUIA_LOWER_RIGHT);
		m_unk_DC->setAlignment(EGUIA_LOWER_RIGHT, EGUIA_LOWER_RIGHT, EGUIA_LOWER_RIGHT, EGUIA_LOWER_RIGHT);
	}
	
	m_unk_D8->setRelativePosition(core::recti(ButtonX, ButtonY, ButtonX+ButtonSize, ButtonY+ButtonSize));
	ButtonX += ButtonSize + 1;
	m_unk_DC->setRelativePosition(core::recti(ButtonX, ButtonY, ButtonX+ButtonSize, ButtonY+ButtonSize));

	recalculateScrollBar();
}

void CGUITabControl::scrollRight()
{
	if ( m_unk_E4 < (int)(m_unk_BC.size()) - 1 )
	{
		if ( needScrollControl(m_unk_E4, true) )
			++m_unk_E4;
	}
	recalculateScrollBar();
}

void CGUITabControl::setTabHeight(int height)
{
	if ( height < 0 )
		height = 0;

	m_tabHeight = height;

	m_unk_E0 =  2 * m_tabHeight;

	recalculateScrollBar();
}

void CGUITabControl::setTabExtraWidth(int extraWidth)
{
	if ( extraWidth < 0 )
		extraWidth = 0;

	m_tabExtraWidth = extraWidth;

	recalculateScrollBar();
}

void CGUITabControl::recalculateScrollBar()
{
	m_unk_CE = needScrollControl() || m_unk_E4 > 0;

	if (m_unk_CE)
	{	
		m_unk_D8->setVisible( true );
		m_unk_DC->setVisible( true );
	}
	else
	{
		m_unk_D8->setVisible( false );
		m_unk_DC->setVisible( false );
	}

	this->bringToFront( m_unk_D8 );
	this->bringToFront( m_unk_DC );
}

int CGUITabControl::getTabExtraWidth() const
{
	return m_tabExtraWidth;
}

int CGUITabControl::getTabHeight() const
{
	return m_tabHeight;
}

bool CGUITabControl::selectTab(glitch::core::position2d<int> p)
{
	IGUISkin* skin = m_cguiEnvironment->getSkin();
	IGUIFont* font = skin->getFont();

	core::recti frameRect(m_unk_24);

	if ( m_tabVerticalAlignment == EGUIA_UPPER_LEFT )
	{
		frameRect.UpperLeftCorner.Y += 2;
		frameRect.LowerRightCorner.Y = frameRect.UpperLeftCorner.Y + m_tabHeight;
	}
	else
	{
		frameRect.UpperLeftCorner.Y = frameRect.LowerRightCorner.Y - m_tabHeight;
	}

	int pos = frameRect.UpperLeftCorner.X + 2;

	if (!frameRect.isPointInside(p))
		return false;

	for (int i=m_unk_E4; i<(int)m_unk_BC.size(); ++i)
	{
		// get Text
		const wchar_t* text = 0;
		if (m_unk_BC[i])
			text = m_unk_BC[i]->getText();

		// get text length
		int len = font->getDimension(text).Width;
		len += m_tabExtraWidth;
		frameRect.UpperLeftCorner.X = pos;
		frameRect.LowerRightCorner.X = frameRect.UpperLeftCorner.X + len;

		if ( m_unk_CE && pos > m_unk_24.LowerRightCorner.X)
			return false;

		pos += len;

		if (frameRect.UpperLeftCorner.X > p.X || frameRect.UpperLeftCorner.Y > p.Y || frameRect.LowerRightCorner.X < p.X || frameRect.LowerRightCorner.Y < p.Y)
			continue;
		setActiveTab(i);
		return true;
	}
	return false;
}

bool CGUITabControl::needScrollControl(int startIndex, bool withScrollControl)
{
	if ( startIndex >= (int)m_unk_BC.size() )
		startIndex -= 1;

	if ( startIndex < 0 )
		startIndex = 0;

	IGUISkin* skin = m_cguiEnvironment->getSkin();
	if (!skin)
		return false;

	IGUIFont* font = skin->getFont();

	core::recti frameRect(m_unk_24);

	if (m_unk_BC.empty())
		return false;

	if (!font)
		return false;

	int pos = frameRect.UpperLeftCorner.X + 2;

	for (int i=startIndex; i<(int)m_unk_BC.size(); ++i)
	{
		// get Text
		const wchar_t* text = 0;
		CGUITab *const tab = m_unk_BC[i];
		if (tab)
			text = tab->getText();

		// get text length
		int len = font->getDimension(text).Width + m_tabExtraWidth;

		const int right = pos + len;

		if ( withScrollControl && right > m_unk_24.LowerRightCorner.X - m_unk_E0)
			return true;

		if ( !withScrollControl && right > m_unk_24.LowerRightCorner.X )
			return true;

		pos = right;
	}

	return false;
}

glitch::video::SColor CGUITab::getBackgroundColor() const
{
	return m_backgroundColor;
}

bool CGUITab::isDrawingBackground() const
{
		return m_drawBackground;
}

glitch::video::SColor CGUITab::getTextColor() const
{
	return m_textColor;
}

void CGUITab::setTextColor(glitch::video::SColor c)
{
	m_textColor = c;
}

void CGUITab::setBackgroundColor(glitch::video::SColor c)
{
	m_backgroundColor = c;
}

void CGUITab::setDrawBackground(bool draw)
{
	m_drawBackground = draw;
}

void CGUITab::draw()
{
	if (!m_visible)
		return;

	IGUISkin *skin = m_cguiEnvironment->getSkin();

	if (skin && m_drawBackground)
		skin->draw2DRectangle(this, m_backgroundColor, m_unk_24, &m_unk_34);

	IGUIElement::draw();
}

void CGUITab::setNumber(int n)
{
	m_unk_BC = n;
}

int CGUITab::getNumber() const
{
	return m_unk_BC;
}

CGUITab::CGUITab(int number, glitch::gui::IGUIEnvironment *environment, glitch::gui::IGUIElement *parent, const glitch::core::recti &rectangle, int id)
: IGUITab(environment, parent, id, rectangle), m_unk_BC(number),
		m_drawBackground(false), m_backgroundColor(0,0,0,0)
{

	IGUISkin* skin = environment->getSkin();
	if (skin)
		m_textColor = skin->getColor(EGUIDC_BUTTON_TEXT);
	else {
		m_textColor.setAlpha(255);
		m_textColor.setRed(0);
		m_textColor.setGreen(0);
		m_textColor.setBlue(0);
	}
}

}}
