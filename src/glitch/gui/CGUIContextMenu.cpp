// Copyright (C) 2002-2008 Nikolaus Gebhardt
// This file is part of the "Irrlicht Engine", version 1.5. It is altered: changed as in the engine of the game.
// For conditions of distribution and use, see copyright notice in irrlicht.h

#include "glitch/gui/CGUIContextMenu.h"
#include "glitch/io/IAttributes.h"
#include "glitch/gui/IGUIContextMenu.h"
#include "glitch/gui/IGUIElement_bodies.h"
#include "glitch/gui/IGUIEnvironment.h"
#include "glitch/gui/IGUIFont.h"
#include "glitch/gui/IGUISkin.h"
#include "glitch/gui/IGUISpriteBank.h"
#include "glitch/io/SAttributeReadWriteOptions.h"
#include "glitch/SEvent.h"
#include "glitch/os/Timer.h"
#include "glitch/irrEnums.h"
#include "glitch/irrNames.h"
#include "glitch/irrString.h"

namespace glitch { namespace gui {

// inline in the headers of the original
HEADER_INLINE IGUIContextMenu::IGUIContextMenu(IGUIEnvironment *environment, IGUIElement *parent, int id, core::recti rectangle)
	: IGUIElement(EGUIET_CONTEXT_MENU, environment, parent, id, rectangle)
{
}

HEADER_INLINE IGUIContextMenu::~IGUIContextMenu()
{
}

void CGUIContextMenu::removeAllItems()
{
	for (unsigned int i=0; i<m_unk_C0.size(); ++i)
		if (m_unk_C0[i].m_cguiContextMenu)
			m_unk_C0[i].m_cguiContextMenu->drop();

	m_unk_C0.clear();
	recalculateSize();
}

void CGUIContextMenu::deserializeAttributes(glitch::io::IAttributes *in, glitch::io::SAttributeReadWriteOptions *options)
{
	IGUIElement::deserializeAttributes(in,options);

	m_position = in->getPosition2d("Position");

	// link to this item's parent
	if (IGUIElement::m_iguiElement && ( IGUIElement::m_iguiElement->getType() == EGUIET_CONTEXT_MENU || IGUIElement::m_iguiElement->getType() == EGUIET_MENU ) )
		((CGUIContextMenu*)IGUIElement::m_iguiElement)->setSubMenu(in->getInt("ParentItem"),this);


	removeAllItems();

	// read the item list
	const int count = in->getInt("ItemCount");

	for (int i=0; i<count; ++i)
	{
		core::stringc tmp;
		core::stringw txt;
		int commandid;
		bool enabled;
		bool checked;

		tmp = "IsSeparator"; tmp += i;
		if ( in->getBool(tmp.c_str()) )
			addSeparator();
		else
		{
			tmp = "Text"; tmp += i;
			txt = in->getStringW(tmp.c_str());

			tmp = "CommandID"; tmp += i;
			commandid = in->getInt(tmp.c_str());

			tmp = "Enabled"; tmp += i;
			enabled = in->getBool(tmp.c_str());

			tmp = "Checked"; tmp += i;
			checked = in->getBool(tmp.c_str());

			addItem(core::stringw(txt.c_str()).c_str(), commandid, enabled, false, checked);
		}
	}

	recalculateSize();
}

unsigned int CGUIContextMenu::addItem(const wchar_t *text, int id, bool enabled, bool hasSubMenu, bool checked)
{
	SItem s;
	s.m_unk_5 = enabled;
	s.m_checked = checked;
	s.m_unk_0 = text ? text : L"";
	s.m_unk_4 = (text == 0);
	s.m_cguiContextMenu = 0;
	s.m_unk_18 = id;

	if (hasSubMenu)
	{
		s.m_cguiContextMenu = new CGUIContextMenu(m_cguiEnvironment, this, id,
			core::recti(0,0,100,100), false, false);
		s.m_cguiContextMenu->setVisible(false);
	}

	m_unk_C0.push_back(s);

	recalculateSize();
	return m_unk_C0.size() - 1;
}

void CGUIContextMenu::removeItem(unsigned int idx)
{
	if (idx >= m_unk_C0.size())
		return;

	if (m_unk_C0[idx].m_cguiContextMenu)
	{
		m_unk_C0[idx].m_cguiContextMenu->drop();
		m_unk_C0[idx].m_cguiContextMenu = 0;
	}

	m_unk_C0.erase(m_unk_C0.begin() + idx);
	recalculateSize();
}

CGUIContextMenu::~CGUIContextMenu()
{
	for (unsigned int i=0; i<m_unk_C0.size(); ++i)
		if (m_unk_C0[i].m_cguiContextMenu)
			m_unk_C0[i].m_cguiContextMenu->drop();

	if (m_referenceCounted)
		m_referenceCounted->drop();
}

void CGUIContextMenu::serializeAttributes(glitch::io::IAttributes *out, glitch::io::SAttributeReadWriteOptions *options) const
{
	IGUIElement::serializeAttributes(out,options);
	out->addPosition2d("Position", m_position);

	if (IGUIElement::m_iguiElement->getType() == EGUIET_CONTEXT_MENU || IGUIElement::m_iguiElement->getType() == EGUIET_MENU )
	{
		const IGUIContextMenu* const ptr = (const IGUIContextMenu*)IGUIElement::m_iguiElement;
		// find the position of this item in its parent's list
		unsigned int i;
		// VC6 needs the cast for this
		for (i=0; (i<ptr->getItemCount()) && (ptr->getSubMenu(i) != (const IGUIContextMenu*)this); ++i)
			; // do nothing

		out->addInt("ParentItem", i);
	}

	// write out the item list
	out->addInt("ItemCount", m_unk_C0.size());

	core::stringc tmp;

	for (unsigned int i=0; i < m_unk_C0.size(); ++i)
	{
		tmp = "IsSeparator"; tmp += i;
		out->addBool(tmp.c_str(), m_unk_C0[i].m_unk_4);

		if (!m_unk_C0[i].m_unk_4)
		{
			tmp = "Text"; tmp += i;
			out->addString(tmp.c_str(), m_unk_C0[i].m_unk_0.c_str());
			tmp = "CommandID"; tmp += i;
			out->addInt(tmp.c_str(), m_unk_C0[i].m_unk_18);
			tmp = "Enabled"; tmp += i;
			out->addBool(tmp.c_str(), m_unk_C0[i].m_unk_5);
		}
	}
}

bool CGUIContextMenu::onEvent(const glitch::SEvent &event)
{
	if (m_enabled)
	{

		switch(event.m_unk_0)
		{
		case EET_GUI_EVENT:
			switch(event.m_unk_10)
			{
			case EGET_ELEMENT_FOCUS_LOST:
				if (event.m_iguiElement == this && !isMyChild(event.m_cguiModalScreen) && m_unk_DC)
				{
					// set event parent of submenus
					setEventParent(IGUIElement::m_iguiElement);
					remove();
					return false;
				}
				break;
			case EGET_ELEMENT_FOCUSED:
				if (event.m_iguiElement == this && !m_unk_DC)
				{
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
			case EMIE_LMOUSE_LEFT_UP:
				{
					// menu might be removed if it loses focus in sendClick, so grab a reference
					grab();
					const unsigned int t = sendClick(core::position2d<int>(event.m_mouseX, event.m_mouseY));
					if ((t==0 || t==1) && m_cguiEnvironment->hasFocus(this))
						m_cguiEnvironment->removeFocus(this);
					drop();
				}
				return true;
			case EMIE_LMOUSE_PRESSED_DOWN:
				return true;
			case EMIE_MOUSE_MOVED:
				if (m_cguiEnvironment->hasFocus(this))
					highlight(core::position2d<int>(event.m_mouseX, event.m_mouseY), true);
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

void CGUIContextMenu::setItemText(unsigned int idx, const wchar_t *text)
{
	if (idx >= m_unk_C0.size())
		return;

	m_unk_C0[idx].m_unk_0 = text;
	recalculateSize();
}

void CGUIContextMenu::draw()
{
	if (!m_visible)
		return;

	IGUISkin* skin = m_cguiEnvironment->getSkin();

	if (!skin)
		return;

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

	IGUISpriteBank* sprites = skin->getSpriteBank();

	core::recti rect = m_unk_24;
	core::recti* clip = 0;

	// draw frame
	skin->draw3DMenuPane(this, m_unk_24, clip);

	// loop through all menu items

	rect = m_unk_24;
	int y = m_unk_24.UpperLeftCorner.Y;

	for (int i=0; i<(int)m_unk_C0.size(); ++i)
	{
		if (m_unk_C0[i].m_unk_4)
		{
			// draw separator
			rect = m_unk_24;
			rect.UpperLeftCorner.Y += m_unk_C0[i].m_unk_10 + 3;
			rect.LowerRightCorner.Y = rect.UpperLeftCorner.Y + 1;
			rect.UpperLeftCorner.X += 5;
			rect.LowerRightCorner.X -= 5;
			skin->draw2DRectangle(this, skin->getColor(EGUIDC_3_DSHADOW), rect, clip);

			rect.LowerRightCorner.Y += 1;
			rect.UpperLeftCorner.Y += 1;
			skin->draw2DRectangle(this, skin->getColor(EGUIDC_3_DHIGHLIGHT), rect, clip);

			y += 10;
		}
		else
		{
			rect = getRect(m_unk_C0[i], m_unk_24);

			// draw highlighted

			if (i == m_unk_BC && m_unk_C0[i].m_unk_5)
			{
				core::recti r = m_unk_24;
				r.LowerRightCorner.Y = rect.LowerRightCorner.Y;
				r.UpperLeftCorner.Y = rect.UpperLeftCorner.Y;
				r.LowerRightCorner.X -= 5;
				r.UpperLeftCorner.X += 5;
				skin->draw2DRectangle(this, skin->getColor(EGUIDC_HIGHLIGHT), r, clip);
			}

			// draw text

			EGUI_DEFAULT_COLOR c = EGUIDC_BUTTON_TEXT;

			if (i == m_unk_BC)
				c = EGUIDC_HIGHLIGHT_TEXT;

			if (!m_unk_C0[i].m_unk_5)
				c = EGUIDC_GRAY_TEXT;

			if (font)
				font->draw(m_unk_C0[i].m_unk_0.c_str(), rect,
					skin->getColor(c), false, true, clip);

			// draw submenu symbol
			if (m_unk_C0[i].m_cguiContextMenu && sprites)
			{
				core::recti r = rect;
				r.UpperLeftCorner.X = r.LowerRightCorner.X - 15;

				sprites->draw2DSprite(skin->getIcon(EGUIDI_CURSOR_RIGHT),
					r.getCenter(), clip, skin->getColor(c),
					(i == m_unk_BC) ? m_unk_D4 : 0,
					(i == m_unk_BC) ? os::Timer::getTime() : 0,
					(i == m_unk_BC), true);
			}

			// draw checked symbol
			if (m_unk_C0[i].m_checked && sprites)
			{
				core::recti r = rect;
				r.LowerRightCorner.X = r.UpperLeftCorner.X - 15;
				r.UpperLeftCorner.X = r.LowerRightCorner.X + 15;
				sprites->draw2DSprite(skin->getIcon(EGUIDI_CHECK_BOX_CHECKED),
					r.getCenter(), clip, skin->getColor(c),
					(i == m_unk_BC) ? m_unk_D4 : 0,
					(i == m_unk_BC) ? os::Timer::getTime() : 0,
					(i == m_unk_BC), true);
			}
		}
	}

	IGUIElement::draw();
}

void CGUIContextMenu::setVisible(bool visible)
{
	m_unk_BC = -1;
	m_unk_D4 = os::Timer::getTime();
	for (unsigned int j=0; j<m_unk_C0.size(); ++j)
		if (m_unk_C0[j].m_cguiContextMenu)
			m_unk_C0[j].m_cguiContextMenu->setVisible(false);

	IGUIElement::setVisible(visible);
}

bool CGUIContextMenu::highlight(const glitch::core::position2d<int> &p, bool canOpenSubMenu)
{
	// get number of open submenu
	int openmenu = -1;
	int i;
	for (i=0; i<(int)m_unk_C0.size(); ++i)
		if (m_unk_C0[i].m_cguiContextMenu && m_unk_C0[i].m_cguiContextMenu->isVisible())
		{
			openmenu = i;
			break;
		}

	// delegate highlight operation to submenu
	if (openmenu != -1)
	{
		if (m_unk_C0[openmenu].m_cguiContextMenu->highlight(p, canOpenSubMenu))
		{
			m_unk_BC = openmenu;
			m_unk_D4 = os::Timer::getTime();
			return true;
		}
	}

	// highlight myself
	for (i=0; i<(int)m_unk_C0.size(); ++i)
	{
		const core::rect<int> area = getHRect(m_unk_C0[i], m_unk_24);
		if (area.UpperLeftCorner.X > p.X || area.UpperLeftCorner.Y > p.Y || area.LowerRightCorner.X < p.X || area.LowerRightCorner.Y < p.Y)
			continue;
		{
			m_unk_BC = i;
			m_unk_D4 = os::Timer::getTime();

			// make submenus visible/invisible
				for (int j=0; j<(int)m_unk_C0.size(); ++j)
					if (m_unk_C0[j].m_cguiContextMenu)
					{
						if ( j == i && canOpenSubMenu )
							m_unk_C0[j].m_cguiContextMenu->setVisible(true);
						else if ( j != i )
							m_unk_C0[j].m_cguiContextMenu->setVisible(false);
					}
			return true;
		}
	}

	m_unk_BC = openmenu;
	return false;
}

void CGUIContextMenu::setSubMenu(unsigned int index, glitch::gui::CGUIContextMenu *menu)
{
	if (index >= m_unk_C0.size())
		return;

	if (m_unk_C0[index].m_cguiContextMenu)
		m_unk_C0[index].m_cguiContextMenu->drop();

	m_unk_C0[index].m_cguiContextMenu = menu;
	menu->setVisible(false);

	if (m_unk_C0[index].m_cguiContextMenu)
	{
		menu->grab();
		menu->m_unk_DC = false;
		if ( m_cguiEnvironment->getFocus() == menu )
		{
			m_cguiEnvironment->setFocus( this );
		}
	}

	recalculateSize();
}

const wchar_t *CGUIContextMenu::getItemText(unsigned int idx) const
{
	if (idx >= m_unk_C0.size())
		return 0;

	return m_unk_C0[idx].m_unk_0.c_str();
}

glitch::core::recti CGUIContextMenu::getHRect(const glitch::gui::CGUIContextMenu::SItem &i, const glitch::core::recti &absolute) const
{
	core::recti r = absolute;
	r.UpperLeftCorner.Y += i.m_unk_10;
	r.LowerRightCorner.Y = r.UpperLeftCorner.Y + i.m_unk_8.Height;
	return r;
}

glitch::core::recti CGUIContextMenu::getRect(const glitch::gui::CGUIContextMenu::SItem &i, const glitch::core::recti &absolute) const
{
	core::recti r = absolute;
	r.UpperLeftCorner.Y += i.m_unk_10;
	r.LowerRightCorner.Y = r.UpperLeftCorner.Y + i.m_unk_8.Height;
	r.UpperLeftCorner.X += 20;
	return r;
}

bool CGUIContextMenu::isItemEnabled(unsigned int idx) const
{
	if (idx >= m_unk_C0.size())
	{
				return false;
	}

		return m_unk_C0[idx].m_unk_5;
}

bool CGUIContextMenu::isItemChecked(unsigned int idx) const
{
	if (idx >= m_unk_C0.size())
	{
				return false;
	}

		return m_unk_C0[idx].m_checked;
}

void CGUIContextMenu::setItemEnabled(unsigned int idx, bool enabled)
{
	if (idx >= m_unk_C0.size())
		return;

	m_unk_C0[idx].m_unk_5 = enabled;
}

void CGUIContextMenu::setItemChecked(unsigned int idx, bool checked)
{
	if (idx >= m_unk_C0.size())
		return;

	m_unk_C0[idx].m_checked = checked;
}

unsigned int CGUIContextMenu::sendClick(const glitch::core::position2d<int> &p)
{
	unsigned int t = 0;

	// get number of open submenu
	int openmenu = -1;
	int j;
	for (j=0; j<(int)m_unk_C0.size(); ++j)
		if (m_unk_C0[j].m_cguiContextMenu && m_unk_C0[j].m_cguiContextMenu->isVisible())
		{
			openmenu = j;
			break;
		}

	// delegate click operation to submenu
	if (openmenu != -1)
	{
		t = m_unk_C0[j].m_cguiContextMenu->sendClick(p);
		if (t != 0)
			return t; // clicked something
	}

	// check click on myself
	if (isPointInside(p) &&
		(unsigned int)m_unk_BC < m_unk_C0.size())
	{
		if (!m_unk_C0[m_unk_BC].m_unk_5 ||
			m_unk_C0[m_unk_BC].m_unk_4 ||
			m_unk_C0[m_unk_BC].m_cguiContextMenu)
			return 2;

		SEvent event;
		event.m_unk_0 = EET_GUI_EVENT;
		event.m_iguiElement = this;
		event.m_cguiModalScreen = 0;
		event.m_unk_10 = EGET_MENU_ITEM_SELECTED;
		if (IGUIElement::m_iguiElement)
			IGUIElement::m_iguiElement->onEvent(event);
		else
		if (m_iguiElement)
			m_iguiElement->onEvent(event);

		return 1;
	}

	return 0;
}

unsigned int CGUIContextMenu::getItemCount() const
{
	return m_unk_C0.size();
}

glitch::gui::IGUIContextMenu *CGUIContextMenu::getSubMenu(unsigned int idx) const
{
	if (idx >= m_unk_C0.size())
		return 0;

	return m_unk_C0[idx].m_cguiContextMenu;
}

int CGUIContextMenu::getItemCommandId(unsigned int idx) const
{
	if (idx >= m_unk_C0.size())
		return -1;

	return m_unk_C0[idx].m_unk_18;
}

void CGUIContextMenu::setItemCommandId(unsigned int idx, int id)
{
	if (idx >= m_unk_C0.size())
		return;

	m_unk_C0[idx].m_unk_18 = id;
}

bool CGUIContextMenu::hasOpenSubMenu() const
{
	for (unsigned int i=0; i<m_unk_C0.size(); ++i)
		if (m_unk_C0[i].m_cguiContextMenu && m_unk_C0[i].m_cguiContextMenu->isVisible())
			return true;

	return false;
}

void CGUIContextMenu::closeAllSubMenus()
{
	for (unsigned int i=0; i<m_unk_C0.size(); ++i)
		if (m_unk_C0[i].m_cguiContextMenu)
			m_unk_C0[i].m_cguiContextMenu->setVisible(false);

	//HighLighted = -1;
}

void CGUIContextMenu::setEventParent(glitch::gui::IGUIElement *parent)
{
	m_iguiElement = parent;

	for (unsigned int i=0; i<m_unk_C0.size(); ++i)
		if (m_unk_C0[i].m_cguiContextMenu)
			m_unk_C0[i].m_cguiContextMenu->setEventParent(parent);
}

int CGUIContextMenu::getSelectedItem() const
{
	return m_unk_BC;
}

CGUIContextMenu::CGUIContextMenu(glitch::gui::IGUIEnvironment *environment, glitch::gui::IGUIElement *parent, int id, glitch::core::recti rectangle, bool getFocus, bool allowFocus)
: IGUIContextMenu(environment, parent, id, rectangle), m_unk_BC(-1),
		m_unk_D4(0), m_iguiElement(0), m_unk_DC(allowFocus), m_referenceCounted(0)
{

	m_position.X = rectangle.UpperLeftCorner.X;
	m_position.Y = rectangle.UpperLeftCorner.Y;
	recalculateSize();

	if (getFocus)
		m_cguiEnvironment->setFocus(this);

	setNotClipped(true);
}

void CGUIContextMenu::recalculateSize()
{
	IGUISkin* skin = m_cguiEnvironment->getSkin();
	IGUIFont* font = skin->getFont(EGDF_MENU);

	if (!font)
		return;

	core::recti rect;
	rect.UpperLeftCorner.X = m_unk_14.UpperLeftCorner.X;
	rect.UpperLeftCorner.Y = m_unk_14.UpperLeftCorner.Y;
	int width = 100;
	int height = 3;

	unsigned int i;
	for (i=0; i<m_unk_C0.size(); ++i)
	{
		if (m_unk_C0[i].m_unk_4)
		{
			m_unk_C0[i].m_unk_8.Width = 100;
			m_unk_C0[i].m_unk_8.Height = 10;
		}
		else
		{
			m_unk_C0[i].m_unk_8 = font->getDimension(m_unk_C0[i].m_unk_0.c_str());
			m_unk_C0[i].m_unk_8.Width += 40;

			if (m_unk_C0[i].m_unk_8.Width > width)
				width = m_unk_C0[i].m_unk_8.Width;
		}

		m_unk_C0[i].m_unk_10 = height;
		height += m_unk_C0[i].m_unk_8.Height;
	}

	height += 5;

	if (height < 10)
		height = 10;

	rect.LowerRightCorner.X = m_unk_14.UpperLeftCorner.X + width;
	rect.LowerRightCorner.Y = m_unk_14.UpperLeftCorner.Y + height;

	setRelativePosition(rect);

	// recalculate submenus
	for (i=0; i<m_unk_C0.size(); ++i)
	{
		if (m_unk_C0[i].m_cguiContextMenu)
		{
			// move submenu
			const int w = m_unk_C0[i].m_cguiContextMenu->getAbsolutePosition().getWidth();
			const int h = m_unk_C0[i].m_cguiContextMenu->getAbsolutePosition().getHeight();

			m_unk_C0[i].m_cguiContextMenu->setRelativePosition(
				core::recti(width-5, m_unk_C0[i].m_unk_10,
					width+w-5, m_unk_C0[i].m_unk_10+h));
		}
	}
}

void CGUIContextMenu::addSeparator()
{
	addItem(0, -1, true, false, false);
}

}}
