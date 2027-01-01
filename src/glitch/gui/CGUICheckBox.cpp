// Copyright (C) 2002-2008 Nikolaus Gebhardt
// This file is part of the "Irrlicht Engine", version 1.5. It is altered: changed as in the engine of the game.
// For conditions of distribution and use, see copyright notice in irrlicht.h

#include "glitch/gui/CGUICheckBox.h"
#include "glitch/io/IAttributes.h"
#include "glitch/gui/IGUICheckBox.h"
#include "glitch/gui/IGUIElement.h"
#include "glitch/gui/IGUIEnvironment.h"
#include "glitch/gui/IGUIFont.h"
#include "glitch/gui/IGUISkin.h"
#include "glitch/io/SAttributeReadWriteOptions.h"
#include "glitch/SEvent.h"
#include "glitch/os/Timer.h"
#include "glitch/irrEnums.h"
#include "glitch/irrNames.h"
#include "glitch/irrString.h"

namespace glitch { namespace gui {

// inline in the headers of the original
HEADER_INLINE IGUICheckBox::IGUICheckBox(IGUIEnvironment *environment, IGUIElement *parent, int id, core::recti rectangle)
	: IGUIElement(EGUIET_CHECK_BOX, environment, parent, id, rectangle)
{
}

HEADER_INLINE IGUICheckBox::~IGUICheckBox()
{
}

void CGUICheckBox::deserializeAttributes(glitch::io::IAttributes *in, glitch::io::SAttributeReadWriteOptions *options)
{
	m_unk_BD = in->getBool("Checked");

	IGUICheckBox::deserializeAttributes(in,options);
}

bool CGUICheckBox::onEvent(const glitch::SEvent &event)
{
	if (m_enabled)
	{
		switch(event.m_unk_0)
		{
		case EET_KEY_INPUT_EVENT:
			if (event.m_isKeyPressed &&
				(event.m_key == KEY_RETURN || 
				 event.m_key == KEY_SPACE))
			{
				m_unk_BC = true;
				return true;
			}
			else
			if (m_unk_BC && event.m_isKeyPressed && event.m_key == KEY_ESCAPE)
			{
				m_unk_BC = false;
				return true;
			}
			else
			if (!event.m_isKeyPressed && m_unk_BC &&
				(event.m_key == KEY_RETURN || 
				 event.m_key == KEY_SPACE))
			{
				m_unk_BC = false;
				if (m_iguiElement)
				{
					SEvent newEvent;
					newEvent.m_unk_0 = EET_GUI_EVENT;
					newEvent.m_iguiElement = this;
					newEvent.m_cguiModalScreen = 0;
					m_unk_BD = !m_unk_BD;
					newEvent.m_unk_10 = EGET_CHECKBOX_CHANGED;
					m_iguiElement->onEvent(newEvent);
				}
				return true;
			}
			break;
		case EET_GUI_EVENT:
			if (event.m_unk_10 == EGET_ELEMENT_FOCUS_LOST)
			{
				if (event.m_iguiElement == this)
					m_unk_BC = false;
			}
			break;
		case EET_MOUSE_INPUT_EVENT:
			if (event.m_mouseEvent == EMIE_LMOUSE_PRESSED_DOWN)
			{
				m_unk_BC = true;
				m_unk_C0 = os::Timer::getTime();
				m_cguiEnvironment->setFocus(this);
				return true;
			}
			else
			if (event.m_mouseEvent == EMIE_LMOUSE_LEFT_UP)
			{
				bool wasPressed = m_unk_BC;
				m_cguiEnvironment->removeFocus(this);
				m_unk_BC = false;

				if (wasPressed && m_iguiElement)
				{
					const int mouseY = event.m_mouseY;
					const int mouseX = event.m_mouseX;
					if (mouseX < m_unk_34.UpperLeftCorner.X || mouseY < m_unk_34.UpperLeftCorner.Y ||
						mouseX > m_unk_34.LowerRightCorner.X || mouseY > m_unk_34.LowerRightCorner.Y)
					{
						m_unk_BC = false;
						return true;
					}

					SEvent newEvent;
					newEvent.m_unk_0 = EET_GUI_EVENT;
					newEvent.m_iguiElement = this;
					newEvent.m_cguiModalScreen = 0;
					m_unk_BD = !m_unk_BD;
					newEvent.m_unk_10 = EGET_CHECKBOX_CHANGED;
					m_iguiElement->onEvent(newEvent);
				}

				return true;
			}
			break;
		default:
			break;
		}
	}

	return IGUIElement::onEvent(event);
}

void CGUICheckBox::serializeAttributes(glitch::io::IAttributes *out, glitch::io::SAttributeReadWriteOptions *options) const
{
	IGUICheckBox::serializeAttributes(out,options);
	out->addBool	("Checked",	m_unk_BD );
}

void CGUICheckBox::draw()
{
	if (!m_visible)
		return;

	IGUISkin* skin = m_cguiEnvironment->getSkin();

	core::recti rect = m_unk_24;

	int height = skin->getSize(EGUIDS_CHECK_BOX_WIDTH);

	core::recti checkRect(m_unk_24.UpperLeftCorner.X,
								((m_unk_24.getHeight() - height) / 2) + m_unk_24.UpperLeftCorner.Y,
								 0, 0);

	checkRect.LowerRightCorner.X = checkRect.UpperLeftCorner.X + height;
	checkRect.LowerRightCorner.Y = checkRect.UpperLeftCorner.Y + height;

	skin->draw3DSunkenPane(this, skin->getColor(m_unk_BC || !m_enabled ? EGUIDC_3_DFACE : EGUIDC_ACTIVE_CAPTION),
		false, true, checkRect, &m_unk_34);

	if (m_unk_BD && m_cguiEnvironment->getSkin())
		m_cguiEnvironment->getSkin()->drawIcon(this, EGUIDI_CHECK_BOX_CHECKED, checkRect.getCenter(), 
			m_unk_C0, os::Timer::getTime(), false, &m_unk_34);

	if (m_text.size())
	{
		checkRect = m_unk_24;
		checkRect.UpperLeftCorner.X += height + 5;

		IGUIFont* font = skin->getFont();
		if (font)
			font->draw(m_text.c_str(), checkRect, 
			skin->getColor(EGUIDC_BUTTON_TEXT), false, true, &m_unk_34);
	}

	IGUIElement::draw();
}

CGUICheckBox::CGUICheckBox(bool checked, glitch::gui::IGUIEnvironment *environment, glitch::gui::IGUIElement *parent, int id, glitch::core::recti rectangle)
: IGUICheckBox(environment, parent, id, rectangle), m_unk_BC(false), m_unk_BD(checked), m_unk_C0(0)
{

	// this element can be tabbed into
	setTabStop(true);
	setTabOrder(-1);
}

bool CGUICheckBox::isChecked() const
{
		return m_unk_BD;
}

void CGUICheckBox::setChecked(bool checked)
{
	m_unk_BD = checked;
}

}}
