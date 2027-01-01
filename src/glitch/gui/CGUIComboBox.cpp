// Copyright (C) 2002-2008 Nikolaus Gebhardt
// This file is part of the "Irrlicht Engine", version 1.5. It is altered: changed as in the engine of the game.
// For conditions of distribution and use, see copyright notice in irrlicht.h
#include "glitch/gui/CGUIComboBox.h"

#include "glitch/gui/CGUIListBox.h"
#include "glitch/io/IAttributes.h"
#include "glitch/gui/IGUIComboBox.h"
#include "glitch/gui/IGUIElement.h"
#include "glitch/gui/IGUIEnvironment.h"
#include "glitch/gui/IGUIFont.h"
#include "glitch/gui/IGUISkin.h"
#include "glitch/io/SAttributeReadWriteOptions.h"
#include "glitch/SEvent.h"
#include "glitch/irrEnums.h"
#include "glitch/irrNames.h"
#include "glitch/irrString.h"
#include "glitch/gui/IGUIButton.h"
#include "glitch/gui/IGUIStaticText.h"

namespace glitch { namespace gui {

FORCE_INLINE void CGUIComboBox::sendSelectionChangedEvent()
{
	if (IGUIElement::m_iguiElement)
	{
		SEvent event;

		event.m_unk_0 = EET_GUI_EVENT;
		event.m_iguiElement = this;
		event.m_cguiModalScreen = 0;
		event.m_unk_10 = EGET_COMBO_BOX_CHANGED;
		IGUIElement::m_iguiElement->onEvent(event);
	}
}

const wchar_t *CGUIComboBox::getItem(unsigned int idx) const
{
	if (idx >= m_unk_C8.size())
		return 0;

	return m_unk_C8[idx].c_str();
}

const wchar_t *CGUIComboBox::getText() const
{
	return getItem(m_selected);
}

}}

glitch::gui::CGUIComboBox::~CGUIComboBox()
{
}

namespace glitch { namespace gui {

HEADER_INLINE IGUIComboBox::~IGUIComboBox()
{
}

// inline in the headers of the original
HEADER_INLINE IGUIComboBox::IGUIComboBox(IGUIEnvironment *environment, IGUIElement *parent, int id, core::recti rectangle)
	: IGUIElement(EGUIET_COMBO_BOX, environment, parent, id, rectangle)
{
}

unsigned int CGUIComboBox::addItem(const wchar_t *text)
{
	m_unk_C8.push_back(core::stringw(text));

	if (m_selected == -1)
		setSelected(0);

	return m_unk_C8.size() - 1;
}

void CGUIComboBox::deserializeAttributes(glitch::io::IAttributes *in, glitch::io::SAttributeReadWriteOptions *options)
{
	IGUIComboBox::deserializeAttributes(in,options);

	setTextAlignment( (EGUI_ALIGNMENT) in->getEnum("HTextAlign", GUIAlignmentNames),
                      (EGUI_ALIGNMENT) in->getEnum("VTextAlign", GUIAlignmentNames));

	// clear the list
	clear();
	// get item count
	unsigned int c = in->getInt("ItemCount");
	// add items
	for (unsigned int i=0; i < c; ++i)
	{
		core::stringc s = "Item";
		s += i;
		s += "Text";
		addItem(in->getStringW(s.c_str()).c_str());
	}

	setSelected(in->getInt("Selected"));
}

void CGUIComboBox::clear()
{
	m_unk_C8.clear();
	setSelected(-1);
}

void CGUIComboBox::removeItem(unsigned int idx)
{
	if (idx >= m_unk_C8.size())
		return;

	if (m_selected == (int)idx)
		setSelected(-1);

	m_unk_C8.erase(m_unk_C8.begin() + idx);
}

bool CGUIComboBox::onEvent(const glitch::SEvent &event)
{
	if (m_enabled)
	{
		switch(event.m_unk_0)
		{

		case EET_KEY_INPUT_EVENT:
			if (m_cguiListBox && event.m_isKeyPressed && event.m_key == KEY_ESCAPE)
			{
				// hide list box
				openCloseMenu();
				return true;
			}
			else
			if (event.m_key == KEY_RETURN || event.m_key == KEY_SPACE)
			{
				if (!event.m_isKeyPressed)
					openCloseMenu();

				m_unk_BC->setPressed(m_cguiListBox == 0);

				return true;
			}
			else
			if (event.m_isKeyPressed)
			{
				int oldSelected = m_selected;
				bool absorb = true;
				switch (event.m_key)
				{
					case KEY_DOWN: 
						setSelected(m_selected+1); 
						break;
					case KEY_UP: 
						setSelected(m_selected-1);
						break;
					case KEY_HOME:
					case KEY_PRIOR:
						setSelected(0);
						break;
					case KEY_END:
					case KEY_NEXT:
						setSelected((int)m_unk_C8.size()-1);
						break;
					default:
						absorb = false;
				}

				if (m_selected <0)
					setSelected(0);

				if (m_selected >= (int)m_unk_C8.size())
					setSelected((int)m_unk_C8.size() -1);

				if (m_selected != oldSelected)
					sendSelectionChangedEvent();

				if (absorb)
					return true;
			}
			break;

		case EET_GUI_EVENT:

			switch(event.m_unk_10)
			{
			case EGET_ELEMENT_FOCUS_LOST:
				if (m_cguiListBox && 
					(m_cguiEnvironment->hasFocus(m_cguiListBox) || m_cguiListBox->isMyChild(event.m_iguiElement) ) && 
					event.m_cguiModalScreen != this && 
					event.m_cguiModalScreen != m_unk_BC && 
					event.m_cguiModalScreen != m_cguiListBox && 
					!m_cguiListBox->isMyChild(event.m_cguiModalScreen))
				{
					openCloseMenu();
				}
				break;
			case EGET_BUTTON_CLICKED:
				if (event.m_iguiElement == m_unk_BC)
				{
					openCloseMenu();
					return true;
				}
				break;
			case EGET_LISTBOX_SELECTED_AGAIN:
			case EGET_LISTBOX_CHANGED:
				if (event.m_iguiElement == m_cguiListBox)
				{
					setSelected(m_cguiListBox->getSelected());
					if (m_selected <0 || m_selected >= (int)m_unk_C8.size())
						setSelected(-1);
					openCloseMenu();

					sendSelectionChangedEvent();
				}
				return true;
			default:
				break;
			}
			break;
		case EET_MOUSE_INPUT_EVENT:

			switch(event.m_mouseEvent)
			{
			case EMIE_LMOUSE_PRESSED_DOWN:
				{
					core::position2d<int> p(event.m_mouseX, event.m_mouseY);
					
					// send to list box
					if (m_cguiListBox && m_cguiListBox->isPointInside(p) && m_cguiListBox->onEvent(event))
						return true;

					return true;
				}
			case EMIE_LMOUSE_LEFT_UP:
				{
					core::position2d<int> p(event.m_mouseX, event.m_mouseY);

					// send to list box
					if (!(m_cguiListBox &&
							m_cguiListBox->getAbsolutePosition().isPointInside(p) &&
							m_cguiListBox->onEvent(event)))
						openCloseMenu();
					return true;
				}
			case EMIE_MOUSE_WHEEL:
				{
					int oldSelected = m_selected;
					setSelected( m_selected +(event.m_wheel < 0) ? 1 : -1);

					if (m_selected <0)
						setSelected(0);

					if (m_selected >= (int)m_unk_C8.size())
						setSelected((int)m_unk_C8.size() -1);

					if (m_selected != oldSelected)
						sendSelectionChangedEvent();
				}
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

void CGUIComboBox::serializeAttributes(glitch::io::IAttributes *out, glitch::io::SAttributeReadWriteOptions *options) const
{
	IGUIComboBox::serializeAttributes(out,options);

	out->addEnum("HTextAlign", static_cast<int>(m_hTextAlign), GUIAlignmentNames);
	out->addEnum("VTextAlign", static_cast<int>(m_vTextAlign), GUIAlignmentNames);

	out->addInt	("Selected",	m_selected );
	out->addInt	("ItemCount",	m_unk_C8.size());
	for (unsigned int i=0; i < m_unk_C8.size(); ++i)
	{
		core::stringc s = "Item";
		s += i;
		s += "Text";
		out->addString(s.c_str(), m_unk_C8[i].c_str());
	}
}

CGUIComboBox::CGUIComboBox(glitch::gui::IGUIEnvironment *environment, glitch::gui::IGUIElement *parent, int id, glitch::core::recti rectangle)
: IGUIComboBox(environment, parent, id, rectangle),
	m_unk_BC(0), m_cguiStaticText(0), m_cguiListBox(0), m_selected(-1), m_unk_D8(false), m_iguiElement(0),
	m_hTextAlign(EGUIA_UPPER_LEFT), m_vTextAlign(EGUIA_CENTER)
{

	IGUISkin* skin = m_cguiEnvironment->getSkin();

	int width = 15;
	if (skin)
		width = skin->getSize(EGUIDS_WINDOW_BUTTON_WIDTH);

	core::recti r;
	r.UpperLeftCorner.X = rectangle.getWidth() - width - 2;
	r.LowerRightCorner.X = rectangle.getWidth() - 2;
	
	r.UpperLeftCorner.Y = 2;
	r.LowerRightCorner.Y = rectangle.getHeight() - 2;

	m_unk_BC = m_cguiEnvironment->addButton(r, this, -1, L"");
	if (skin && skin->getSpriteBank())
	{
		m_unk_BC->setSpriteBank(skin->getSpriteBank());
		m_unk_BC->setSprite(EGUIBS_0, skin->getIcon(EGUIDI_CURSOR_DOWN), skin->getColor(EGUIDC_WINDOW_SYMBOL));
		m_unk_BC->setSprite(static_cast<EGUI_BUTTON_STATE>(1), skin->getIcon(EGUIDI_CURSOR_DOWN), skin->getColor(EGUIDC_WINDOW_SYMBOL));
	}
	m_unk_BC->setAlignment(EGUIA_LOWER_RIGHT, EGUIA_LOWER_RIGHT, EGUIA_UPPER_LEFT, EGUIA_LOWER_RIGHT);
	m_unk_BC->setSubElement(true);
	m_unk_BC->setTabStop(false);

	r.UpperLeftCorner.X = 2;
	r.UpperLeftCorner.Y = 2;
	r.LowerRightCorner.X = m_unk_14.getWidth() - (m_unk_BC->getAbsolutePosition().getWidth() + 2);
	r.LowerRightCorner.Y = m_unk_14.getHeight() - 2;

	m_cguiStaticText = m_cguiEnvironment->addStaticText(L"", r, false, false, this, -1, false);
	m_cguiStaticText->setSubElement(true);
	m_cguiStaticText->setAlignment(EGUIA_UPPER_LEFT, EGUIA_LOWER_RIGHT, EGUIA_UPPER_LEFT, EGUIA_LOWER_RIGHT);
	m_cguiStaticText->setTextAlignment(EGUIA_UPPER_LEFT, EGUIA_CENTER);
	m_cguiStaticText->enableOverrideColor(true);

	setNotClipped(true);

	// this element can be tabbed to
	setTabStop(true);
	setTabOrder(-1);
}

void CGUIComboBox::draw()
{
	if (!m_visible)
		return;

	IGUISkin* skin = m_cguiEnvironment->getSkin();
	IGUIElement *currentFocus = m_cguiEnvironment->getFocus();
	if (currentFocus != m_iguiElement)
	{
		m_unk_D8 = currentFocus == this || isMyChild(currentFocus);
		m_iguiElement = currentFocus;

		m_cguiStaticText->setBackgroundColor(skin->getColor(EGUIDC_HIGHLIGHT));
		m_cguiStaticText->setDrawBackground(m_unk_D8);
		m_cguiStaticText->setOverrideColor(skin->getColor(m_unk_D8 ? EGUIDC_HIGHLIGHT_TEXT : EGUIDC_BUTTON_TEXT));
	}

	core::recti frameRect(m_unk_24);

	// draw the border

	skin->draw3DSunkenPane(this, skin->getColor(EGUIDC_3_DHIGHLIGHT),
		true, true, frameRect, &m_unk_34);

	// draw children
	IGUIElement::draw();
}

void CGUIComboBox::setSelected(int idx)
{
	if (idx < -1 || idx >= (int)m_unk_C8.size())
		return;

	m_selected = idx;
	if (m_selected == -1)
		m_cguiStaticText->setText(L""); 
	else
		m_cguiStaticText->setText(m_unk_C8[m_selected].c_str());
}

void CGUIComboBox::openCloseMenu()
{
	if (m_cguiListBox)
	{
		// close list box
		m_cguiEnvironment->setFocus(this);
		m_cguiListBox->remove();
		m_cguiListBox = 0;
	}
	else
	{
		if (IGUIElement::m_iguiElement)
			IGUIElement::m_iguiElement->bringToFront(this);

		IGUISkin* skin = m_cguiEnvironment->getSkin();		
		int h = m_unk_C8.size();

		if (h > 5)
			h = 5;
		if (h == 0)
			h = 1;

		IGUIFont* font = skin->getFont();
		if (font)
			h *= (font->getDimension(L"A").Height + 4);

		// open list box
		core::recti r(0, m_unk_24.getHeight(),
			m_unk_24.getWidth(), m_unk_24.getHeight() + h);

		m_cguiListBox = new CGUIListBox(m_cguiEnvironment, this, -1, r, false, true, true);
		m_cguiListBox->setSubElement(true);
		m_cguiListBox->drop();

		for (int i=0; i<(int)m_unk_C8.size(); ++i)
			m_cguiListBox->addItem(m_unk_C8[i].c_str());

		m_cguiListBox->setSelected(m_selected);

		// set focus
		m_cguiEnvironment->setFocus(m_cguiListBox);
	}
}

unsigned int CGUIComboBox::getItemCount() const
{
	return m_unk_C8.size();
}

int CGUIComboBox::getSelected() const
{
	return m_selected;
}

void CGUIComboBox::setTextAlignment(glitch::gui::EGUI_ALIGNMENT horizontal, glitch::gui::EGUI_ALIGNMENT vertical)
{
	m_hTextAlign = horizontal;
	m_vTextAlign = vertical;
	m_cguiStaticText->setTextAlignment(horizontal, vertical);
}

}}
