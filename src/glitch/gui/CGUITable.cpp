// Copyright (C) 2002-2008 Nikolaus Gebhardt
// This file is part of the "Irrlicht Engine", version 1.5. It is altered: changed as in the engine of the game.
// For conditions of distribution and use, see copyright notice in irrlicht.h

#include "glitch/gui/CGUITable.h"
#include "glitch/video/C2DDriver.h"
#include "glitch/io/IAttributes.h"
#include "glitch/gui/IGUIElement.h"
#include "glitch/gui/IGUIEnvironment.h"
#include "glitch/gui/IGUIFont.h"
#include "glitch/gui/IGUIScrollBar.h"
#include "glitch/gui/IGUISkin.h"
#include "glitch/gui/IGUITable.h"
#include "glitch/video/IVideoDriver.h"
#include "glitch/io/SAttributeReadWriteOptions.h"
#include "glitch/video/SColor.h"
#include "glitch/SEvent.h"
#include "glitch/irrEnums.h"
#include "glitch/irrNames.h"
#include "glitch/irrString.h"

namespace glitch { namespace core {
glitch::core::stringw stringc2stringw(const glitch::core::stringc &);
glitch::core::stringw stringc2stringw(const char *);
}}

namespace glitch { namespace gui {

// inline in the headers of the original
HEADER_INLINE IGUITable::IGUITable(IGUIEnvironment *environment, IGUIElement *parent, int id, core::recti rectangle)
	: IGUIElement(EGUIET_TABLE, environment, parent, id, rectangle)
{
}

HEADER_INLINE IGUITable::~IGUITable()
{
}

#define ARROW_PAD 15

CGUITable::~CGUITable()
{
	if (m_unk_D8)
		m_unk_D8->drop();
	if ( m_unk_DC )
		m_unk_DC->drop();

	if (m_referenceCounted)
		m_referenceCounted->drop();
}

void CGUITable::addRow(unsigned int rowIndex)
{
	if ( rowIndex > m_unk_C8.size() )
		return;

	Row row;

	if ( rowIndex == m_unk_C8.size() )
		m_unk_C8.push_back(row);
	else
		m_unk_C8.insert(m_unk_C8.begin() + rowIndex, row);

	for ( unsigned int i = 0 ; i < m_unk_BC.size() ; ++i )
	{
		Cell cell;
		m_unk_C8[rowIndex].Items.push_back(cell);
	}

	recalculateHeights();
}

void CGUITable::clearRows()
{
	m_unk_C8.clear();

	if (m_unk_D8)
		m_unk_D8->setPos(0);

	recalculateHeights();
}

void CGUITable::swapRows(unsigned int rowIndexA, unsigned int rowIndexB)
{
	if ( rowIndexA >= m_unk_C8.size() )
		return;

	if ( rowIndexB >= m_unk_C8.size() )
		return;

	Row swap = m_unk_C8[rowIndexA];
	m_unk_C8[rowIndexA] = m_unk_C8[rowIndexB];
	m_unk_C8[rowIndexB] = swap;

	if ( m_selected == int(rowIndexA) )
		m_selected = rowIndexB;
	else if( m_selected == int(rowIndexB) )
		m_selected = rowIndexA;

}

void CGUITable::orderRows(int columnIndex, glitch::gui::EGUI_ORDERING_MODE mode)
{
	Row swap;

	if ( columnIndex == -1 )
		columnIndex = getActiveColumn();
	if ( columnIndex < 0 )
		return;

	if ( mode == EGUIOM_DESCENDING )
	{
		for ( int i = 0 ; i < int(m_unk_C8.size()) - 1 ; ++i )
		{
			for ( int j = 0 ; j < int(m_unk_C8.size()) - i - 1 ; ++j )
			{
				if ( m_unk_C8[j+1].Items[columnIndex].m_unk_0 < m_unk_C8[j].Items[columnIndex].m_unk_0 )
				{
					swap = m_unk_C8[j];
					m_unk_C8[j] = m_unk_C8[j+1];
					m_unk_C8[j+1] = swap;

					if ( m_selected == j )
						m_selected = j+1;
					else if( m_selected == j+1 )
						m_selected = j;
				}
			}
		}
	}
	else if ( mode == static_cast<EGUI_ORDERING_MODE>(2) )
	{
		for ( int i = 0 ; i < int(m_unk_C8.size()) - 1 ; ++i )
		{
			for ( int j = 0 ; j < int(m_unk_C8.size()) - i - 1 ; ++j )
			{
				if ( m_unk_C8[j].Items[columnIndex].m_unk_0 < m_unk_C8[j+1].Items[columnIndex].m_unk_0)
				{
					swap = m_unk_C8[j];
					m_unk_C8[j] = m_unk_C8[j+1];
					m_unk_C8[j+1] = swap;

					if ( m_selected == j )
						m_selected = j+1;
					else if( m_selected == j+1 )
						m_selected = j;
				}
			}
		}
	}
}

void CGUITable::removeRow(unsigned int rowIndex)
{
	if ( rowIndex > m_unk_C8.size() )
		return;

	m_unk_C8.erase(m_unk_C8.begin() +  rowIndex );

	if ( !(m_selected < int(m_unk_C8.size())) )
		m_selected = m_unk_C8.size() - 1;

	recalculateHeights();
}

void CGUITable::clear()
{
	m_unk_C8.clear();
	m_unk_BC.clear();

	if (m_unk_D8)
		m_unk_D8->setPos(0);
	if ( m_unk_DC )
		m_unk_DC->setPos(0);

	recalculateHeights();
	recalculateWidths();
}

void CGUITable::setColumnWidth(unsigned int columnIndex, unsigned int width)
{
	if ( columnIndex < m_unk_BC.size() )
	{
		const unsigned int MIN_WIDTH = m_referenceCounted->getDimension(m_unk_BC[columnIndex].m_unk_0.c_str() ).Width + (m_cellWidthPadding * 2);
		if ( width < MIN_WIDTH )
			width = MIN_WIDTH;

		m_unk_BC[columnIndex].m_unk_8 = width;

		for ( unsigned int i=0; i < m_unk_C8.size(); ++i )
		{
			breakText( m_unk_C8[i].Items[columnIndex].m_unk_0, m_unk_C8[i].Items[columnIndex].m_unk_4, m_unk_BC[columnIndex].m_unk_8 );
		}
	}
	recalculateWidths();
}

void CGUITable::setCellText(unsigned int rowIndex, unsigned int columnIndex, const wchar_t *text)
{
	if ( rowIndex < m_unk_C8.size() && columnIndex < m_unk_BC.size() )
	{
		m_unk_C8[rowIndex].Items[columnIndex].m_unk_0 = text;
		breakText( m_unk_C8[rowIndex].Items[columnIndex].m_unk_0, m_unk_C8[rowIndex].Items[columnIndex].m_unk_4, m_unk_BC[columnIndex].m_unk_8 );

		IGUISkin* skin = m_cguiEnvironment->getSkin();
		if ( skin )
			m_unk_C8[rowIndex].Items[columnIndex].m_unk_8 = skin->getColor(EGUIDC_BUTTON_TEXT);
	}
}

void CGUITable::setCellText(unsigned int rowIndex, unsigned int columnIndex, const wchar_t *text, glitch::video::SColor color)
{
	if ( rowIndex < m_unk_C8.size() && columnIndex < m_unk_BC.size() )
	{
		m_unk_C8[rowIndex].Items[columnIndex].m_unk_0 = text;
		breakText( m_unk_C8[rowIndex].Items[columnIndex].m_unk_0, m_unk_C8[rowIndex].Items[columnIndex].m_unk_4, m_unk_BC[columnIndex].m_unk_8 );
		m_unk_C8[rowIndex].Items[columnIndex].m_unk_8 = color;
	}
}

void CGUITable::breakText(const glitch::core::stringw &text, glitch::core::stringw &brokenText, unsigned int cellWidth)
{
	IGUISkin* skin = m_cguiEnvironment->getSkin();

	if (!skin)
		return;

	if (!m_referenceCounted)
		return;

	IGUIFont* font = skin->getFont();
	if (!font)
		return;

	core::stringw line, lineDots;
	wchar_t c[2];
	c[1] = L'\0';

	const unsigned int maxLength = cellWidth - (m_cellWidthPadding * 2);
	const int maxLengthDots = cellWidth - (m_cellWidthPadding * 2) - font->getDimension(L"...").Width;
	const unsigned int size = text.size();
	unsigned int pos = 0;

	unsigned int i;

	for (i=0; i<size; ++i)
	{
		c[0] = text[i];

		if (c[0] == L'\n')
			break;

		pos += font->getDimension(c).Width;
		if ( pos > maxLength )
			break;

		if ( font->getDimension( (line + c).c_str() ).Width > maxLengthDots )
			lineDots = line;

		line += c[0];
	}

	if ( i < size )
		brokenText = lineDots + L"...";
	else
		brokenText = line;
}

void CGUITable::serializeAttributes(glitch::io::IAttributes *out, glitch::io::SAttributeReadWriteOptions *options) const
{
	IGUITable::serializeAttributes(out, options);

	out->addInt("ColumnCount", m_unk_BC.size());
	unsigned int i;
	for (i=0;i<m_unk_BC.size(); ++i)
	{
		core::stringc label;

		label = "Column"; label += i; label += "name";
		out->addString(label.c_str(), m_unk_BC[i].m_unk_0.c_str() );
		label = "Column"; label += i; label += "color";
		out->addColor(label.c_str(), m_unk_BC[i].m_unk_4 );
		label = "Column"; label += i; label += "width";
		out->addInt(label.c_str(), m_unk_BC[i].m_unk_8 );
		label = "Column"; label += i; label += "OrderingMode";
		out->addEnum(label.c_str(), static_cast<int>(m_unk_BC[i].m_unk_C), GUIColumnOrderingNames);
	}

	out->addInt("RowCount", m_unk_C8.size());
	for (i=0;i<m_unk_C8.size(); ++i)
	{
		core::stringc label;

		// Height currently not used and could be recalculated anyway
		//label = "Row"; label += i; label += "height";
		//out->addInt(label.c_str(), m_unk_C8[i].Height );

		//label = "Row"; label += i; label += "ItemCount";
		//out->addInt(label.c_str(), m_unk_C8[i].Items.size());
		unsigned int c;
		for ( c=0; c < m_unk_C8[i].Items.size(); ++c )
		{
			label = "Row"; label += i; label += "cell"; label += c; label += "text";
			out->addString(label.c_str(), m_unk_C8[i].Items[c].m_unk_0.c_str() );
			// core::stringw BrokenText;	// can be recalculated
			label = "Row"; label += i; label += "cell"; label += c; label += "color";
			out->addColor(label.c_str(), m_unk_C8[i].Items[c].m_unk_8 );
			// void *data;	// can't be serialized
		}
	}

	// int ItemHeight;	// can be calculated
	// TotalItemHeight	// calculated
	// TotalItemWidth	// calculated
	// gui::IGUIFont* Font; // font is just the current font from environment
	// gui::IGUIScrollBar* VerticalScrollBar;		// not serialized
	// gui::IGUIScrollBar* HorizontalScrollBar;		// not serialized

	out->addBool ("Clip", m_clip);
	out->addBool ("DrawBack", m_drawBack);
	out->addBool ("MoveOverSelect", m_moveOverSelect);

	// int  CurrentResizedColumn;	// runtime info - depends on user action
	out->addBool ("ResizableColumns", m_resizableColumns);

	// int Selected;	// runtime info - depends on user action
	out->addInt("CellWidthPadding", read_again(m_cellWidthPadding) );
	out->addInt("CellHeightPadding", m_cellHeightPadding );
	// int ActiveTab;	// runtime info - depends on user action
	// bool Selecting;	// runtime info - depends on user action
	out->addEnum("CurrentOrdering", static_cast<int>(m_activeColumnOrdering), GUIOrderingModeNames);
	out->addInt("DrawFlags", m_drawFlags);
}

bool CGUITable::onEvent(const glitch::SEvent &event)
{
    if (m_enabled) {
        switch (event.m_unk_0) {
        case EET_GUI_EVENT:
            switch (event.m_unk_10) {
            case gui::EGET_SCROLL_BAR_CHANGED:
                if (event.m_iguiElement == m_unk_D8 || event.m_iguiElement == m_unk_DC)
                    return true;
                break;
            case gui::EGET_ELEMENT_FOCUS_LOST:
                m_unk_E4 = -1;
                m_unk_E3 = false;
                break;
            default:
                break;
            }
            break;
        case EET_MOUSE_INPUT_EVENT: {
            core::position2d<int> p(event.m_mouseX, event.m_mouseY);
            switch (static_cast<int>(event.m_mouseEvent)) {
            case EMIE_MOUSE_WHEEL:
                m_unk_D8->setPos(m_unk_D8->getPos() + static_cast<int>(event.m_wheel) * -10);
                return true;
            case EMIE_LMOUSE_PRESSED_DOWN:
                if (m_cguiEnvironment->hasFocus(this)) {
                    if (m_unk_D8->isVisible() && m_unk_D8->getAbsolutePosition().isPointInside(p) && m_unk_D8->onEvent(event))
                        return true;
                    if (m_unk_DC->isVisible() && m_unk_DC->getAbsolutePosition().isPointInside(p) && m_unk_DC->onEvent(event))
                        return true;
                }
                if (dragColumnStart(event.m_mouseX, event.m_mouseY)) {
                    m_cguiEnvironment->setFocus(this);
                    return true;
                }
                if (selectColumnHeader(event.m_mouseX, event.m_mouseY))
                    return true;
                m_unk_E3 = true;
                m_cguiEnvironment->setFocus(this);
                return true;
            case EMIE_LMOUSE_LEFT_UP:
                m_unk_E4 = -1;
                m_unk_E3 = false;
                if (!getAbsolutePosition().isPointInside(p))
                    m_cguiEnvironment->removeFocus(this);
                if (m_cguiEnvironment->hasFocus(this)) {
                    if (m_unk_D8->isVisible() && m_unk_D8->getAbsolutePosition().isPointInside(p) && m_unk_D8->onEvent(event))
                        return true;
                    if (m_unk_DC->isVisible() && m_unk_DC->getAbsolutePosition().isPointInside(p) && m_unk_DC->onEvent(event))
                        return true;
                }
                selectNew(event.m_mouseY);
                selectColumn(event.m_mouseX, false);
                return true;
            case EMIE_MOUSE_MOVED:
                if (m_unk_E4 >= 0 && dragColumnUpdate(event.m_mouseX))
                    return true;
                if ((m_unk_E3 || m_moveOverSelect) && getAbsolutePosition().isPointInside(p)) {
                    selectNew(event.m_mouseY);
                    return true;
                }
                break;
            default:
                break;
            }
        } break;
        default:
            break;
        }
    }
    return IGUIElement::onEvent(event);
}

CGUITable::CGUITable(glitch::gui::IGUIEnvironment *environment, glitch::gui::IGUIElement *parent, int id, glitch::core::recti rectangle, bool clip, bool drawBack, bool moveOverSelect)
: IGUITable(environment, parent, id, rectangle), m_referenceCounted(0),
	m_unk_D8(0), m_unk_DC(0),
	m_clip(clip), m_drawBack(drawBack), m_moveOverSelect(moveOverSelect),
	m_unk_E3(false), m_unk_E4(-1), m_unk_E8(0), m_resizableColumns(true), m_selectableColumn(false),
	m_unk_F0(0), m_unk_F4(0), m_unk_F8(0), m_selected(-1),
	m_cellHeightPadding(2), m_cellWidthPadding(5), m_activeColumn(-1),
	m_activeColumnOrdering(EGUIOM_ASCENDING), m_drawFlags(EGTDF_ROWS | EGTDF_COLUMNS | EGTDF_ACTIVE_ROW )
{

	m_unk_D8 = m_cguiEnvironment->addScrollBar(false, core::recti(0, 0, 100, 100), this, -1);
	if (m_unk_D8)
	{
		m_unk_D8->grab();
		m_unk_D8->setNotClipped(false);
		m_unk_D8->setSubElement(true);
	}

	m_unk_DC = m_cguiEnvironment->addScrollBar(true, core::recti(0, 0, 100, 100), this, -1);
	if ( m_unk_DC )
	{
		m_unk_DC->grab();
		m_unk_DC->setNotClipped(false);
		m_unk_DC->setSubElement(true);
	}

	refreshControls();
}

void CGUITable::draw()
{
	if (!m_visible)
		return;

	glitch::video::IVideoDriver* driver = m_cguiEnvironment->getVideoDriver();

	IGUISkin* skin = m_cguiEnvironment->getSkin();
	if (!skin)
		return;

	IGUIFont* font = skin->getFont();
	if (!font)
		return;

	// CAREFUL: near identical calculations for tableRect and clientClip are also done in checkScrollbars and selectColumnHeader
	// Area of table used for drawing without scrollbars
	core::recti tableRect(m_unk_24);
	tableRect.UpperLeftCorner.X += 1;
	tableRect.UpperLeftCorner.Y += 1;
	if ( m_unk_D8 && m_unk_D8->isVisible() )
		tableRect.LowerRightCorner.X -= skin->getSize(EGUIDS_SCROLL_BAR_SIZE);
	if ( m_unk_DC && m_unk_DC->isVisible() )
		tableRect.LowerRightCorner.Y -= skin->getSize(EGUIDS_SCROLL_BAR_SIZE);

	int headerBottom = tableRect.UpperLeftCorner.Y + m_unk_F0;

	// area of for the items (without header and without scrollbars)
	core::recti clientClip(tableRect);
	clientClip.UpperLeftCorner.Y = headerBottom + 1;

	core::recti* clipRect = 0;
	if (m_clip)
		clipRect = &m_unk_34;

	// draw background for whole element
	skin->draw3DSunkenPane(this, skin->getColor(EGUIDC_3_DHIGHLIGHT), true, m_drawBack, m_unk_24, clipRect);

	// scrolledTableClient is the area where the table items would be if it could be drawn completely
	core::recti scrolledTableClient(tableRect);
	scrolledTableClient.UpperLeftCorner.Y = headerBottom + 1;
	scrolledTableClient.LowerRightCorner.Y = scrolledTableClient.UpperLeftCorner.Y + m_unk_F4;
	scrolledTableClient.LowerRightCorner.X = scrolledTableClient.UpperLeftCorner.X + m_unk_F8;
	if ( m_unk_D8 && m_unk_D8->isVisible() )
	{
		scrolledTableClient.UpperLeftCorner.Y -= m_unk_D8->getPos();
		scrolledTableClient.LowerRightCorner.Y -= m_unk_D8->getPos();
	}
	if ( m_unk_DC && m_unk_DC->isVisible() )
	{
		scrolledTableClient.UpperLeftCorner.X -= m_unk_DC->getPos();
		scrolledTableClient.LowerRightCorner.X -= m_unk_DC->getPos();
	}

	// rowRect is around the scrolled row
	core::recti rowRect(scrolledTableClient);
	rowRect.LowerRightCorner.Y = rowRect.UpperLeftCorner.Y + m_unk_F0;

	unsigned int pos;
	for ( unsigned int i = 0 ; i < m_unk_C8.size() ; ++i )
	{
		if (m_unk_24.UpperLeftCorner.Y <= rowRect.LowerRightCorner.Y &&
			rowRect.UpperLeftCorner.Y <= m_unk_24.LowerRightCorner.Y)
		{
			// draw row seperator
			if ( m_drawFlags & EGTDF_ROWS )
			{
				core::recti lineRect(rowRect);
				lineRect.UpperLeftCorner.Y = lineRect.LowerRightCorner.Y - 1;
				video::C2DDriver::draw2DRectangle(driver, skin->getColor(EGUIDC_3_DSHADOW), lineRect, &clientClip);
			}

			core::recti textRect(rowRect);
			pos = rowRect.UpperLeftCorner.X;

			// draw selected row background highlighted
			if ((int)i == m_selected && m_drawFlags & EGTDF_ACTIVE_ROW )
				video::C2DDriver::draw2DRectangle(driver, skin->getColor(EGUIDC_HIGHLIGHT), rowRect, &clientClip);

			for ( unsigned int j = 0 ; j < m_unk_BC.size() ; ++j )
			{
				textRect.UpperLeftCorner.X = pos + m_cellWidthPadding;
				textRect.LowerRightCorner.X = pos + m_unk_BC[j].m_unk_8 - m_cellWidthPadding;

				// draw item text
				if ((int)i == m_selected)
				{
					font->draw(m_unk_C8[i].Items[j].m_unk_4.c_str(), textRect, skin->getColor(m_enabled ? EGUIDC_HIGHLIGHT_TEXT : EGUIDC_GRAY_TEXT), false, true, &clientClip);
				}
				else
				{
					font->draw(m_unk_C8[i].Items[j].m_unk_4.c_str(), textRect, m_enabled ? m_unk_C8[i].Items[j].m_unk_8 : skin->getColor(EGUIDC_GRAY_TEXT), false, true, &clientClip);
				}

				pos += m_unk_BC[j].m_unk_8;
			}
		}

		rowRect.UpperLeftCorner.Y += m_unk_F0;
		rowRect.LowerRightCorner.Y += m_unk_F0;
	}

	core::recti columnSeparator(clientClip);
	pos = scrolledTableClient.UpperLeftCorner.X;

	for (unsigned int i = 0 ; i < m_unk_BC.size() ; ++i )
	{
		const wchar_t* text = m_unk_BC[i].m_unk_0.c_str();
		unsigned int colWidth = m_unk_BC[i].m_unk_8;

		//core::dimension2d<int > dim = font->getDimension(text);

		core::recti columnrect(pos, tableRect.UpperLeftCorner.Y, pos + colWidth, headerBottom);

		// draw column background
		skin->draw3DButtonPaneStandard(this, columnrect, &tableRect);

		// draw column seperator
		if ( m_drawFlags & EGTDF_COLUMNS )
		{
			columnSeparator.UpperLeftCorner.X = pos;
			columnSeparator.LowerRightCorner.X = pos + 1;
			video::C2DDriver::draw2DRectangle(driver, skin->getColor(EGUIDC_3_DSHADOW), columnSeparator, &tableRect);
		}

		// draw the selected column highlighted
		if ( m_selectableColumn && m_selectedColumn == (int)i )
		{
			core::recti selectedRect(pos, tableRect.UpperLeftCorner.Y, pos + colWidth, tableRect.LowerRightCorner.Y);
			video::C2DDriver::draw2DRectangle(driver, skin->getColor(EGUIDC_HIGHLIGHT), selectedRect, &tableRect);
		}

		// draw header column text
		columnrect.UpperLeftCorner.X += m_cellWidthPadding;
		font->draw(text, columnrect, skin->getColor( m_enabled ? EGUIDC_BUTTON_TEXT : EGUIDC_GRAY_TEXT), false, true, &tableRect);

		// draw icon for active column tab
		if ( (int)i == m_activeColumn )
		{
			if ( m_activeColumnOrdering == EGUIOM_DESCENDING )
			{
				columnrect.UpperLeftCorner.X = columnrect.LowerRightCorner.X - m_cellWidthPadding - ARROW_PAD / 2 + 2;
				columnrect.UpperLeftCorner.Y += 7;
				skin->drawIcon(this,EGUIDI_CURSOR_UP,core::position2d<int>(columnrect.UpperLeftCorner.X, columnrect.UpperLeftCorner.Y),0,0,false,&tableRect);
			}
			else
			{
				columnrect.UpperLeftCorner.X = columnrect.LowerRightCorner.X - m_cellWidthPadding - ARROW_PAD / 2 + 2;
				columnrect.UpperLeftCorner.Y += 7;
				skin->drawIcon(this,EGUIDI_CURSOR_DOWN,core::position2d<int>(columnrect.UpperLeftCorner.X, columnrect.UpperLeftCorner.Y),0,0,false,&tableRect);
			}
		}

		pos += colWidth;
	}

	// fill up header background up to the right side
	core::recti columnrect(pos, tableRect.UpperLeftCorner.Y, tableRect.LowerRightCorner.X , headerBottom);
	skin->draw3DButtonPaneStandard(this, columnrect, &tableRect);

	IGUIElement::draw();
}

const wchar_t *CGUITable::getCellText(unsigned int rowIndex, unsigned int columnIndex) const
{
	if ( rowIndex < m_unk_C8.size() && columnIndex < m_unk_BC.size() )
	{
		return m_unk_C8[rowIndex].Items[columnIndex].m_unk_0.c_str();
	}

	return 0;
}

void *CGUITable::getCellData(unsigned int rowIndex, unsigned int columnIndex) const
{
	if ( rowIndex < m_unk_C8.size() && columnIndex < m_unk_BC.size() )
	{
		return m_unk_C8[rowIndex].Items[columnIndex].m_unk_C;
	}

	return 0;
}

int CGUITable::getColumnCount() const
{
	return m_unk_BC.size();
}

bool CGUITable::setActiveColumn(int idx, bool doOrder)
{
	if (idx < 0 || idx >= (int)m_unk_BC.size())
		return false;

	bool changed = (m_activeColumn != idx);

	m_activeColumn = idx;
	if ( m_activeColumn < 0 )
		return false;

	if ( doOrder )
	{
		switch ( m_unk_BC[idx].m_unk_C )
		{
			case EGUICO_NONE:
				m_activeColumnOrdering = EGUIOM_ASCENDING;
				break;

			case EGUICO_CUSTOM:
				m_activeColumnOrdering = EGUIOM_ASCENDING;
				if (m_iguiElement)
				{
					SEvent event;
					event.m_unk_0 = EET_GUI_EVENT;
					event.m_iguiElement = this;
					event.m_unk_10 = EGET_TABLE_HEADER_CHANGED;
					m_iguiElement->onEvent(event);
				}

				break;

			case EGUICO_ASCEND:
				m_activeColumnOrdering = EGUIOM_DESCENDING;
				break;

			case EGUICO_DESCEND:
				m_activeColumnOrdering = static_cast<EGUI_ORDERING_MODE>(2);
				break;

			case EGUICO_ASCEND_DESCEND:
				m_activeColumnOrdering = EGUIOM_DESCENDING == m_activeColumnOrdering ? static_cast<EGUI_ORDERING_MODE>(2) : EGUIOM_DESCENDING;
				break;
			default:
				m_activeColumnOrdering = EGUIOM_ASCENDING;
		}

		orderRows(getActiveColumn(), m_activeColumnOrdering);
	}

	if (changed)
	{
		SEvent event;
		event.m_unk_0 = EET_GUI_EVENT;
		event.m_iguiElement = this;
		event.m_unk_10 = EGET_TABLE_HEADER_CHANGED;
		m_iguiElement->onEvent(event);
	}

	return true;
}

void CGUITable::setCellColor(unsigned int rowIndex, unsigned int columnIndex, glitch::video::SColor color)
{
	if ( rowIndex < m_unk_C8.size() && columnIndex < m_unk_BC.size() )
	{
		m_unk_C8[rowIndex].Items[columnIndex].m_unk_8 = color;
	}
}

void CGUITable::setCellData(unsigned int rowIndex, unsigned int columnIndex, void *data)
{
	if ( rowIndex < m_unk_C8.size() && columnIndex < m_unk_BC.size() )
	{
		m_unk_C8[rowIndex].Items[columnIndex].m_unk_C = data;
	}
}

void CGUITable::setColumnOrdering(unsigned int columnIndex, glitch::gui::EGUI_COLUMN_ORDERING mode)
{
	if ( columnIndex < m_unk_BC.size() )
		m_unk_BC[columnIndex].m_unk_C = mode;
}

void CGUITable::checkScrollbars()
{
	IGUISkin* skin = m_cguiEnvironment->getSkin();
	if ( !m_unk_DC || !m_unk_D8 || !skin)
		return;

	int scrollBarSize = skin->getSize(EGUIDS_SCROLL_BAR_SIZE);
	bool wasHorizontalScrollBarVisible = m_unk_DC->isVisible();
	bool wasVerticalScrollBarVisible = m_unk_D8->isVisible();
	m_unk_DC->setVisible(false);
	m_unk_D8->setVisible(false);

	// CAREFUL: near identical calculations for tableRect and clientClip are also done in draw
	// area of table used for drawing without scrollbars
	core::recti tableRect(m_unk_24);
	tableRect.UpperLeftCorner.X += 1;
	tableRect.UpperLeftCorner.Y += 1;
	int headerBottom = tableRect.UpperLeftCorner.Y + m_unk_F0;

	// area of for the items (without header and without scrollbars)
	core::recti clientClip(tableRect);
	clientClip.UpperLeftCorner.Y = headerBottom + 1;

	// needs horizontal scroll be visible?
	if( m_unk_F8 > clientClip.getWidth() )
	{
		clientClip.LowerRightCorner.Y -= scrollBarSize;
		m_unk_DC->setVisible(true);
		m_unk_DC->setMax(m_unk_F8 - clientClip.getWidth());
	}

	// needs vertical scroll be visible?
	if( m_unk_F4 > clientClip.getHeight() )
	{
		clientClip.LowerRightCorner.X -= scrollBarSize;
		m_unk_D8->setVisible(true);
		m_unk_D8->setMax(m_unk_F4 - clientClip.getHeight());

		// check horizontal again because we have now smaller clientClip
		if ( !m_unk_DC->isVisible() )
		{
			if( m_unk_F8 > clientClip.getWidth() )
			{
				clientClip.LowerRightCorner.Y -= scrollBarSize;
				m_unk_DC->setVisible(true);
				m_unk_DC->setMax(m_unk_F8 - clientClip.getWidth());
			}
		}
	}

	// find the correct size for the vertical scrollbar
	if ( m_unk_D8->isVisible() )
	{
		if  (!wasVerticalScrollBarVisible )
			m_unk_D8->setPos(0);

		if ( m_unk_DC->isVisible() )
		{
			m_unk_D8->setRelativePosition(
				core::recti(m_unk_14.getWidth() - scrollBarSize, 1,
				m_unk_14.getWidth()-1, m_unk_14.getHeight()-(1+scrollBarSize) ) );
		}
		else
		{
			m_unk_D8->setRelativePosition(
				core::recti(m_unk_14.getWidth() - scrollBarSize, 1,
				m_unk_14.getWidth()-1, m_unk_14.getHeight()-1) );
		}
	}

	// find the correct size for the horizontal scrollbar
	if ( m_unk_DC->isVisible() )
	{
		if ( !wasHorizontalScrollBarVisible )
			m_unk_DC->setPos(0);

		if ( m_unk_D8->isVisible() )
		{
			m_unk_DC->setRelativePosition( core::recti(1, m_unk_14.getHeight() - scrollBarSize, m_unk_14.getWidth()-(1+scrollBarSize), m_unk_14.getHeight()-1) );
		}
		else
		{
			m_unk_DC->setRelativePosition( core::recti(1, m_unk_14.getHeight() - scrollBarSize, m_unk_14.getWidth()-1, m_unk_14.getHeight()-1) );
		}
	}
}

int CGUITable::getRowCount() const
{
	return m_unk_C8.size();
}

int CGUITable::getDrawFlags() const
{
	return m_drawFlags;
}

void CGUITable::setDrawFlags(int flags)
{
	m_drawFlags = flags;
}

void CGUITable::selectNew(int ypos, bool onlyHover)
{
	IGUISkin* skin = m_cguiEnvironment->getSkin();
	if (!skin)
		return;

	int oldSelected = m_selected;

	if ( ypos < ( m_unk_24.UpperLeftCorner.Y + m_unk_F0 ) )
		return;

	// find new selected item.
	if (m_unk_F0!=0)
		m_selected = ((ypos - m_unk_24.UpperLeftCorner.Y - m_unk_F0 - 1) + m_unk_D8->getPos()) / m_unk_F0;

	if (m_selected >= (int)m_unk_C8.size())
		m_selected = m_unk_C8.size() - 1;
	else if (m_selected<0)
		m_selected = 0;

	// post the news
	if (m_iguiElement && !onlyHover)
	{
		SEvent event;
		event.m_unk_0 = EET_GUI_EVENT;
		event.m_iguiElement = this;
		event.m_unk_10 = (m_selected != oldSelected) ? EGET_TABLE_CHANGED : EGET_TABLE_SELECTED_AGAIN;
		m_iguiElement->onEvent(event);
	}
}

bool CGUITable::selectColumnHeader(int xpos, int ypos)
{
	if ( ypos > ( m_unk_24.UpperLeftCorner.Y + m_unk_F0 ) )
		return false;

	int pos = m_unk_24.UpperLeftCorner.X+1;

	if ( m_unk_DC && m_unk_DC->isVisible() )
		pos -= m_unk_DC->getPos();

	for ( unsigned int i = 0 ; i < m_unk_BC.size() ; ++i )
	{
		unsigned int colWidth = m_unk_BC[i].m_unk_8;

		if ( xpos >= pos && xpos < ( pos + int(colWidth) ) )
		{
			setActiveColumn( i, true );

			return true;
		}

		pos += colWidth;
	}

	return false;
}

bool CGUITable::dragColumnUpdate(int xpos)
{
	if ( !m_resizableColumns || m_unk_E4 < 0 || m_unk_E4 >= int(m_unk_BC.size()) )
	{
		m_unk_E4 = -1;
		return false;
	}

	int width = int(m_unk_BC[m_unk_E4].m_unk_8) + (xpos-m_unk_E8);
	if ( width < 0 )
		width = 0;
	setColumnWidth(m_unk_E4, static_cast<unsigned int>(width));
	m_unk_E8 = xpos;

	return false;
}

bool CGUITable::dragColumnStart(int xpos, int ypos)
{
	if ( !m_resizableColumns )
		return false;

	if ( ypos > ( m_unk_24.UpperLeftCorner.Y + m_unk_F0 ) )
		return false;

	const int CLICK_AREA = 3;	// to left and right of line which can be dragged
	int pos = m_unk_24.UpperLeftCorner.X+1;

	if ( m_unk_DC && m_unk_DC->isVisible() )
		pos -= m_unk_DC->getPos();

	pos += m_unk_F8;

	// have to search from the right as otherwise lines could no longer be resized when a column width is 0
	for ( int i = (int)m_unk_BC.size()-1; i >= 0 ; --i )
	{
		unsigned int colWidth = m_unk_BC[i].m_unk_8;

		if ( xpos >= (pos - CLICK_AREA) && xpos < ( pos + CLICK_AREA ) )
		{
			m_unk_E4 = i;
			m_unk_E8 = xpos;
			return true;
		}

		pos -= colWidth;
	}

	return false;
}

void CGUITable::refreshControls()
{
	updateAbsolutePosition();

	if ( m_unk_D8 )
		m_unk_D8->setVisible(false);

	if ( m_unk_DC )
		m_unk_DC->setVisible(false);

	recalculateHeights();
	recalculateWidths();
}

void CGUITable::recalculateHeights()
{
	m_unk_F4 = 0;
	IGUISkin* skin = m_cguiEnvironment->getSkin();
	if (m_referenceCounted != skin->getFont())
	{
		if (m_referenceCounted)
			m_referenceCounted->drop();

		m_referenceCounted = skin->getFont();

		m_unk_F0 = 0;

		if(m_referenceCounted)
		{
			m_unk_F0 = m_referenceCounted->getDimension(L"A").Height + (m_cellHeightPadding * 2);
			m_referenceCounted->grab();
		}
	}
	m_unk_F4 = m_unk_F0 * m_unk_C8.size();		//  header is not counted, because we only want items
	checkScrollbars();
}

void CGUITable::recalculateWidths()
{
	m_unk_F8=0;
	for ( unsigned int i=0; i < m_unk_BC.size(); ++i )
	{
		m_unk_F8 += m_unk_BC[i].m_unk_8;
	}
	checkScrollbars();
}

int CGUITable::getSelected() const
{
	return m_selected;
}

bool CGUITable::hasResizableColumns() const
{
	return m_resizableColumns;
}

void CGUITable::setResizableColumns(bool resizable)
{
	m_resizableColumns = resizable;
}

glitch::gui::EGUI_ORDERING_MODE CGUITable::getActiveColumnOrdering() const
{
	return m_activeColumnOrdering;
}

int CGUITable::getActiveColumn() const
{
	return m_activeColumn;
}

void CGUITable::removeColumn(unsigned int columnIndex)
{
	if ( columnIndex < m_unk_BC.size() )
	{
		m_unk_BC.erase(m_unk_BC.begin() + columnIndex);
		for ( unsigned int i=0; i < m_unk_C8.size(); ++i )
		{
			m_unk_C8[i].Items.erase(m_unk_C8[i].Items.begin() + columnIndex);
		}
	}
	if ( (int)columnIndex <= m_activeColumn )
		m_activeColumn = m_unk_BC.size() ? 0 : -1;

	recalculateWidths();
}

void CGUITable::addColumn(const wchar_t *caption, int columnIndex)
{
	Column tabHeader;
	tabHeader.m_unk_0 = caption;
	tabHeader.m_unk_8 = m_referenceCounted->getDimension(caption).Width + (m_cellWidthPadding * 2) + ARROW_PAD;
	tabHeader.m_unk_C = EGUICO_NONE;

	IGUISkin* skin = m_cguiEnvironment->getSkin();
	if (skin)
	{
		tabHeader.m_unk_4 = skin->getColor(EGUIDC_BUTTON_TEXT);
	}

	if ( columnIndex < 0 || columnIndex >= (int)m_unk_BC.size() )
	{
		m_unk_BC.push_back(tabHeader);
		for ( unsigned int i=0; i < m_unk_C8.size(); ++i )
		{
			Cell cell;
			m_unk_C8[i].Items.push_back(cell);
		}
	}
	else
	{
		m_unk_BC.insert(m_unk_BC.begin() + columnIndex, tabHeader);
		for ( unsigned int i=0; i < m_unk_C8.size(); ++i )
		{
			Cell cell;
			m_unk_C8[i].Items.insert(m_unk_C8[i].Items.begin() + columnIndex, cell);
		}
	}

	if (m_activeColumn == -1)
		m_activeColumn = 0;

	recalculateWidths();
}

void CGUITable::deserializeAttributes(glitch::io::IAttributes *in, glitch::io::SAttributeReadWriteOptions *options)
{
	IGUITable::deserializeAttributes(in, options);

	m_unk_BC.clear();
	unsigned int columnCount = in->getInt("ColumnCount");
	unsigned int i;
	for (i=0;i<columnCount; ++i)
	{
		core::stringc label;
		Column column;

		label = "Column"; label += i; label += "name";
		column.m_unk_0 = core::stringc2stringw(in->getString(label.c_str()));
		label = "Column"; label += i; label += "color";
		column.m_unk_4 = in->getColor(label.c_str());
		label = "Column"; label += i; label += "width";
		column.m_unk_8 = in->getInt(label.c_str());
		label = "Column"; label += i; label += "OrderingMode";

		column.m_unk_C = EGUICO_NONE;
		int co = in->getEnum(label.c_str(), GUIColumnOrderingNames);
		if (co > 0)
			column.m_unk_C = EGUI_COLUMN_ORDERING(co);

		m_unk_BC.push_back(column);
	}

	m_unk_C8.clear();
	unsigned int rowCount = in->getInt("RowCount");
	for (i=0; i<rowCount; ++i)
	{
		core::stringc label;

		Row row;

		// Height currently not used and could be recalculated anyway
		//label = "Row"; label += i; label += "height";
		//row.Height = in->getInt(label.c_str() );

		m_unk_C8.push_back(row);

		//label = "Row"; label += i; label += "ItemCount";
		//unsigned int itemCount = in->getInt(label.c_str());
		unsigned int c;
		for ( c=0; c < columnCount; ++c )
		{
			Cell cell;

			label = "Row"; label += i; label += "cell"; label += c; label += "text";
			cell.m_unk_0 = core::stringc2stringw(in->getString(label.c_str()).c_str());
			breakText( cell.m_unk_0, cell.m_unk_4, m_unk_BC[c].m_unk_8 );
			label = "Row"; label += i; label += "cell"; label += c; label += "color";
			cell.m_unk_8 = in->getColor(label.c_str());
			cell.m_unk_C = NULL;

			m_unk_C8[m_unk_C8.size()-1].Items.push_back(cell);
		}
	}

	m_unk_F0 = 0;		// calculated
	m_unk_F4 = 0;	// calculated
	m_unk_F8 = 0;	// calculated

	// force font recalculation
	if ( m_referenceCounted )
	{
		m_referenceCounted->drop();
		m_referenceCounted = 0;
	}

	m_clip = in->getBool("Clip");
	m_drawBack = in->getBool("DrawBack");
	m_moveOverSelect = in->getBool("MoveOverSelect");

	m_unk_E4 = -1;
	m_unk_E8 = 0;
	m_resizableColumns = in->getBool("ResizableColumns");

	m_selected = -1;
	m_cellWidthPadding = in->getInt("CellWidthPadding");
	m_cellHeightPadding = in->getInt("CellHeightPadding");
	m_activeColumn = -1;
	m_unk_E3 = false;

	m_activeColumnOrdering = (EGUI_ORDERING_MODE) in->getEnum("CurrentOrdering", GUIOrderingModeNames);
	m_drawFlags = in->getInt("DrawFlags");

	refreshControls();
}

// Gameloft: a table whose columns can be chosen
void CGUITable::selectColumn(int xpos, bool onlyHover)
{
	if (!m_selectableColumn)
		return;

	int pos = m_unk_24.UpperLeftCorner.X + 1;

	if (m_unk_DC && m_unk_DC->isVisible())
		pos -= m_unk_DC->getPos();

	for (unsigned int i = 0; i < m_unk_BC.size(); ++i)
	{
		const int colWidth = m_unk_BC[i].m_unk_8;

		if (xpos >= pos && xpos < pos + colWidth)
		{
			m_selectedColumn = i;

			// post the news
			if (m_iguiElement && !onlyHover)
			{
				SEvent event;
				event.m_unk_0 = EET_GUI_EVENT;
				event.m_iguiElement = this;
				event.m_unk_10 = (m_selectedColumn == 1) ? EGET_TABLE_SELECTED_AGAIN : EGET_TABLE_CHANGED;
				m_iguiElement->onEvent(event);
			}
			return;
		}

		pos += colWidth;
	}
}

void CGUITable::getRowColumn(unsigned int xpos, unsigned int ypos, int &row, int &column)
{
	IGUISkin* skin = m_cguiEnvironment->getSkin();
	if (!skin)
		return;

	if ((int)ypos < m_unk_24.UpperLeftCorner.Y + m_unk_F0)
		return;

	int selected = 0;
	if (m_unk_F0 != 0)
		selected = ((ypos - m_unk_24.UpperLeftCorner.Y - m_unk_F0 - 1) + m_unk_D8->getPos()) / m_unk_F0;

	if (selected >= (int)m_unk_C8.size())
		selected = -1;
	else if (selected < 0)
		selected = -1;
	row = selected;

	int pos = m_unk_24.UpperLeftCorner.X + 1;

	if (m_unk_DC && m_unk_DC->isVisible())
		pos -= m_unk_DC->getPos();

	pos += m_unk_F8;

	for (int i = m_unk_BC.size() - 1; i >= 0; --i)
	{
		const int left = pos - m_unk_BC[i].m_unk_8;
		if ((int)xpos >= left && (int)xpos < pos)
		{
			column = i;
			return;
		}
		pos = left;
	}
}

int CGUITable::getSelectedColumn() const
{
	return m_selectedColumn;
}

void CGUITable::setSelectableColumn(bool selectable)
{
	m_selectableColumn = selectable;
}

bool CGUITable::getSelectableColumn()
{
	return m_selectableColumn;
}

}}
