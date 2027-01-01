// Copyright (C) 2002-2008 Nikolaus Gebhardt
// This file is part of the "Irrlicht Engine", version 1.5. It is altered: changed as in the engine of the game.
// For conditions of distribution and use, see copyright notice in irrlicht.h

#include "glitch/gui/CGUIMenu.h"
#include "glitch/gui/CGUIContextMenu.h"
#include "glitch/gui/IGUIElement.h"
#include "glitch/gui/IGUIEnvironment.h"
#include "glitch/gui/IGUIFont.h"
#include "glitch/gui/IGUISkin.h"
#include "glitch/SEvent.h"
#include "glitch/irrEnums.h"
#include "glitch/irrNames.h"
#include "glitch/irrString.h"

namespace glitch { namespace gui {

bool CGUIMenu::onEvent(const glitch::SEvent &event)
{
	if (m_enabled)
	{

		switch(event.m_unk_0)
		{
		case EET_GUI_EVENT:
			switch(event.m_unk_10)
			{
			case gui::EGET_ELEMENT_FOCUS_LOST:
				if (event.m_iguiElement == this && !isMyChild(event.m_cguiModalScreen))
				{
					closeAllSubMenus();
					m_unk_BC = -1;
				}
				break;
			case gui::EGET_ELEMENT_FOCUSED:
				if (event.m_iguiElement == this && IGUIElement::m_iguiElement)
				{
					IGUIElement::m_iguiElement->bringToFront(this);
				}
				break;
			default:
				break;
			}
			break;
		case EET_MOUSE_INPUT_EVENT:
			switch(event.m_mouseEvent)
			{
			case EMIE_LMOUSE_LEFT_UP:
			{
				if (!m_cguiEnvironment->hasFocus(this))
				{
					m_cguiEnvironment->setFocus(this);
				}

				if (IGUIElement::m_iguiElement)
					IGUIElement::m_iguiElement->bringToFront(this); 

				core::position2d<int> p(event.m_mouseX, event.m_mouseY);
				bool shouldCloseSubMenu = hasOpenSubMenu();
				if (m_unk_34.UpperLeftCorner.X > p.X || m_unk_34.UpperLeftCorner.Y > p.Y || m_unk_34.LowerRightCorner.X < p.X || m_unk_34.LowerRightCorner.Y < p.Y)
				{
					shouldCloseSubMenu = false;
					int t = sendClick(p);
					if ((t==0 || t==1) && m_cguiEnvironment->hasFocus(this))
						m_cguiEnvironment->removeFocus(this);
				}
				highlight(core::position2d<int>(event.m_mouseX,	event.m_mouseY), true);
				if ( shouldCloseSubMenu )
					closeAllSubMenus();
				
				return true;
			}
			case EMIE_MOUSE_MOVED:
				if (m_cguiEnvironment->hasFocus(this))
					highlight(core::position2d<int>(event.m_mouseX, event.m_mouseY), hasOpenSubMenu());
				return true;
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

void CGUIMenu::updateAbsolutePosition()
{
	if (IGUIElement::m_iguiElement)
		m_rect.LowerRightCorner.X = IGUIElement::m_iguiElement->getAbsolutePosition().getWidth();

	IGUIElement::updateAbsolutePosition();
}

void CGUIMenu::draw()
{
	if (!m_visible)
		return;

	IGUISkin* skin = m_cguiEnvironment->getSkin();
	IGUIFont* font = skin->getFont(EGDF_MENU);
	
	if (font != m_referenceCounted)
	{
		if (m_referenceCounted)
			m_referenceCounted->drop();
		m_referenceCounted = font;
		if (m_referenceCounted)
			m_referenceCounted->grab();

		recalculateSize();
	}

	core::recti rect = m_unk_24;

	// draw frame

	skin->draw3DToolBar(this, rect, &m_unk_34);

	// loop through all menu items

	rect = m_unk_24;

	for (int i=0; i<(int)m_unk_C0.size(); ++i)
	{
		if (!m_unk_C0[i].m_unk_4)
		{
			rect = getRect(m_unk_C0[i], m_unk_24);

			// draw highlighted
			if (i == m_unk_BC && m_unk_C0[i].m_unk_5)
			{
				skin->draw3DSunkenPane(this, skin->getColor(EGUIDC_3_DDARK_SHADOW),
					true, true, rect, &m_unk_34);
			}
			// draw text

			EGUI_DEFAULT_COLOR c = EGUIDC_BUTTON_TEXT;

			if (i == m_unk_BC)
				c = EGUIDC_HIGHLIGHT_TEXT;

			if (!m_unk_C0[i].m_unk_5)
				c = EGUIDC_GRAY_TEXT;

			if (font)
				font->draw(m_unk_C0[i].m_unk_0.c_str(), rect, 
					skin->getColor(c), true, true, &m_unk_34);
		}
	}

	IGUIElement::draw();
}

CGUIMenu::CGUIMenu(glitch::gui::IGUIEnvironment *environment, glitch::gui::IGUIElement *parent, int id, glitch::core::recti rectangle)
: CGUIContextMenu(environment, parent, id, rectangle, false, true)
{

	m_unk_B8 = EGUIET_MENU;

	setNotClipped(false);

	recalculateSize();
}

glitch::core::recti CGUIMenu::getHRect(const glitch::gui::CGUIContextMenu::SItem &i, const glitch::core::recti &absolute) const
{
	core::recti r = absolute;
	r.UpperLeftCorner.X += i.m_unk_10;
	r.LowerRightCorner.X = r.UpperLeftCorner.X + i.m_unk_8.Width;
	return r;
}

glitch::core::recti CGUIMenu::getRect(const glitch::gui::CGUIContextMenu::SItem &i, const glitch::core::recti &absolute) const
{
	return getHRect(i, absolute);
}

void CGUIMenu::recalculateSize()
{
	IGUISkin* skin = m_cguiEnvironment->getSkin();
	IGUIFont* font = skin->getFont(EGDF_MENU);

	if (!font)
	{
		if (IGUIElement::m_iguiElement && skin)
			m_unk_14 = core::recti(0,0,
					IGUIElement::m_iguiElement->getAbsolutePosition().LowerRightCorner.X,
					skin->getSize(EGUIDS_MENU_HEIGHT));
		return;
	}

	core::recti rect;
	rect.UpperLeftCorner.X = 0;
	rect.UpperLeftCorner.Y = 0;
	int height = font->getDimension(L"A").Height + 5;
	//if (skin && height < skin->getSize ( EGDS_MENU_HEIGHT ))
	//	height = skin->getSize(EGDS_MENU_HEIGHT);
	int width = 0;
	int i;

	for (i=0; i<(int)m_unk_C0.size(); ++i)
	{
		if (m_unk_C0[i].m_unk_4)
		{
			m_unk_C0[i].m_unk_8.Width = 0;
			m_unk_C0[i].m_unk_8.Height = height;
		}
		else
		{
			m_unk_C0[i].m_unk_8 = font->getDimension(m_unk_C0[i].m_unk_0.c_str());
			m_unk_C0[i].m_unk_8.Width += 20;
		}

		m_unk_C0[i].m_unk_10 = width;
		width += m_unk_C0[i].m_unk_8.Width;
	}

	if (IGUIElement::m_iguiElement)
		width = IGUIElement::m_iguiElement->getAbsolutePosition().getWidth();

	rect.LowerRightCorner.X = width;
	rect.LowerRightCorner.Y = height;

	setRelativePosition(rect);

	// recalculate submenus
	for (i=0; i<(int)m_unk_C0.size(); ++i)
		if (m_unk_C0[i].m_cguiContextMenu)
		{
			// move submenu
			int w = m_unk_C0[i].m_cguiContextMenu->getAbsolutePosition().getWidth();
			int h = m_unk_C0[i].m_cguiContextMenu->getAbsolutePosition().getHeight();

			m_unk_C0[i].m_cguiContextMenu->setRelativePosition(
				core::recti(m_unk_C0[i].m_unk_10, height ,
					m_unk_C0[i].m_unk_10+w-5, height+h));
		}
}

}}
