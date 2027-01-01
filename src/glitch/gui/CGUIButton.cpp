// Copyright (C) 2002-2008 Nikolaus Gebhardt
// This file is part of the "Irrlicht Engine", version 1.5. It is altered: changed as in the engine of the game.
// For conditions of distribution and use, see copyright notice in irrlicht.h

#include "glitch/gui/CGUIButton.h"
#include "glitch/video/C2DDriver.h"
#include "glitch/io/IAttributes.h"
#include "glitch/gui/IGUIButton.h"
#include "glitch/gui/IGUIElement.h"
#include "glitch/gui/IGUIEnvironment.h"
#include "glitch/gui/IGUIFont.h"
#include "glitch/gui/IGUISkin.h"
#include "glitch/gui/IGUISpriteBank.h"
#include "glitch/video/ITexture.h"
#include "glitch/video/IVideoDriver.h"
#include "glitch/io/SAttributeReadWriteOptions.h"
#include "glitch/video/SColor.h"
#include "glitch/SEvent.h"
#include "glitch/os/Timer.h"
#include "glitch/irrEnums.h"
#include "glitch/irrNames.h"
#include "glitch/irrString.h"

namespace glitch { namespace gui {

// inline in the headers of the original
HEADER_INLINE IGUIButton::IGUIButton(IGUIEnvironment *environment, IGUIElement *parent, int id, core::recti rectangle)
	: IGUIElement(EGUIET_BUTTON, environment, parent, id, rectangle)
{
}

HEADER_INLINE IGUIButton::~IGUIButton()
{
}

void CGUIButton::setPressedImage(const boost::intrusive_ptr<glitch::video::ITexture> &image, const glitch::core::recti &pos)
{

	m_unk_118 = image;
	m_pressedImageRect = pos;

}

void CGUIButton::setImage(const boost::intrusive_ptr<glitch::video::ITexture> &image)
{

	m_unk_114 = image;
	if (image)
		m_imageRect = core::recti(0, 0, image->getSize().Width, image->getSize().Height);


	if (!m_unk_118)
		setPressedImage(m_unk_114);
}

void CGUIButton::deserializeAttributes(glitch::io::IAttributes *in, glitch::io::SAttributeReadWriteOptions *options)
{
	IGUIButton::deserializeAttributes(in,options);

	m_unk_BD	= in->getBool("PushButton");
	m_unk_BC		= m_unk_BD ? in->getBool("Pressed") : false;

	core::recti rec = in->getRect("ImageRect");
	if (rec.isValid())
		setImage( in->getTexture("Image"), rec);
	else
		setImage( in->getTexture("Image") );

	rec = in->getRect("PressedImageRect");
	if (rec.isValid())
		setPressedImage( in->getTexture("PressedImage"), rec);
	else
		setPressedImage( in->getTexture("PressedImage") );

	setDrawBorder(in->getBool("Border"));
	m_unk_BE = in->getBool("UseAlphaChannel");

	//   setOverrideFont(in->getString("OverrideFont"));

	updateAbsolutePosition();
}

void CGUIButton::setImage(const boost::intrusive_ptr<glitch::video::ITexture> &image, const glitch::core::recti &pos)
{

	m_unk_114 = image;
	m_imageRect = pos;


	if (!m_unk_118)
		setPressedImage(m_unk_114, pos);
}

CGUIButton::~CGUIButton()
{
	if (m_iguiFont)
		m_iguiFont->drop();



	if (m_iguiSpriteBank)
		m_iguiSpriteBank->drop();
}

void CGUIButton::serializeAttributes(glitch::io::IAttributes *out, glitch::io::SAttributeReadWriteOptions *options) const
{
	IGUIButton::serializeAttributes(out,options);

	out->addBool	("PushButton",		m_unk_BD );
	if (m_unk_BD)
		out->addBool("Pressed",		m_unk_BC);

	out->addTexture ("Image",		m_unk_114);
	out->addRect	("ImageRect",		m_imageRect);
	out->addTexture	("PressedImage",	m_unk_118);
	out->addRect	("PressedImageRect",	m_pressedImageRect);

	out->addBool	("Border",		m_unk_BF);
	out->addBool	("UseAlphaChannel",	m_unk_BE);

	//   out->addString  ("OverrideFont",	OverrideFont);
}

bool CGUIButton::onEvent(const glitch::SEvent &event)
{
	if (!m_enabled)
		return IGUIElement::onEvent(event);

	switch(event.m_unk_0)
	{
	case EET_KEY_INPUT_EVENT:
		if (event.m_isKeyPressed &&
			(event.m_key == KEY_RETURN || 
			 event.m_key == KEY_SPACE))
		{
			if (!m_unk_BD)
				setPressed(true);
			else
				setPressed(!m_unk_BC);

			return true;
		}
		if (m_unk_BC && !m_unk_BD && event.m_isKeyPressed && event.m_key == KEY_ESCAPE)
		{
			setPressed(false);
			return true;
		}
		else
		if (!event.m_isKeyPressed && m_unk_BC &&
			(event.m_key == KEY_RETURN || 
			 event.m_key == KEY_SPACE))
		{
			//Environment->removeFocus(this);

			if (!m_unk_BD)
				setPressed(false);
			
			if (m_iguiElement)
			{
				SEvent newEvent;
				newEvent.m_unk_0 = EET_GUI_EVENT;
				newEvent.m_iguiElement = this;
				newEvent.m_cguiModalScreen = 0;
				newEvent.m_unk_10 = EGET_BUTTON_CLICKED;
				m_iguiElement->onEvent(newEvent);
			}
			return true;
		}
		break;
	case EET_GUI_EVENT:
		if (event.m_unk_10 == EGET_ELEMENT_FOCUS_LOST)
		{
			if (event.m_iguiElement == this && !m_unk_BD)
				setPressed(false);
		}
		break;
	case EET_MOUSE_INPUT_EVENT:
		if (event.m_mouseEvent == EMIE_LMOUSE_PRESSED_DOWN)
		{
			if (m_cguiEnvironment->hasFocus(this) &&
			    !m_unk_34.isPointInside(core::position2d<int>(event.m_mouseX, event.m_mouseY)))
			{
					m_cguiEnvironment->removeFocus(this);
					return false;
			}

			if (!m_unk_BD)
				setPressed(true);
			
			m_cguiEnvironment->setFocus(this);
			return true;
		}
		else
		if (event.m_mouseEvent == EMIE_LMOUSE_LEFT_UP)
		{
			bool wasPressed = m_unk_BC;
			//Environment->removeFocus(this);

			const core::position2d<int> point(event.m_mouseX, event.m_mouseY);
			if (m_unk_34.UpperLeftCorner.X > point.X || m_unk_34.UpperLeftCorner.Y > point.Y || m_unk_34.LowerRightCorner.X < point.X || m_unk_34.LowerRightCorner.Y < point.Y)
			{
				if (!m_unk_BD)
					setPressed(false);
				return true;
			}

			if (!m_unk_BD)
				setPressed(false);
			else
			{
				setPressed(!m_unk_BC);
			}
			
			if ((!m_unk_BD && wasPressed && m_iguiElement) ||
				(m_unk_BD && wasPressed != m_unk_BC))
			{
				SEvent newEvent;
				newEvent.m_unk_0 = EET_GUI_EVENT;
				newEvent.m_iguiElement = this;
				newEvent.m_cguiModalScreen = 0;
				newEvent.m_unk_10 = EGET_BUTTON_CLICKED;
				m_iguiElement->onEvent(newEvent);
			}

			return true;
		}
		break;
	default:
		break;
	}

	return m_iguiElement ? m_iguiElement->onEvent(event) : false;
}

void CGUIButton::setPressedImage(const boost::intrusive_ptr<glitch::video::ITexture> &image)
{

	m_unk_118 = image;
	if (image)
		m_pressedImageRect = core::recti(0, 0, image->getSize().Width, image->getSize().Height);

}

void CGUIButton::draw()
{
	if (!m_visible)
		return;

	IGUISkin* skin = m_cguiEnvironment->getSkin();
	video::IVideoDriver* driver = m_cguiEnvironment->getVideoDriver();

	IGUIFont* font = m_iguiFont;
	if (!m_iguiFont)
		font = skin->getFont(EGDF_BUTTON);

	core::recti rect = m_unk_24;

	// todo:	move sprite up and text down if the pressed state has a sprite
	//			draw sprites for focused and mouse-over 
	core::position2d<int> spritePos = m_unk_24.getCenter();

	if (!m_unk_BC)
	{
		if (m_unk_BF)
			skin->draw3DButtonPaneStandard(this, rect, &m_unk_34);

		if (m_unk_114)
		{
			core::position2d<int> pos = m_unk_24.getCenter();
			pos.X -= m_imageRect.getWidth() / 2;
			pos.Y -= m_imageRect.getHeight() / 2;

			video::C2DDriver::draw2DImage(driver, m_unk_114, pos, m_imageRect, &m_unk_34, 
				video::SColor(255,255,255,255), m_unk_BE);
		}
		if (m_iguiSpriteBank && m_unk_CC[EGUIBS_0].Index != -1)
		{
			// draw pressed sprite
			m_iguiSpriteBank->draw2DSprite(m_unk_CC[EGUIBS_0].Index, spritePos, 
				&m_unk_34, m_unk_CC[EGUIBS_0].Color, m_unk_C0, os::Timer::getTime(), 
				m_unk_CC[EGUIBS_0].Loop, true);
		}
	}
	else
	{
		if (m_unk_BF)
			skin->draw3DButtonPanePressed(this, rect, &m_unk_34);

		if (m_unk_118)
		{
			core::position2d<int> pos = m_unk_24.getCenter();
			pos.X -= m_pressedImageRect.getWidth() / 2;
			pos.Y -= m_pressedImageRect.getHeight() / 2;
			// patch by Alan Tyndall/Jonas Petersen
			if (m_unk_114 == m_unk_118 && m_pressedImageRect == m_imageRect)
			{
				pos.X += 1;
				pos.Y += 1;
			}
			video::C2DDriver::draw2DImage(driver, m_unk_118, pos, m_pressedImageRect, &m_unk_34,
				video::SColor(255,255,255,255), m_unk_BE);
		}

		if (m_iguiSpriteBank && m_unk_CC[static_cast<EGUI_BUTTON_STATE>(1)].Index != -1)
		{
			// draw sprite
			m_iguiSpriteBank->draw2DSprite(m_unk_CC[static_cast<EGUI_BUTTON_STATE>(1)].Index, spritePos, 
				&m_unk_34, m_unk_CC[static_cast<EGUI_BUTTON_STATE>(1)].Color, m_unk_C0, os::Timer::getTime(), 
				m_unk_CC[static_cast<EGUI_BUTTON_STATE>(1)].Loop, true);
		}

	}

	if (m_text.size())
	{
		rect = m_unk_24;
        if (m_unk_BC)
			rect.UpperLeftCorner.Y += 2;

		if (font)
			font->draw(m_text.c_str(), rect,
				skin->getColor(m_enabled ? EGUIDC_BUTTON_TEXT : EGUIDC_GRAY_TEXT), true, true, 
					&m_unk_34);
	}

	IGUIElement::draw();
}

CGUIButton::CGUIButton(glitch::gui::IGUIEnvironment *environment, glitch::gui::IGUIElement *parent, int id, glitch::core::recti rectangle, bool noclip)
: IGUIButton(environment, parent, id, rectangle), m_unk_BC(false),
	m_unk_BD(false), m_unk_BE(false), m_unk_BF(true),
	m_unk_C0(0), m_iguiSpriteBank(0), m_iguiFont(0), m_unk_114(0), m_unk_118(0)
{
	setNotClipped(noclip);

	// Initialize the sprites.
	for (unsigned int i=0; i<static_cast<EGUI_BUTTON_STATE>(6); ++i)
		m_unk_CC[i].Index = -1;

	// This element can be tabbed.
	setTabStop(true);
	setTabOrder(-1);
}

void CGUIButton::setSpriteBank(glitch::gui::IGUISpriteBank *sprites)
{
	if (sprites)
		sprites->grab();

	if (m_iguiSpriteBank)
		m_iguiSpriteBank->drop();

	m_iguiSpriteBank = sprites;
}

void CGUIButton::setOverrideFont(glitch::gui::IGUIFont *font)
{
	if (m_iguiFont)
		m_iguiFont->drop();

	m_iguiFont = font;

	if (m_iguiFont)
		m_iguiFont->grab();
}

void CGUIButton::setPressed(bool pressed)
{
	if (m_unk_BC != pressed)
	{
		m_unk_C0 = os::Timer::getTime();
		m_unk_BC = pressed;
	}
}

bool CGUIButton::isDrawingBorder() const
{
		return m_unk_BF;
}

bool CGUIButton::isAlphaChannelUsed() const
{
		return m_unk_BE;
}

void CGUIButton::setUseAlphaChannel(bool useAlphaChannel)
{
	m_unk_BE = useAlphaChannel;
}

bool CGUIButton::isPushButton() const
{
		return m_unk_BD;
}

bool CGUIButton::isPressed() const
{
		return m_unk_BC;
}

void CGUIButton::setIsPushButton(bool isPushButton)
{
	m_unk_BD = isPushButton;
}

void CGUIButton::setSprite(glitch::gui::EGUI_BUTTON_STATE state, int index, glitch::video::SColor color, bool loop)
{
	if (m_iguiSpriteBank)
	{
		m_unk_CC[(unsigned int)state].Index	= index;
		m_unk_CC[(unsigned int)state].Color	= color;
		m_unk_CC[(unsigned int)state].Loop	= loop;
	}
	else
	{
		m_unk_CC[(unsigned int)state].Index = -1;
	}
}

void CGUIButton::setDrawBorder(bool border)
{
	m_unk_BF = border;
}

}}
