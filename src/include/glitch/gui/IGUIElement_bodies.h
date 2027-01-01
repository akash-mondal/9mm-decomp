#pragma once
// Copyright (C) 2002-2008 Nikolaus Gebhardt
// This file is part of the "Irrlicht Engine", version 1.5. It is altered: changed as in the engine of the game.
// For conditions of distribution and use, see copyright notice in irrlicht.h

// the inline functions of IGUIElement.h
#include "glitch/gui/IGUIElement.h"
#include "glitch/io/IAttributes.h"
#include "glitch/io/SAttributeReadWriteOptions.h"
#include "glitch/SEvent.h"
#include "glitch/irrEnums.h"
#include "glitch/irrNames.h"
#include "glitch/irrString.h"

namespace glitch { namespace gui {

typedef std::list<IGUIElement *, core::SAllocator<IGUIElement *> > ElementList;

HEADER_INLINE IGUIElement::IGUIElement(EGUI_ELEMENT_TYPE type, IGUIEnvironment* environment, IGUIElement* parent,
	int id, core::rect<int> rectangle)
	: m_children(), m_name(), m_iguiElement(0), m_unk_14(rectangle), m_unk_24(rectangle),
	m_unk_34(rectangle), m_rect(rectangle),
	m_maxSize(0,0), m_unk_7C(1,1), m_visible(true), m_enabled(true),
	m_isSubElement(false), m_noClip(false), m_ignoreAllClipping(false), m_id(id), m_tabStop(false), m_tabOrder(-1), m_tabGroup(false),
	m_leftAlign(EGUIA_UPPER_LEFT), m_rightAlign(EGUIA_UPPER_LEFT), m_topAlign(EGUIA_UPPER_LEFT), m_bottomAlign(EGUIA_UPPER_LEFT),
	m_cguiEnvironment(environment), m_unk_B8(type)
{
	// if we were given a parent to attach to
	if (parent)
		parent->addChild(this);

	// if we succeeded in becoming a child
	if (m_iguiElement)
	{
		m_unk_54 = m_iguiElement->getAbsolutePosition();
		m_unk_24 += core::position2d<int>(m_unk_54.UpperLeftCorner.X, m_unk_54.UpperLeftCorner.Y);
		m_unk_34 = m_unk_24;
		m_unk_34.clipAgainst(m_iguiElement->m_unk_34);
	}
}

HEADER_INLINE IGUIElement::~IGUIElement()
{
	removeAllChildren();
}

HEADER_INLINE void IGUIElement::setRelativePosition(const core::rect<int>& r)
{
	if (m_iguiElement)
	{
		const core::rect<int>& r2 = m_iguiElement->getAbsolutePosition();

		core::dimension2d<float> d((float)(r2.getSize().Width), (float)(r2.getSize().Height));

		if (m_leftAlign   == EGUIA_SCALE)
			m_unk_64.UpperLeftCorner.X = (float)r.UpperLeftCorner.X / d.Width;
		if (m_rightAlign  == EGUIA_SCALE)
			m_unk_64.LowerRightCorner.X = (float)r.LowerRightCorner.X / d.Width;
		if (m_topAlign    == EGUIA_SCALE)
			m_unk_64.UpperLeftCorner.Y = (float)r.UpperLeftCorner.Y / d.Height;
		if (m_bottomAlign == EGUIA_SCALE)
			m_unk_64.LowerRightCorner.Y = (float)r.LowerRightCorner.Y / d.Height;
	}

	m_rect = r;
	updateAbsolutePosition();
}

HEADER_INLINE void IGUIElement::setAlignment(EGUI_ALIGNMENT left, EGUI_ALIGNMENT right, EGUI_ALIGNMENT top, EGUI_ALIGNMENT bottom)
{
	m_leftAlign = left;
	m_rightAlign = right;
	m_topAlign = top;
	m_bottomAlign = bottom;

	if (m_iguiElement)
	{
		core::rect<int> r(m_iguiElement->getAbsolutePosition());

		core::dimension2d<float> d((float)r.getSize().Width, (float)r.getSize().Height);

		if (m_leftAlign   == EGUIA_SCALE)
			m_unk_64.UpperLeftCorner.X = (float)m_rect.UpperLeftCorner.X / d.Width;
		if (m_rightAlign  == EGUIA_SCALE)
			m_unk_64.LowerRightCorner.X = (float)m_rect.LowerRightCorner.X / d.Width;
		if (m_topAlign    == EGUIA_SCALE)
			m_unk_64.UpperLeftCorner.Y = (float)m_rect.UpperLeftCorner.Y / d.Height;
		if (m_bottomAlign == EGUIA_SCALE)
			m_unk_64.LowerRightCorner.Y = (float)m_rect.LowerRightCorner.Y / d.Height;
	}
}

HEADER_INLINE void IGUIElement::updateAbsolutePosition()
{
	core::rect<int> parentAbsolute(0,0,0,0);
	core::rect<int> parentAbsoluteClip;
	int diffx, diffy;
	float fw=0.f, fh=0.f;

	if (m_iguiElement)
	{
		parentAbsolute = m_iguiElement->m_unk_24;

		if (m_noClip)
		{
			IGUIElement* p=this;
			while (p && p->m_iguiElement)
				p = p->m_iguiElement;
			parentAbsoluteClip = p->m_unk_34;
		}
		else
			parentAbsoluteClip = m_iguiElement->m_unk_34;
	}

	diffx = parentAbsolute.getWidth() - m_unk_54.getWidth();
	diffy = parentAbsolute.getHeight() - m_unk_54.getHeight();

	if (m_leftAlign == EGUIA_SCALE || m_rightAlign == EGUIA_SCALE)
		fw = (float)parentAbsolute.getWidth();

	if (m_topAlign == EGUIA_SCALE || m_bottomAlign == EGUIA_SCALE)
		fh = (float)parentAbsolute.getHeight();

	switch (m_leftAlign)
	{
		case EGUIA_UPPER_LEFT:
			break;
		case EGUIA_LOWER_RIGHT:
			m_rect.UpperLeftCorner.X += diffx;
			break;
		case EGUIA_CENTER:
			m_rect.UpperLeftCorner.X += diffx/2;
			break;
		case EGUIA_SCALE:
			m_rect.UpperLeftCorner.X = (int)(m_unk_64.UpperLeftCorner.X * fw);
			break;
	}

	switch (m_rightAlign)
	{
		case EGUIA_UPPER_LEFT:
			break;
		case EGUIA_LOWER_RIGHT:
			m_rect.LowerRightCorner.X += diffx;
			break;
		case EGUIA_CENTER:
			m_rect.LowerRightCorner.X += diffx/2;
			break;
		case EGUIA_SCALE:
			m_rect.LowerRightCorner.X = (int)(m_unk_64.LowerRightCorner.X * fw);
			break;
	}

	switch (m_topAlign)
	{
		case EGUIA_UPPER_LEFT:
			break;
		case EGUIA_LOWER_RIGHT:
			m_rect.UpperLeftCorner.Y += diffy;
			break;
		case EGUIA_CENTER:
			m_rect.UpperLeftCorner.Y += diffy/2;
			break;
		case EGUIA_SCALE:
			m_rect.UpperLeftCorner.Y = (int)(m_unk_64.UpperLeftCorner.Y * fh);
			break;
	}

	switch (m_bottomAlign)
	{
		case EGUIA_UPPER_LEFT:
			break;
		case EGUIA_LOWER_RIGHT:
			m_rect.LowerRightCorner.Y += diffy;
			break;
		case EGUIA_CENTER:
			m_rect.LowerRightCorner.Y += diffy/2;
			break;
		case EGUIA_SCALE:
			m_rect.LowerRightCorner.Y = (int)(m_unk_64.LowerRightCorner.Y * fh);
			break;
	}

	m_unk_14 = m_rect;

	const int w = m_unk_14.getWidth();
	const int h = m_unk_14.getHeight();

	// make sure the desired rectangle is allowed
	if (w < m_unk_7C.Width)
		m_unk_14.LowerRightCorner.X = m_unk_14.UpperLeftCorner.X + m_unk_7C.Width;
	if (h < m_unk_7C.Height)
		m_unk_14.LowerRightCorner.Y = m_unk_14.UpperLeftCorner.Y + m_unk_7C.Height;
	if (m_maxSize.Width && w > m_maxSize.Width)
		m_unk_14.LowerRightCorner.X = m_unk_14.UpperLeftCorner.X + m_maxSize.Width;
	if (m_maxSize.Height && h > m_maxSize.Height)
		m_unk_14.LowerRightCorner.Y = m_unk_14.UpperLeftCorner.Y + m_maxSize.Height;

	m_unk_14.repair();

	m_unk_24 = m_unk_14 + core::position2d<int>(parentAbsolute.UpperLeftCorner.X, parentAbsolute.UpperLeftCorner.Y);

	if (!m_iguiElement)
		parentAbsoluteClip = m_unk_24;

	m_unk_34 = m_unk_24;
	if (!m_ignoreAllClipping)
		m_unk_34.clipAgainst(parentAbsoluteClip);

	m_unk_54 = parentAbsolute;

	// update all children
	ElementList::iterator it = m_children.begin();
	for (; it != m_children.end(); ++it)
	{
		(*it)->updateAbsolutePosition();
	}
}

HEADER_INLINE IGUIElement* IGUIElement::getElementFromPoint(const core::position2d<int>& point)
{
	IGUIElement* target = 0;

	// we have to search from back to front, because later children
	// might be drawn over the top of earlier ones.

	ElementList::reverse_iterator it = m_children.rbegin();

	if (m_visible)
		while(it != m_children.rend())
		{
			target = (*it)->getElementFromPoint(point);
			if (target)
				return target;

			++it;
		}

	if (m_visible && isPointInside(point))
		target = this;

	return target;
}

HEADER_INLINE bool IGUIElement::isPointInside(const core::position2d<int>& point) const
{
	return m_unk_34.isPointInside(point);
}

HEADER_INLINE void IGUIElement::addChild(IGUIElement* child)
{
	if (child)
	{
		child->grab();
		child->remove(); // remove from old parent
		child->m_unk_54 = getAbsolutePosition();
		child->m_iguiElement = this;
		m_children.push_back(child);
	}
}

HEADER_INLINE void IGUIElement::removeChild(IGUIElement* child)
{
	ElementList::iterator it = m_children.begin();
	for (; it != m_children.end(); ++it)
		if ((*it) == child)
		{
			(*it)->m_iguiElement = 0;
			(*it)->drop();
			m_children.erase(it);
			return;
		}
}

// Lets the children go; the list itself keeps its entries.
HEADER_INLINE void IGUIElement::removeAllChildren()
{
	for (std::list<IGUIElement *, core::SAllocator<IGUIElement *> >::iterator it = m_children.begin(); it != m_children.end(); ++it)
	{
		(*it)->m_iguiElement = 0;
		(*it)->drop();
	}
}

HEADER_INLINE void IGUIElement::remove()
{
	if (m_iguiElement)
		m_iguiElement->removeChild(this);
}

HEADER_INLINE void IGUIElement::draw()
{
	if (!m_visible)
		return;

	ElementList::iterator it = m_children.begin();
	for (; it != m_children.end(); ++it)
		(*it)->draw();
}

HEADER_INLINE void IGUIElement::OnPostRender(unsigned int timeMs)
{
	if (!m_visible)
		return;

	ElementList::iterator it = m_children.begin();
	for (; it != m_children.end(); ++it)
		(*it)->OnPostRender( timeMs );
}

HEADER_INLINE void IGUIElement::move(core::position2d<int> absoluteMovement)
{
	setRelativePosition(m_rect + absoluteMovement);
}

HEADER_INLINE bool IGUIElement::isVisible() const
{
	
	return m_visible;
}

HEADER_INLINE void IGUIElement::setVisible(bool visible)
{
	m_visible = visible;
}

HEADER_INLINE bool IGUIElement::isSubElement() const
{
	
	return m_isSubElement;
}

HEADER_INLINE void IGUIElement::setSubElement(bool subElement)
{
	m_isSubElement = subElement;
}

HEADER_INLINE void IGUIElement::setTabOrder(int index)
{
	// negative = autonumber
	if (index < 0)
	{
		m_tabOrder = 0;
		IGUIElement *el = getTabGroup();
		while (m_tabGroup && el && el->m_iguiElement)
			el = el->m_iguiElement;

		IGUIElement *first=0, *closest=0;
		if (el)
		{
			// find the highest element number
			el->getNextElement(-1, true, m_tabGroup, first, closest, true);
			if (first)
			{
				m_tabOrder = first->getTabOrder() + 1;
			}
		}

	}
	else
		m_tabOrder = index;
}

HEADER_INLINE bool IGUIElement::isEnabled() const
{
	
	return m_enabled;
}

HEADER_INLINE void IGUIElement::setEnabled(bool enabled)
{
	m_enabled = enabled;
}

HEADER_INLINE const wchar_t* IGUIElement::getText() const
{
	return m_text.c_str();
}

HEADER_INLINE void IGUIElement::setToolTipText(const wchar_t* text)
{
	m_toolTipText = text;
}

HEADER_INLINE const core::stringw& IGUIElement::getToolTipText() const
{
	return m_toolTipText;
}

HEADER_INLINE int IGUIElement::getID() const
{
	return m_id;
}

HEADER_INLINE void IGUIElement::setID(int id)
{
	m_id = id;
}

HEADER_INLINE bool IGUIElement::bringToFront(IGUIElement* element)
{
	ElementList::iterator it = m_children.begin();
	for (; it != m_children.end(); ++it)
	{
		if (element == (*it))
		{
			m_children.erase(it);
			m_children.push_back(element);
			return true;
		}
	}

	
	return false;
}

HEADER_INLINE const std::list<IGUIElement *, core::SAllocator<IGUIElement *> > & IGUIElement::getChildren() const
{
	return m_children;
}

HEADER_INLINE IGUIElement* IGUIElement::getElementFromId(int id, bool searchchildren) const
{
	IGUIElement* e = 0;

	ElementList::const_iterator it = m_children.begin();
	for (; it != m_children.end(); ++it)
	{
		if ((*it)->getID() == id)
			return (*it);

		if (searchchildren)
			e = (*it)->getElementFromId(id, true);

		if (e)
			return e;
	}

	return e;
}

HEADER_INLINE bool IGUIElement::getNextElement(int startOrder, bool reverse, bool group,
	IGUIElement*& first, IGUIElement*& closest, bool includeInvisible) const
{
	// we'll stop searching if we find this number
	int wanted = startOrder + ( reverse ? -1 : 1 );
	if (wanted==-2)
		wanted = 1073741824; // maximum int

	ElementList::const_iterator it = m_children.begin();

	int closestOrder, currentOrder;

	while(it != m_children.end())
	{
		// ignore invisible elements and their children
		if ( ( (*it)->isVisible() || includeInvisible ) &&
			(group == true || (*it)->isTabGroup() == false) )
		{
			// only check tab stops and those with the same group status
			if ((*it)->isTabStop() && ((*it)->isTabGroup() == group))
			{
				currentOrder = (*it)->getTabOrder();

				// is this what we're looking for?
				if (currentOrder == wanted)
				{
					closest = *it;
					return true;
				}

				// is it closer than the current closest?
				if (closest)
				{
					closestOrder = closest->getTabOrder();
					if ( ( reverse && currentOrder > closestOrder && currentOrder < startOrder)
						||(!reverse && currentOrder < closestOrder && currentOrder > startOrder))
					{
						closest = *it;
					}
				}
				else
				if ( (reverse && currentOrder < startOrder) || (!reverse && currentOrder > startOrder) )
				{
					closest = *it;
				}

				// is it before the current first?
				if (first)
				{
					closestOrder = first->getTabOrder();

					if ( (reverse && closestOrder < currentOrder) || (!reverse && closestOrder > currentOrder) )
					{
						first = *it;
					}
				}
				else
				{
					first = *it;
				}
			}
			// search within children
			if ((*it)->getNextElement(startOrder, reverse, group, first, closest))
			{
				
				return true;
			}
		}
		++it;
	}
	
	return false;
}

HEADER_INLINE const char* IGUIElement::getTypeName() const
{
	return GUIElementTypeNames[m_unk_B8];
}

HEADER_INLINE void IGUIElement::serializeAttributes(io::IAttributes* out, glitch::io::SAttributeReadWriteOptions *options) const
{
	out->addInt("Id", m_id );
	out->addString("Name", getName());
	out->addString("Caption", getText());
	out->addRect("Rect", m_rect);
	out->addPosition2d("MinSize", core::position2d<int>(m_unk_7C.Width, m_unk_7C.Height));
	out->addPosition2d("MaxSize", core::position2d<int>(m_maxSize.Width, m_maxSize.Height));
	out->addBool("NoClip", m_noClip);
	out->addBool("IgnoreAllClipping", m_ignoreAllClipping);
	out->addEnum("LeftAlign", static_cast<int>(m_leftAlign), GUIAlignmentNames);
	out->addEnum("RightAlign", static_cast<int>(m_rightAlign), GUIAlignmentNames);
	out->addEnum("TopAlign", static_cast<int>(m_topAlign), GUIAlignmentNames);
	out->addEnum("BottomAlign", static_cast<int>(m_bottomAlign), GUIAlignmentNames);
	out->addBool("Visible", m_visible);
	out->addBool("Enabled", m_enabled);
	out->addBool("TabStop", m_tabStop);
	out->addBool("TabGroup", m_tabGroup);
	out->addInt("TabOrder", m_tabOrder);
}

HEADER_INLINE void IGUIElement::deserializeAttributes(io::IAttributes* in, glitch::io::SAttributeReadWriteOptions *options)
{
	setID(in->getInt("Id"));
	setName(in->getString("Name").c_str());
	setText(in->getStringW("Caption").c_str());
	setVisible(in->getBool("Visible"));
	setEnabled(in->getBool("Enabled"));
	m_tabStop = in->getBool("TabStop");
	m_tabGroup = in->getBool("TabGroup");
	m_tabOrder = in->getInt("TabOrder");

	core::position2d<int> p = in->getPosition2d("MaxSize");
	setMaxSize(core::dimension2d<int>(p.X,p.Y));

	p = in->getPosition2d("MinSize");
	setMinSize(core::dimension2d<int>(p.X,p.Y));

	setNotClipped(in->getBool("NoClip"));
	m_ignoreAllClipping = in->getBool("IgnoreAllClipping");
	setAlignment(static_cast<EGUI_ALIGNMENT>(in->getEnum("LeftAlign", GUIAlignmentNames)),
		static_cast<EGUI_ALIGNMENT>(in->getEnum("RightAlign", GUIAlignmentNames)),
		static_cast<EGUI_ALIGNMENT>(in->getEnum("TopAlign", GUIAlignmentNames)),
		static_cast<EGUI_ALIGNMENT>(in->getEnum("BottomAlign", GUIAlignmentNames)));

	setRelativePosition(in->getRect("Rect"));
}

HEADER_INLINE char *IGUIElement::getName() const
{
	return const_cast<char *>(m_name.c_str());
}

HEADER_INLINE void IGUIElement::setName(const char *name)
{
	m_name = name;
}

}}
