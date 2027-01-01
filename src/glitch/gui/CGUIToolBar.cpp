// Copyright (C) 2002-2008 Nikolaus Gebhardt
// This file is part of the "Irrlicht Engine", version 1.5. It is altered: changed as in the engine of the game.
// For conditions of distribution and use, see copyright notice in irrlicht.h

#include "glitch/gui/CGUIToolBar.h"
#include "glitch/gui/CGUIButton.h"
#include "glitch/gui/IGUIButton.h"
#include "glitch/gui/IGUIElement.h"
#include "glitch/gui/IGUIEnvironment.h"
#include "glitch/gui/IGUIFont.h"
#include "glitch/gui/IGUISkin.h"
#include "glitch/gui/IGUIToolBar.h"
#include "glitch/video/ITexture.h"
#include "glitch/core/SAllocator.h"
#include "glitch/SEvent.h"
#include "glitch/irrEnums.h"
#include "glitch/irrNames.h"
#include "glitch/irrString.h"

namespace glitch { namespace gui {

// inline in the headers of the original
HEADER_INLINE IGUIToolBar::IGUIToolBar(IGUIEnvironment *environment, IGUIElement *parent, int id, core::recti rectangle)
	: IGUIElement(EGUIET_TOOL_BAR, environment, parent, id, rectangle)
{
}

HEADER_INLINE IGUIToolBar::~IGUIToolBar()
{
}

CGUIToolBar::~CGUIToolBar()
{
}

bool CGUIToolBar::onEvent(const glitch::SEvent &event)
{
	if (m_enabled)
	{
		if (event.m_unk_0 == EET_MOUSE_INPUT_EVENT && 
			event.m_mouseEvent == EMIE_LMOUSE_PRESSED_DOWN)
		{
			if (m_unk_34.isPointInside(core::position2d<int>(event.m_mouseX, event.m_mouseY)))
				return true;
		}
	}

	return IGUIElement::onEvent(event);
}

CGUIToolBar::CGUIToolBar(glitch::gui::IGUIEnvironment *environment, glitch::gui::IGUIElement *parent, int id, glitch::core::recti rectangle)
:IGUIToolBar(environment, parent, id, rectangle), m_unk_BC(5)
{

	// calculate position and find other menubars
	int parentwidth = 100;
	int y = 0;

	if (parent)
	{
		parentwidth = m_iguiElement->getAbsolutePosition().getWidth();

		const std::list<IGUIElement*, glitch::core::SAllocator<IGUIElement*> >& children = parent->getChildren();
		std::list<IGUIElement*, glitch::core::SAllocator<IGUIElement*> >::const_iterator it = children.begin();
		for (; it != children.end(); ++it)
		{
			core::recti r = (*it)->getAbsolutePosition();
			if (r.UpperLeftCorner.X == 0 && r.UpperLeftCorner.Y <= y &&
				r.LowerRightCorner.X == parentwidth)
				y = r.LowerRightCorner.Y;
		}
	}

	core::recti rr;
	rr.UpperLeftCorner.X = 0;
	rr.UpperLeftCorner.Y = y;
	int height = m_cguiEnvironment->getSkin()->getSize ( EGUIDS_MENU_HEIGHT );

	/*IGUISkin* skin = Environment->getSkin();
	IGUIFont* font = skin->getFont();
	if (font)
	{
		int t = font->getDimension(L"A").Height + 5;
		if (t > height)
			height = t;
	}*/

	rr.LowerRightCorner.X = parentwidth;
	rr.LowerRightCorner.Y = rr.UpperLeftCorner.Y + height;
	setRelativePosition(rr);
}

glitch::gui::IGUIButton *CGUIToolBar::addButton(int id, const wchar_t *text, const wchar_t *tooltiptext, const boost::intrusive_ptr<glitch::video::ITexture> &img, const boost::intrusive_ptr<glitch::video::ITexture> &pressed, bool isPushButton, bool useAlphaChannel)
{
	m_unk_BC += 3;

	core::recti rectangle(m_unk_BC,2,0,0);
	if ( img )
	{
		const core::dimension2di &size = img->getSize();
		rectangle.LowerRightCorner.X = rectangle.UpperLeftCorner.X + size.Width + 8;
		rectangle.LowerRightCorner.Y = rectangle.UpperLeftCorner.Y + size.Height + 6;
	}

	m_unk_BC += rectangle.getWidth();

	IGUIButton* button = new CGUIButton(m_cguiEnvironment, this, id, rectangle);
	button->drop();

	if (text)
		button->setText(text);

	if (tooltiptext)
		button->setToolTipText(tooltiptext);

	if (img)
		button->setImage(img);

	if (pressed)
		button->setPressedImage(pressed);

	if (isPushButton)
		button->setIsPushButton(isPushButton);

	if (useAlphaChannel)
		button->setUseAlphaChannel(useAlphaChannel);
	
	return button;
}

void CGUIToolBar::updateAbsolutePosition()
{
	if (m_iguiElement)
	{
		m_rect.UpperLeftCorner.X = 0;
		m_rect.LowerRightCorner.X = m_iguiElement->getAbsolutePosition().getWidth();
	}

	IGUIElement::updateAbsolutePosition();
}

void CGUIToolBar::draw()
{
	if (!m_visible)
		return;

	IGUISkin* skin = m_cguiEnvironment->getSkin();
	if (!skin)
		return;

	core::recti rect = m_unk_24;
	core::recti* clip = &m_unk_34;

	// draw frame
	skin->draw3DToolBar(this, rect, clip);

	IGUIElement::draw();
}

}}
