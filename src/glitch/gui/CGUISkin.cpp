// Copyright (C) 2002-2008 Nikolaus Gebhardt
// This file is part of the "Irrlicht Engine", version 1.5. It is altered: changed as in the engine of the game.
// For conditions of distribution and use, see copyright notice in irrlicht.h

#include "glitch/gui/CGUISkin.h"
#include "glitch/video/C2DDriver.h"
#include "glitch/io/IAttributes.h"
#include "glitch/gui/IGUIElement.h"
#include "glitch/gui/IGUIFont.h"
#include "glitch/gui/IGUISpriteBank.h"
#include "glitch/video/IVideoDriver.h"
#include "glitch/io/SAttributeReadWriteOptions.h"
#include "glitch/video/SColor.h"
#include "glitch/irrEnums.h"
#include "glitch/irrNames.h"
#include "glitch/irrString.h"
#include "functions.h"
#include "globals.h"

namespace glitch { namespace gui {

CGUISkin::~CGUISkin()
{
	for (unsigned int i=0; i<EGDF_COUNT; ++i)
	{
		if (m_unk_DC[i])
			m_unk_DC[i]->drop();
	}

	if (m_spriteBank)
		m_spriteBank->drop();
}

void CGUISkin::setDefaultText(glitch::gui::EGUI_DEFAULT_TEXT which, const wchar_t *newText)
{
	if ((unsigned int)which < static_cast<EGUI_DEFAULT_TEXT>(8))
		m_unk_F4[which] = newText;
}

void CGUISkin::deserializeAttributes(glitch::io::IAttributes *in, glitch::io::SAttributeReadWriteOptions *options)
{
	unsigned int i;
	for (i=0; i<static_cast<EGUI_DEFAULT_COLOR>(21); ++i)
		m_unk_4[i] = in->getColor(GUISkinColorNames[i]);

	for (i=0; i<static_cast<EGUI_DEFAULT_SIZE>(10); ++i)
		m_unk_58[i] = in->getInt(GUISkinSizeNames[i]);

	for (i=0; i<static_cast<EGUI_DEFAULT_TEXT>(8); ++i)
		m_unk_F4[i] = in->getStringW(GUISkinTextNames[i]);

	for (i=0; i<static_cast<EGUI_DEFAULT_ICON>(23); ++i)
		m_unk_80[i] = in->getInt(GUISkinIconNames[i]);
}

void CGUISkin::setSpriteBank(glitch::gui::IGUISpriteBank *bank)
{
	if (m_spriteBank)
		m_spriteBank->drop();

	if (bank)
		bank->grab();

	m_spriteBank = bank;
}

const wchar_t *CGUISkin::getDefaultText(glitch::gui::EGUI_DEFAULT_TEXT text) const
{
	if ((unsigned int)text < static_cast<EGUI_DEFAULT_TEXT>(8))
		return m_unk_F4[text].c_str();
	else
		return m_unk_F4[0].c_str();
}

void CGUISkin::serializeAttributes(glitch::io::IAttributes *out, glitch::io::SAttributeReadWriteOptions *options) const
{
	unsigned int i;
	for (i=0; i<static_cast<EGUI_DEFAULT_COLOR>(21); ++i)
		out->addColor(GUISkinColorNames[i], m_unk_4[i]);

	for (i=0; i<static_cast<EGUI_DEFAULT_SIZE>(10); ++i)
		out->addInt(GUISkinSizeNames[i], m_unk_58[i]);

	for (i=0; i<static_cast<EGUI_DEFAULT_TEXT>(8); ++i)
		out->addString(GUISkinTextNames[i], m_unk_F4[i].c_str());

	for (i=0; i<static_cast<EGUI_DEFAULT_ICON>(23); ++i)
		out->addInt(GUISkinIconNames[i], m_unk_80[i]);
}

glitch::video::SColor CGUISkin::getColor(glitch::gui::EGUI_DEFAULT_COLOR color) const
{
	if ((unsigned int)color < static_cast<EGUI_DEFAULT_COLOR>(21))
		return m_unk_4[color];
	else
		return video::SColor();
}

void CGUISkin::draw3DButtonPanePressed(glitch::gui::IGUIElement *element, const glitch::core::recti &r, const glitch::core::recti *clip)
{
	if (!m_unk_114)
		return;

	core::recti rect = r;
	video::C2DDriver::draw2DRectangle(m_unk_114, getColor(EGUIDC_3_DHIGHLIGHT), rect, clip);

	rect.m_unk_8 -= 1;
	rect.m_unk_C -= 1;
	video::C2DDriver::draw2DRectangle(m_unk_114, getColor(EGUIDC_3_DDARK_SHADOW), rect, clip);

	rect.m_unk_0 += 1;
	rect.m_unk_4 += 1;
	video::C2DDriver::draw2DRectangle(m_unk_114, getColor(EGUIDC_3_DSHADOW), rect, clip);

	rect.m_unk_0 += 1;
	rect.m_unk_4 += 1;

	if (!m_unk_118)
	{
		video::C2DDriver::draw2DRectangle(m_unk_114, getColor(EGUIDC_3_DFACE), rect, clip);
	}
	else
	{
		const video::SColor c1 = getColor(EGUIDC_3_DFACE);
		const video::SColor c2 = c1.getInterpolated(getColor(EGUIDC_3_DDARK_SHADOW), 0.4f);
		video::C2DDriver::draw2DRectangle(m_unk_114, rect, c1, c1, c2, c2, clip);
	}
}

void CGUISkin::draw3DSunkenPane(glitch::gui::IGUIElement *element, glitch::video::SColor bgcolor, bool flat, bool fillBackGround, const glitch::core::recti &r, const glitch::core::recti *clip)
{
	if (!m_unk_114)
		return;

	core::recti rect = r;

	if (flat)
	{
		// draw flat sunken pane
		if (fillBackGround)
			video::C2DDriver::draw2DRectangle(m_unk_114, bgcolor, rect, clip);

		rect.m_unk_C = rect.m_unk_4 + 1;
		video::C2DDriver::draw2DRectangle(m_unk_114, getColor(EGUIDC_3_DSHADOW), rect, clip);

		rect.m_unk_C = r.m_unk_C;
		rect.m_unk_8 = rect.m_unk_0 + 1;
		video::C2DDriver::draw2DRectangle(m_unk_114, getColor(EGUIDC_3_DSHADOW), rect, clip);

		rect = r;
		rect.m_unk_0 = rect.m_unk_8 - 1;
		video::C2DDriver::draw2DRectangle(m_unk_114, getColor(EGUIDC_3_DHIGHLIGHT), rect, clip);

		rect = r;
		rect.m_unk_4 = r.m_unk_C - 1;
		rect.m_unk_C = r.m_unk_C;
		video::C2DDriver::draw2DRectangle(m_unk_114, getColor(EGUIDC_3_DHIGHLIGHT), rect, clip);
	}
	else
	{
		// draw deep sunken pane
		if (fillBackGround)
			video::C2DDriver::draw2DRectangle(m_unk_114, getColor(EGUIDC_3_DHIGHLIGHT), rect, clip);

		rect.m_unk_8 -= 1;
		rect.m_unk_C -= 1;
		video::C2DDriver::draw2DRectangle(m_unk_114, getColor(EGUIDC_3_DSHADOW), rect, clip);

		rect.m_unk_0 += 1;
		rect.m_unk_4 += 1;
		video::C2DDriver::draw2DRectangle(m_unk_114, getColor(EGUIDC_3_DLIGHT), rect, clip);

		rect.m_unk_8 -= 1;
		rect.m_unk_C -= 1;
		video::C2DDriver::draw2DRectangle(m_unk_114, getColor(EGUIDC_3_DDARK_SHADOW), rect, clip);

		rect.m_unk_0 += 1;
		rect.m_unk_4 += 1;
		video::C2DDriver::draw2DRectangle(m_unk_114, bgcolor, rect, clip);
	}
}

glitch::core::recti CGUISkin::draw3DWindowBackground(glitch::gui::IGUIElement *element, bool drawTitleBar, glitch::video::SColor titleBarColor, const glitch::core::recti &r, const glitch::core::recti *cl)
{
	if (!m_unk_114)
		return r;

	core::recti rect = r;

	rect.m_unk_C = rect.m_unk_4 + 1;
	video::C2DDriver::draw2DRectangle(m_unk_114, getColor(EGUIDC_3_DHIGHLIGHT), rect, cl);

	rect.m_unk_C = r.m_unk_C;
	rect.m_unk_8 = rect.m_unk_0 + 1;
	video::C2DDriver::draw2DRectangle(m_unk_114, getColor(EGUIDC_3_DHIGHLIGHT), rect, cl);

	rect.m_unk_0 = r.m_unk_8 - 1;
	rect.m_unk_8 = r.m_unk_8;
	rect.m_unk_4 = r.m_unk_4;
	rect.m_unk_C = r.m_unk_C;
	video::C2DDriver::draw2DRectangle(m_unk_114, getColor(EGUIDC_3_DDARK_SHADOW), rect, cl);

	rect.m_unk_0 -= 1;
	rect.m_unk_8 -= 1;
	rect.m_unk_4 += 1;
	rect.m_unk_C -= 1;
	video::C2DDriver::draw2DRectangle(m_unk_114, getColor(EGUIDC_3_DSHADOW), rect, cl);

	rect.m_unk_0 = r.m_unk_0;
	rect.m_unk_4 = r.m_unk_C - 1;
	rect.m_unk_C = r.m_unk_C;
	rect.m_unk_8 = r.m_unk_8;
	video::C2DDriver::draw2DRectangle(m_unk_114, getColor(EGUIDC_3_DDARK_SHADOW), rect, cl);

	rect.m_unk_0 += 1;
	rect.m_unk_8 -= 1;
	rect.m_unk_4 -= 1;
	rect.m_unk_C -= 1;
	video::C2DDriver::draw2DRectangle(m_unk_114, getColor(EGUIDC_3_DSHADOW), rect, cl);

	rect = r;
	rect.m_unk_0 +=1;
	rect.m_unk_4 +=1;
	rect.m_unk_8 -= 2;
	rect.m_unk_C -= 2;

	if (!m_unk_118)
	{
		video::C2DDriver::draw2DRectangle(m_unk_114, getColor(EGUIDC_3_DFACE), rect, cl);
	}
	else
	if ( m_type == EGUIST_BURNING )
	{
		const video::SColor c1 = getColor(EGUIDC_WINDOW).getInterpolated ( video::SColor(255, 255, 255, 255), 0.9f );
		const video::SColor c2 = getColor(EGUIDC_WINDOW).getInterpolated ( video::SColor(255, 255, 255, 255), 0.8f );

		video::C2DDriver::draw2DRectangle(m_unk_114, rect, c1, c1, c2, c2, cl);
	}
	else
	{
		const video::SColor c2 = getColor(EGUIDC_3_DSHADOW);
		const video::SColor c1 = getColor(EGUIDC_3_DFACE);
		video::C2DDriver::draw2DRectangle(m_unk_114, rect, c1, c1, c1, c2, cl);
	}

	rect = r;
	rect.m_unk_0 += 2;
	rect.m_unk_4 += 2;
	rect.m_unk_8 -= 2;
	rect.m_unk_C = rect.m_unk_4 + getSize(EGUIDS_WINDOW_BUTTON_WIDTH) + 2;

	if (drawTitleBar)
	{
		// draw title bar
		//if (!UseGradient)
		//	Driver->draw2DRectangle(titleBarColor, rect, cl);
		//else
		if ( m_type == EGUIST_BURNING )
		{
			const video::SColor c = titleBarColor.getInterpolated( video::SColor(255, 255, 255, 255), 0.8f);
			video::C2DDriver::draw2DRectangle(m_unk_114, rect, titleBarColor, titleBarColor, c, c, cl);
		}
		else
		{
			const video::SColor c = titleBarColor.getInterpolated(video::SColor(255,0,0,0), 0.2f);
			video::C2DDriver::draw2DRectangle(m_unk_114, rect, titleBarColor, c, titleBarColor, c, cl);
		}
	}

	return rect;
}

void CGUISkin::draw3DMenuPane(glitch::gui::IGUIElement *element, const glitch::core::recti &r, const glitch::core::recti *clip)
{
	if (!m_unk_114)
		return;

	core::recti rect = r;

	if ( m_type == EGUIST_BURNING )
	{	
		rect.m_unk_4 -= 3;
		draw3DButtonPaneStandard(element, rect, clip);
		return;
	}

	// in this skin, this is exactly what non pressed buttons look like,
	// so we could simply call
	// draw3DButtonPaneStandard(element, rect, clip);
	// here.
	// but if the skin is transparent, this doesn't look that nice. So
	// We draw it a little bit better, with some more draw2DRectangle calls,
	// but there aren't that much menus visible anyway.

	rect.m_unk_C = rect.m_unk_4 + 1;
	video::C2DDriver::draw2DRectangle(m_unk_114, getColor(EGUIDC_3_DHIGHLIGHT), rect, clip);

	rect.m_unk_C = r.m_unk_C;
	rect.m_unk_8 = rect.m_unk_0 + 1;
	video::C2DDriver::draw2DRectangle(m_unk_114, getColor(EGUIDC_3_DHIGHLIGHT), rect, clip);

	rect.m_unk_0 = r.m_unk_8 - 1;
	rect.m_unk_8 = r.m_unk_8;
	rect.m_unk_4 = r.m_unk_4;
	rect.m_unk_C = r.m_unk_C;
	video::C2DDriver::draw2DRectangle(m_unk_114, getColor(EGUIDC_3_DDARK_SHADOW), rect, clip);

	rect.m_unk_0 -= 1;
	rect.m_unk_8 -= 1;
	rect.m_unk_4 += 1;
	rect.m_unk_C -= 1;
	video::C2DDriver::draw2DRectangle(m_unk_114, getColor(EGUIDC_3_DSHADOW), rect, clip);

	rect.m_unk_0 = r.m_unk_0;
	rect.m_unk_4 = r.m_unk_C - 1;
	rect.m_unk_C = r.m_unk_C;
	rect.m_unk_8 = r.m_unk_8;
	video::C2DDriver::draw2DRectangle(m_unk_114, getColor(EGUIDC_3_DDARK_SHADOW), rect, clip);

	rect.m_unk_0 += 1;
	rect.m_unk_8 -= 1;
	rect.m_unk_4 -= 1;
	rect.m_unk_C -= 1;
	video::C2DDriver::draw2DRectangle(m_unk_114, getColor(EGUIDC_3_DSHADOW), rect, clip);

	rect = r;
	rect.m_unk_0 +=1;
	rect.m_unk_4 +=1;
	rect.m_unk_8 -= 2;
	rect.m_unk_C -= 2;

	if (!m_unk_118)
		video::C2DDriver::draw2DRectangle(m_unk_114, getColor(EGUIDC_3_DFACE), rect, clip);
	else
	{
		const video::SColor c1 = getColor(EGUIDC_3_DFACE);
		const video::SColor c2 = getColor(EGUIDC_3_DSHADOW);
		video::C2DDriver::draw2DRectangle(m_unk_114, rect, c1, c1, c2, c2, clip);
	}
}

void CGUISkin::draw3DTabButton(glitch::gui::IGUIElement *element, bool active, const glitch::core::recti &frameRect, const glitch::core::recti *clip, glitch::gui::EGUI_ALIGNMENT alignment)
{
	if (!m_unk_114)
		return;

	core::recti tr = frameRect;

	if ( alignment == EGUIA_UPPER_LEFT )
	{
		tr.m_unk_8 -= 2;
		tr.m_unk_C = tr.m_unk_4 + 1;
		tr.m_unk_0 += 1;
		video::C2DDriver::draw2DRectangle(m_unk_114, getColor(EGUIDC_3_DHIGHLIGHT), tr, clip);
		
		// draw left highlight
		tr = frameRect;
		tr.m_unk_8 = tr.m_unk_0 + 1;
		tr.m_unk_4 += 1;
		video::C2DDriver::draw2DRectangle(m_unk_114, getColor(EGUIDC_3_DHIGHLIGHT), tr, clip);

		// draw grey background
		tr = frameRect;
		tr.m_unk_0 += 1;
		tr.m_unk_4 += 1;
		tr.m_unk_8 -= 2;
		video::C2DDriver::draw2DRectangle(m_unk_114, getColor(EGUIDC_3_DFACE), tr, clip);

		
		// draw right middle gray shadow
		tr.m_unk_8 += 1;
		tr.m_unk_0 = tr.m_unk_8 - 1;
		video::C2DDriver::draw2DRectangle(m_unk_114, getColor(EGUIDC_3_DSHADOW), tr, clip);

		
		tr.m_unk_8 += 1;
		tr.m_unk_0 += 1;
		tr.m_unk_4 += 1;
		video::C2DDriver::draw2DRectangle(m_unk_114, getColor(EGUIDC_3_DDARK_SHADOW), tr, clip);		
	}
	else
	{
		tr.m_unk_8 -= 2;
		tr.m_unk_4 = tr.m_unk_C - 1;
		tr.m_unk_0 += 1;
		video::C2DDriver::draw2DRectangle(m_unk_114, getColor(EGUIDC_3_DHIGHLIGHT), tr, clip);
		
		// draw left highlight
		tr = frameRect;
		tr.m_unk_8 = tr.m_unk_0 + 1;
		tr.m_unk_C -= 1;
		video::C2DDriver::draw2DRectangle(m_unk_114, getColor(EGUIDC_3_DHIGHLIGHT), tr, clip);

		// draw grey background
		tr = frameRect;
		tr.m_unk_0 += 1;
		tr.m_unk_4 -= 1;
		tr.m_unk_8 -= 2;
		tr.m_unk_C -= 1;
		video::C2DDriver::draw2DRectangle(m_unk_114, getColor(EGUIDC_3_DFACE), tr, clip);
		
		// draw right middle gray shadow
		tr.m_unk_8 += 1;
		tr.m_unk_0 = tr.m_unk_8 - 1;
		//tr.LowerRightCorner.Y -= 1;
		video::C2DDriver::draw2DRectangle(m_unk_114, getColor(EGUIDC_3_DSHADOW), tr, clip);

		
		tr.m_unk_8 += 1;
		tr.m_unk_0 += 1;
		tr.m_unk_C -= 1;
		video::C2DDriver::draw2DRectangle(m_unk_114, getColor(EGUIDC_3_DDARK_SHADOW), tr, clip);		
	}

}

void CGUISkin::draw3DButtonPaneStandard(glitch::gui::IGUIElement *element, const glitch::core::recti &r, const glitch::core::recti *clip)
{
	if (!m_unk_114)
		return;

	core::recti rect = r;

	if ( m_type == EGUIST_BURNING )
	{
		rect.m_unk_0 -= 1;
		rect.m_unk_4 -= 1;
		rect.m_unk_8 += 1;
		rect.m_unk_C += 1;
		draw3DSunkenPane(element,
					getColor( EGUIDC_WINDOW ).getInterpolated( video::SColor(255, 255, 255, 255), 0.9f )
					,false, true, rect, clip);
		return;
	}

	video::C2DDriver::draw2DRectangle(m_unk_114, getColor(EGUIDC_3_DDARK_SHADOW), rect, clip);

	rect.m_unk_8 -= 1;
	rect.m_unk_C -= 1;
	video::C2DDriver::draw2DRectangle(m_unk_114, getColor(EGUIDC_3_DHIGHLIGHT), rect, clip);

	rect.m_unk_0 += 1;
	rect.m_unk_4 += 1;
	video::C2DDriver::draw2DRectangle(m_unk_114, getColor(EGUIDC_3_DSHADOW), rect, clip);

	rect.m_unk_8 -= 1;
	rect.m_unk_C -= 1;

	if (!m_unk_118)
	{
		video::C2DDriver::draw2DRectangle(m_unk_114, getColor(EGUIDC_3_DFACE), rect, clip);
	}
	else
	{
		const video::SColor c1 = getColor(EGUIDC_3_DFACE);
		const video::SColor c2 = c1.getInterpolated(getColor(EGUIDC_3_DDARK_SHADOW), 0.4f);
		video::C2DDriver::draw2DRectangle(m_unk_114, rect, c1, c1, c2, c2, clip);
	}
}

void CGUISkin::draw3DTabBody(glitch::gui::IGUIElement *element, bool border, bool background, const glitch::core::recti &rect, const glitch::core::recti *clip, int tabHeight, glitch::gui::EGUI_ALIGNMENT alignment)
{
	if (!m_unk_114)
		return;

	core::recti tr = rect;

	if ( tabHeight == -1 )
		tabHeight = getSize(gui::EGUIDS_BUTTON_HEIGHT);

	// draw border.
	if (border)
	{
		if ( alignment == EGUIA_UPPER_LEFT )
		{
			// draw left hightlight
			tr.m_unk_4 += tabHeight + 2;
			tr.m_unk_8 = tr.m_unk_0 + 1;
			video::C2DDriver::draw2DRectangle(m_unk_114, getColor(EGUIDC_3_DHIGHLIGHT), tr, clip);

			
			// draw right shadow
			tr.m_unk_0 = rect.m_unk_8 - 1;
			tr.m_unk_8 = tr.m_unk_0 + 1;
			video::C2DDriver::draw2DRectangle(m_unk_114, getColor(EGUIDC_3_DSHADOW), tr, clip);

			// draw lower shadow
			tr = rect;
			tr.m_unk_4 = tr.m_unk_C - 1;
			video::C2DDriver::draw2DRectangle(m_unk_114, getColor(EGUIDC_3_DSHADOW), tr, clip);
			
		}
		else
		{
			// draw left hightlight
			tr.m_unk_C -= tabHeight + 2;
			tr.m_unk_8 = tr.m_unk_0 + 1;
			video::C2DDriver::draw2DRectangle(m_unk_114, getColor(EGUIDC_3_DHIGHLIGHT), tr, clip);
			
			// draw right shadow
			tr.m_unk_0 = rect.m_unk_8 - 1;
			tr.m_unk_8 = tr.m_unk_0 + 1;
			video::C2DDriver::draw2DRectangle(m_unk_114, getColor(EGUIDC_3_DSHADOW), tr, clip);
			
			// draw lower shadow
			tr = rect;
			tr.m_unk_C = tr.m_unk_4 + 1;
			video::C2DDriver::draw2DRectangle(m_unk_114, getColor(EGUIDC_3_DHIGHLIGHT), tr, clip);
			
		}
	}

	if (background)
	{
		
		if ( alignment == EGUIA_UPPER_LEFT )
		{
			tr = rect;
			tr.m_unk_4 += tabHeight + 2;
			tr.m_unk_8 -= 1;
			tr.m_unk_0 += 1;
			tr.m_unk_C -= 1;
		}
		else
		{
			tr = rect;
			tr.m_unk_0 += 1;
			tr.m_unk_4 -= 1;
			tr.m_unk_8 -= 1;
			tr.m_unk_C -= tabHeight + 2;
			//tr.UpperLeftCorner.X += 1;
		}

		if (!m_unk_118)
			video::C2DDriver::draw2DRectangle(m_unk_114, getColor(EGUIDC_3_DFACE), tr, clip);
		else
		{
			video::SColor c1 = getColor(EGUIDC_3_DFACE);
			video::SColor c2 = getColor(EGUIDC_3_DSHADOW);
			video::C2DDriver::draw2DRectangle(m_unk_114, tr, c1, c1, c2, c2, clip);
		}
	}
}

void CGUISkin::drawIcon(glitch::gui::IGUIElement *element, glitch::gui::EGUI_DEFAULT_ICON icon, glitch::core::position2d<int> position, unsigned int starttime, unsigned int currenttime, bool loop, const glitch::core::recti *clip)
{
	if (!m_spriteBank)
		return;

	m_spriteBank->draw2DSprite(m_unk_80[icon], position, clip, 
			video::SColor(255,0,0,0), starttime, currenttime, loop, true);
}

void CGUISkin::draw2DRectangle(glitch::gui::IGUIElement *element, const glitch::video::SColor &color, const glitch::core::recti &pos, const glitch::core::recti *clip)
{
	video::C2DDriver::draw2DRectangle(m_unk_114, color, pos, clip);
}

glitch::gui::EGUI_SKIN_TYPE CGUISkin::getType() const
{
	return m_type;
}

void CGUISkin::setIcon(glitch::gui::EGUI_DEFAULT_ICON icon, unsigned int index)
{
	if ((unsigned int)icon < static_cast<EGUI_DEFAULT_ICON>(23))
		m_unk_80[icon] = index;
}

unsigned int CGUISkin::getIcon(glitch::gui::EGUI_DEFAULT_ICON icon) const
{
	if ((unsigned int)icon < static_cast<EGUI_DEFAULT_ICON>(23))
		return m_unk_80[icon];
	else
		return 0;
}

glitch::gui::IGUISpriteBank *CGUISkin::getSpriteBank() const
{
	return m_spriteBank;
}

void CGUISkin::setFont(glitch::gui::IGUIFont *font, glitch::gui::EGUI_DEFAULT_FONT which)
{
	if ((unsigned int)which >= static_cast<EGUI_DEFAULT_SIZE>(10))
		return;

	if (m_unk_DC[which])
		m_unk_DC[which]->drop();

	m_unk_DC[which] = font;

	if (m_unk_DC[which])
		m_unk_DC[which]->grab();
}

glitch::gui::IGUIFont *CGUISkin::getFont(glitch::gui::EGUI_DEFAULT_FONT which) const
{
	if (((unsigned int)which < static_cast<EGUI_DEFAULT_SIZE>(10)) && m_unk_DC[which])
		return m_unk_DC[which];
	else
		return m_unk_DC[EGDF_DEFAULT];
}

void CGUISkin::setSize(glitch::gui::EGUI_DEFAULT_SIZE which, int size)
{
	if ((unsigned int)which < static_cast<EGUI_DEFAULT_SIZE>(10))
		m_unk_58[which] = size;
}

int CGUISkin::getSize(glitch::gui::EGUI_DEFAULT_SIZE size) const
{
	if ((unsigned int)size < static_cast<EGUI_DEFAULT_SIZE>(10))
		return m_unk_58[size];
	else
		return 0;
}

void CGUISkin::setColor(glitch::gui::EGUI_DEFAULT_COLOR which, glitch::video::SColor newColor)
{
	if ((unsigned int)which < static_cast<EGUI_DEFAULT_COLOR>(21))
		m_unk_4[which] = newColor;
}

}}
