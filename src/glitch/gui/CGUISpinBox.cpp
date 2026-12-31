// Copyright (C) 2002-2008 Nikolaus Gebhardt
// This file is part of the "Irrlicht Engine", version 1.5. It is altered: changed as in the engine of the game.
// For conditions of distribution and use, see copyright notice in irrlicht.h

#include "glitch/gui/CGUISpinBox.h"
#include <cwchar>
#include <cfloat>
#include "glitch/io/IAttributes.h"
#include "glitch/gui/IGUIEditBox.h"
#include "glitch/gui/IGUIElement.h"
#include "glitch/gui/IGUIEnvironment.h"
#include "glitch/gui/IGUISkin.h"
#include "glitch/gui/IGUISpinBox.h"
#include "glitch/gui/IGUISpriteBank.h"
#include "glitch/io/SAttributeReadWriteOptions.h"
#include "glitch/SEvent.h"
#include "glitch/core/fast_atof.h"
#include "glitch/irrEnums.h"
#include "glitch/irrNames.h"
#include "glitch/irrString.h"
#include "glitch/gui/IGUIButton.h"
#include "glitch/os/Printer.h"

namespace glitch { namespace core {
glitch::core::stringc stringw2stringc(const glitch::core::stringw &);
glitch::core::stringc stringw2stringc(const wchar_t *);
}}

namespace glitch { namespace gui {

// inline in the headers of the original
HEADER_INLINE IGUISpinBox::IGUISpinBox(IGUIEnvironment *environment, IGUIElement *parent, int id, core::recti rectangle)
	: IGUIElement(EGUIET_SPIN_BOX, environment, parent, id, rectangle)
{
}

HEADER_INLINE IGUISpinBox::~IGUISpinBox()
{
}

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

CGUISpinBox::CGUISpinBox(const wchar_t *text, glitch::gui::IGUIEnvironment *environment, glitch::gui::IGUIElement *parent, int id, const glitch::core::recti &rectangle)
: IGUISpinBox(environment, parent, id, rectangle),
	m_unk_BC(0), m_unk_C0(0), m_unk_C4(0), m_stepSize(1.f),
	m_min(-FLT_MAX), m_max(FLT_MAX), m_unk_D4(L"%f"),
	m_decimalPlaces(-1)
{
	int ButtonWidth = 16;
	IGUISpriteBank *sb = 0;
	if (environment && environment->getSkin())
	{
		ButtonWidth = environment->getSkin()->getSize(EGUIDS_SCROLL_BAR_SIZE);
		sb = environment->getSkin()->getSpriteBank();
	}

	m_unk_C4 = m_cguiEnvironment->addButton(
		core::recti(rectangle.getWidth() - ButtonWidth, rectangle.getHeight()/2 +1,
						rectangle.getWidth(), rectangle.getHeight()), this);
	m_unk_C4->grab();
	m_unk_C4->setSubElement(true);
	m_unk_C4->setTabStop(false);
	m_unk_C4->setAlignment(EGUIA_LOWER_RIGHT, EGUIA_LOWER_RIGHT, EGUIA_CENTER, EGUIA_LOWER_RIGHT);

	m_unk_C0 = m_cguiEnvironment->addButton(
		core::recti(rectangle.getWidth() - ButtonWidth, 0,
						rectangle.getWidth(), rectangle.getHeight()/2), this);
	m_unk_C0->grab();
	m_unk_C0->setSubElement(true);
	m_unk_C0->setTabStop(false);
	m_unk_C0->setAlignment(EGUIA_LOWER_RIGHT, EGUIA_LOWER_RIGHT, EGUIA_UPPER_LEFT, EGUIA_CENTER);
	if (sb)
	{
		IGUISkin *skin = environment->getSkin();
		m_unk_C4->setSpriteBank(sb);
		m_unk_C4->setSprite(EGUIBS_0, skin->getIcon(EGUIDI_SMALL_CURSOR_DOWN), skin->getColor(EGUIDC_WINDOW_SYMBOL));
		m_unk_C4->setSprite(static_cast<EGUI_BUTTON_STATE>(1), skin->getIcon(EGUIDI_SMALL_CURSOR_DOWN), skin->getColor(EGUIDC_WINDOW_SYMBOL));
		m_unk_C0->setSpriteBank(sb);
		m_unk_C0->setSprite(EGUIBS_0, skin->getIcon(EGUIDI_SMALL_CURSOR_UP), skin->getColor(EGUIDC_WINDOW_SYMBOL));
		m_unk_C0->setSprite(static_cast<EGUI_BUTTON_STATE>(1), skin->getIcon(EGUIDI_SMALL_CURSOR_UP), skin->getColor(EGUIDC_WINDOW_SYMBOL));
	}
	else
	{
		m_unk_C4->setText(L"-");
		m_unk_C0->setText(L"+");
	}

	const core::recti rectEdit(0, 0, rectangle.getWidth() - ButtonWidth - 1, rectangle.getHeight());
	m_unk_BC = m_cguiEnvironment->addEditBox(text, rectEdit, true, this, -1);
	m_unk_BC->grab();
	m_unk_BC->setSubElement(true);
	m_unk_BC->setAlignment(EGUIA_UPPER_LEFT, EGUIA_LOWER_RIGHT, EGUIA_UPPER_LEFT, EGUIA_LOWER_RIGHT);
}

void CGUISpinBox::setDecimalPlaces(int places)
{
	m_decimalPlaces = places;
	if (places == -1)
		m_unk_D4 = L"%f";
	else
	{
		wchar_t digits[256];
		swprintf(digits, 256, L"%d", places);
		m_unk_D4 = L"%.";
		m_unk_D4 += digits;
		m_unk_D4 += L"f";
	}
	setValue(getValue());
}

float CGUISpinBox::getValue() const
{
	const wchar_t* val = m_unk_BC->getText();
	if ( !val )
		return 0.f;
	return core::fast_atof(core::stringw2stringc(val).c_str());
}

}}
