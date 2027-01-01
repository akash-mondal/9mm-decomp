// Copyright (C) 2002-2008 Nikolaus Gebhardt
// This file is part of the "Irrlicht Engine", version 1.5. It is altered: changed as in the engine of the game.
// For conditions of distribution and use, see copyright notice in irrlicht.h

#include "glitch/gui/CGUIWindow.h"
#include "glitch/gui/IGUIButton.h"
#include "glitch/gui/IGUIElement.h"
#include "glitch/gui/IGUIEnvironment.h"
#include "glitch/gui/IGUIFont.h"
#include "glitch/gui/IGUISkin.h"
#include "glitch/gui/IGUISpriteBank.h"
#include "glitch/gui/IGUIWindow.h"
#include "glitch/video/SColor.h"
#include "glitch/SEvent.h"
#include "glitch/irrEnums.h"
#include "glitch/irrNames.h"
#include "glitch/irrString.h"

namespace glitch { namespace gui {

// inline in the headers of the original
HEADER_INLINE IGUIWindow::IGUIWindow(IGUIEnvironment *environment, IGUIElement *parent, int id, core::recti rectangle)
	: IGUIElement(EGUIET_WINDOW, environment, parent, id, rectangle)
{
}

HEADER_INLINE IGUIWindow::~IGUIWindow()
{
}

CGUIWindow::~CGUIWindow()
{
	if (m_minimizeButton)
		m_minimizeButton->drop();

	if (m_maximizeButton)
		m_maximizeButton->drop();

	if (m_closeButton)
		m_closeButton->drop();
}

bool CGUIWindow::onEvent(const glitch::SEvent &event)
{
	if (m_enabled)
	{

		switch(event.m_unk_0)
		{
		case EET_GUI_EVENT:
			if (event.m_unk_10 == EGET_ELEMENT_FOCUS_LOST)
			{
				m_unk_C4 = false;
			}
			else
			if (event.m_unk_10 == EGET_ELEMENT_FOCUSED)
			{
				if (m_iguiElement && ((event.m_iguiElement == this) || isMyChild(event.m_iguiElement)))
					m_iguiElement->bringToFront(this);
			}
			else
			if (event.m_unk_10 == EGET_BUTTON_CLICKED)
			{
				if (event.m_iguiElement == m_closeButton)
				{
					if (m_iguiElement)
					{
						// send close event to parent
						SEvent e;
						e.m_unk_0 = EET_GUI_EVENT;
						e.m_iguiElement = this;
						e.m_cguiModalScreen = 0;
						e.m_unk_10 = EGET_ELEMENT_CLOSED;

						// if the event was not absorbed
						if (!m_iguiElement->onEvent(e))
							remove();

						return true;

					}
					else
					{
						remove();
						return true;
					}
				}
			}
			break;
		case EET_MOUSE_INPUT_EVENT:
			switch(event.m_mouseEvent)
			{
			case EMIE_LMOUSE_PRESSED_DOWN:
				m_unk_BC.X = event.m_mouseX;
				m_unk_BC.Y = event.m_mouseY;
				m_unk_C4 = true;
				if (m_iguiElement)
					m_iguiElement->bringToFront(this);
				return true;
			case EMIE_LMOUSE_LEFT_UP:
				m_unk_C4 = false;
				return true;
			case EMIE_MOUSE_MOVED:
				if (m_unk_C4)
				{
					// gui window should not be dragged outside its parent
					if (m_iguiElement)
						if (event.m_mouseX < m_iguiElement->getAbsolutePosition().UpperLeftCorner.X +1 ||
							event.m_mouseY < m_iguiElement->getAbsolutePosition().UpperLeftCorner.Y +1 ||
							event.m_mouseX > m_iguiElement->getAbsolutePosition().LowerRightCorner.X -1 ||
							event.m_mouseY > m_iguiElement->getAbsolutePosition().LowerRightCorner.Y -1)

							return true;
						

					move(core::position2d<int>(event.m_mouseX - m_unk_BC.X, event.m_mouseY - m_unk_BC.Y));
					m_unk_BC.X = event.m_mouseX;
					m_unk_BC.Y = event.m_mouseY;
					return true;
				}
				break;
			default:
				break;
			}
		default:
			break;
		}
	}

	return IGUIElement::onEvent(event);
}

void CGUIWindow::draw()
{
	if (!m_visible)
		return;

	IGUISkin* skin = m_cguiEnvironment->getSkin();

	core::recti rect = m_unk_24;
	core::recti *cl = &m_unk_34;

	rect = skin->draw3DWindowBackground(this, true, skin->getColor(EGUIDC_ACTIVE_BORDER),
		m_unk_24, &m_unk_34);

	if (m_text.size())
	{
		rect.UpperLeftCorner.X += skin->getSize(EGUIDS_TEXT_DISTANCE_X);
		rect.UpperLeftCorner.Y += skin->getSize(EGUIDS_TEXT_DISTANCE_Y);
		int x2 = rect.LowerRightCorner.X + 5;
		x2 -= skin->getSize(EGUIDS_WINDOW_BUTTON_WIDTH);
		rect.LowerRightCorner.X = x2;

		IGUIFont* font = skin->getFont(EGDF_WINDOW);
		if (font)
			font->draw(m_text.c_str(), rect, skin->getColor(EGUIDC_ACTIVE_CAPTION), false, true, cl);
	}

	IGUIElement::draw();
}

CGUIWindow::CGUIWindow(glitch::gui::IGUIEnvironment *environment, glitch::gui::IGUIElement *parent, int id, glitch::core::recti rectangle)
: IGUIWindow(environment, parent, id, rectangle), m_unk_C4(false)
{

	IGUISkin* skin = 0;
	if (environment)
		skin = environment->getSkin();

	IGUISpriteBank* sprites = 0;
	video::SColor color(255,255,255,255);
	
	int buttonw = 15;
	if (skin)
	{
		buttonw = skin->getSize(EGUIDS_WINDOW_BUTTON_WIDTH);
		sprites = skin->getSpriteBank();
		color = skin->getColor(EGUIDC_WINDOW_SYMBOL);
	}
	int posx = m_unk_14.getWidth() - buttonw - 4;

	m_closeButton = m_cguiEnvironment->addButton(core::recti(posx, 3, posx + buttonw, 3 + buttonw), this, -1, 
		L"", skin ? skin->getDefaultText(EGUIDT_WINDOW_BUTTON_CLOSE) : L"Close" );
	m_closeButton->setSubElement(true);
	m_closeButton->setTabStop(false);
	m_closeButton->setAlignment(EGUIA_LOWER_RIGHT, EGUIA_LOWER_RIGHT, EGUIA_UPPER_LEFT, EGUIA_UPPER_LEFT);
	if (sprites)
	{
		m_closeButton->setSpriteBank(sprites);
		m_closeButton->setSprite(EGUIBS_0, skin->getIcon(EGUIDI_WINDOW_CLOSE), color);
		m_closeButton->setSprite(static_cast<EGUI_BUTTON_STATE>(1), skin->getIcon(EGUIDI_WINDOW_CLOSE), color);
	}
	posx -= buttonw + 2;

	m_maximizeButton = m_cguiEnvironment->addButton(core::recti(posx, 3, posx + buttonw, 3 + buttonw), this, -1, 
		L"", skin ? skin->getDefaultText(EGUIDT_WINDOW_BUTTON_RESTORE) : L"Restore" );
	m_maximizeButton->setVisible(false);
	m_maximizeButton->setSubElement(true);
	m_maximizeButton->setTabStop(false);
	m_maximizeButton->setAlignment(EGUIA_LOWER_RIGHT, EGUIA_LOWER_RIGHT, EGUIA_UPPER_LEFT, EGUIA_UPPER_LEFT);
	if (sprites)
	{
		m_maximizeButton->setSpriteBank(sprites);
		m_maximizeButton->setSprite(EGUIBS_0, skin->getIcon(EGUIDI_WINDOW_RESTORE), color);
		m_maximizeButton->setSprite(static_cast<EGUI_BUTTON_STATE>(1), skin->getIcon(EGUIDI_WINDOW_RESTORE), color);
	}
	posx -= buttonw + 2;

	m_minimizeButton = m_cguiEnvironment->addButton(core::recti(posx, 3, posx + buttonw, 3 + buttonw), this, -1, 
		L"", skin ? skin->getDefaultText(EGUIDT_WINDOW_BUTTON_MINIMIZE) : L"Minimize" );
	m_minimizeButton->setVisible(false);
	m_minimizeButton->setSubElement(true);
	m_minimizeButton->setTabStop(false);
	m_minimizeButton->setAlignment(EGUIA_LOWER_RIGHT, EGUIA_LOWER_RIGHT, EGUIA_UPPER_LEFT, EGUIA_UPPER_LEFT);
	if (sprites)
	{
		m_minimizeButton->setSpriteBank(sprites);
		m_minimizeButton->setSprite(EGUIBS_0, skin->getIcon(EGUIDI_WINDOW_MINIMIZE), color);
		m_minimizeButton->setSprite(static_cast<EGUI_BUTTON_STATE>(1), skin->getIcon(EGUIDI_WINDOW_MINIMIZE), color);
	}

	m_minimizeButton->grab();
	m_maximizeButton->grab();
	m_closeButton->grab();

	// this element is a tab group
	setTabGroup(true);
	setTabStop(true);
	setTabOrder(-1);
}

glitch::gui::IGUIButton *CGUIWindow::getMaximizeButton() const
{
	return m_maximizeButton;
}

glitch::gui::IGUIButton *CGUIWindow::getMinimizeButton() const
{
	return m_minimizeButton;
}

glitch::gui::IGUIButton *CGUIWindow::getCloseButton() const
{
	return m_closeButton;
}

void CGUIWindow::updateAbsolutePosition()
{
	IGUIElement::updateAbsolutePosition();
}

}}
