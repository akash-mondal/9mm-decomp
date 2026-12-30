// Copyright (C) 2002-2008 Nikolaus Gebhardt
// This file is part of the "Irrlicht Engine", version 1.5. It is altered: changed as in the engine of the game.
// For conditions of distribution and use, see copyright notice in irrlicht.h

#include "glitch/gui/CGUISpinBox.h"
#include "glitch/io/IAttributes.h"
#include "glitch/gui/IGUIEditBox.h"
#include "glitch/gui/IGUIElement.h"
#include "glitch/gui/IGUIEnvironment.h"
#include "glitch/gui/IGUISkin.h"
#include "glitch/gui/IGUISpinBox.h"
#include "glitch/gui/IGUISpriteBank.h"
#include "glitch/io/SAttributeReadWriteOptions.h"
#include "glitch/SEvent.h"
#include "glitch/irrEnums.h"
#include "glitch/irrNames.h"
#include "glitch/irrString.h"
#include "functions.h"
#include "globals.h"

namespace glitch { namespace gui {

CGUISpinBox::~CGUISpinBox()
{
	if (m_unk_C0)
		m_unk_C0->drop();
	if (m_unk_C4)
		m_unk_C4->drop();
	if (m_unk_BC)
		m_unk_BC->drop();
}

void CGUISpinBox::deserializeAttributes(glitch::io::IAttributes *in, glitch::io::SAttributeReadWriteOptions *options)
{
	IGUIElement::deserializeAttributes(in, options);
	setRange(in->getFloat("Min"), in->getFloat("Max"));
	setStepSize(in->getFloat("Step"));
	setDecimalPlaces(in->getInt("DecimalPlaces"));
}

bool CGUISpinBox::onEvent(const glitch::SEvent &event)
{
	if (m_enabled)
	{
		bool changeEvent = false;
		switch(event.m_unk_0)
		{
		case EET_GUI_EVENT:
			if (event.m_unk_10 == EGET_BUTTON_CLICKED)
			{
				if (event.m_iguiElement == m_unk_C0)
				{
					float val = getValue();
					val += m_stepSize;
					setValue(val);
					changeEvent = true;
				}
				else if ( event.m_iguiElement == m_unk_C4)
				{
					float val = getValue();
					val -= m_stepSize;
					setValue(val);
					changeEvent = true;
				}
			}
			if ( event.m_unk_10 == EGET_EDITBOX_ENTER )
			{
				if (event.m_iguiElement == m_unk_BC)
				{
					verifyValueRange();
					changeEvent = true;
				}
			}
			break;
		default:
		break;
		}

		if ( changeEvent )
		{
			SEvent e;
			e.m_unk_0 = EET_GUI_EVENT;
			e.m_iguiElement = this;
			e.m_cguiModalScreen = 0;

			e.m_unk_10 = EGET_SPINBOX_CHANGED;
			if ( m_iguiElement )
				m_iguiElement->onEvent(e);
			return true;
		}
	}

	return IGUIElement::onEvent(event);
}

void CGUISpinBox::serializeAttributes(glitch::io::IAttributes *out, glitch::io::SAttributeReadWriteOptions *options) const
{
	IGUIElement::serializeAttributes(out, options);
	out->addFloat("Min", getMin());
	out->addFloat("Max", getMax());
	out->addFloat("Step", getStepSize());
	out->addInt("DecimalPlaces", m_decimalPlaces);
}

void CGUISpinBox::setValue(float val)
{
	wchar_t str[100];

	swprintf(str, 99, m_unk_D4.c_str(), val);
	m_unk_BC->setText(str);
	verifyValueRange();
}

const wchar_t *CGUISpinBox::getText() const
{
	return m_unk_BC->getText();
}

void CGUISpinBox::setText(const wchar_t *text)
{
	m_unk_BC->setText(text);
	setValue(getValue());
	verifyValueRange();
}

void CGUISpinBox::verifyValueRange()
{
	float val = getValue();
	if ( val < m_min )
		val = m_min;
	else if ( val > m_max )
		val = m_max;
	else
		return;

	setValue(val);
}

void CGUISpinBox::setStepSize(float step)
{
	m_stepSize = step;
}

float CGUISpinBox::getStepSize() const
{
	return m_stepSize;
}

float CGUISpinBox::getMax() const
{
	return m_max;
}

float CGUISpinBox::getMin() const
{
	return m_min;
}

void CGUISpinBox::setRange(float min, float max)
{
	m_min = min;
	m_max = max;
	verifyValueRange();
}

glitch::gui::IGUIEditBox *CGUISpinBox::getEditBox() const
{
	return m_unk_BC;
}

}}
