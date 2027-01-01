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

	rect.LowerRightCorner.X -= 1;
	rect.LowerRightCorner.Y -= 1;
	video::C2DDriver::draw2DRectangle(m_unk_114, getColor(EGUIDC_3_DDARK_SHADOW), rect, clip);

	rect.UpperLeftCorner.X += 1;
	rect.UpperLeftCorner.Y += 1;
	video::C2DDriver::draw2DRectangle(m_unk_114, getColor(EGUIDC_3_DSHADOW), rect, clip);

	rect.UpperLeftCorner.X += 1;
	rect.UpperLeftCorner.Y += 1;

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

		rect.LowerRightCorner.Y = rect.UpperLeftCorner.Y + 1;
		video::C2DDriver::draw2DRectangle(m_unk_114, getColor(EGUIDC_3_DSHADOW), rect, clip);

		rect.LowerRightCorner.Y = r.LowerRightCorner.Y;
		rect.LowerRightCorner.X = rect.UpperLeftCorner.X + 1;
		video::C2DDriver::draw2DRectangle(m_unk_114, getColor(EGUIDC_3_DSHADOW), rect, clip);

		rect = r;
		rect.UpperLeftCorner.X = rect.LowerRightCorner.X - 1;
		video::C2DDriver::draw2DRectangle(m_unk_114, getColor(EGUIDC_3_DHIGHLIGHT), rect, clip);

		rect = r;
		rect.UpperLeftCorner.Y = r.LowerRightCorner.Y - 1;
		rect.LowerRightCorner.Y = r.LowerRightCorner.Y;
		video::C2DDriver::draw2DRectangle(m_unk_114, getColor(EGUIDC_3_DHIGHLIGHT), rect, clip);
	}
	else
	{
		// draw deep sunken pane
		if (fillBackGround)
			video::C2DDriver::draw2DRectangle(m_unk_114, getColor(EGUIDC_3_DHIGHLIGHT), rect, clip);

		rect.LowerRightCorner.X -= 1;
		rect.LowerRightCorner.Y -= 1;
		video::C2DDriver::draw2DRectangle(m_unk_114, getColor(EGUIDC_3_DSHADOW), rect, clip);

		rect.UpperLeftCorner.X += 1;
		rect.UpperLeftCorner.Y += 1;
		video::C2DDriver::draw2DRectangle(m_unk_114, getColor(EGUIDC_3_DLIGHT), rect, clip);

		rect.LowerRightCorner.X -= 1;
		rect.LowerRightCorner.Y -= 1;
		video::C2DDriver::draw2DRectangle(m_unk_114, getColor(EGUIDC_3_DDARK_SHADOW), rect, clip);

		rect.UpperLeftCorner.X += 1;
		rect.UpperLeftCorner.Y += 1;
		video::C2DDriver::draw2DRectangle(m_unk_114, bgcolor, rect, clip);
	}
}

glitch::core::recti CGUISkin::draw3DWindowBackground(glitch::gui::IGUIElement *element, bool drawTitleBar, glitch::video::SColor titleBarColor, const glitch::core::recti &r, const glitch::core::recti *cl)
{
	if (!m_unk_114)
		return r;

	core::recti rect = r;

	rect.LowerRightCorner.Y = rect.UpperLeftCorner.Y + 1;
	video::C2DDriver::draw2DRectangle(m_unk_114, getColor(EGUIDC_3_DHIGHLIGHT), rect, cl);

	rect.LowerRightCorner.Y = r.LowerRightCorner.Y;
	rect.LowerRightCorner.X = rect.UpperLeftCorner.X + 1;
	video::C2DDriver::draw2DRectangle(m_unk_114, getColor(EGUIDC_3_DHIGHLIGHT), rect, cl);

	rect.UpperLeftCorner.X = r.LowerRightCorner.X - 1;
	rect.LowerRightCorner.X = r.LowerRightCorner.X;
	rect.UpperLeftCorner.Y = r.UpperLeftCorner.Y;
	rect.LowerRightCorner.Y = r.LowerRightCorner.Y;
	video::C2DDriver::draw2DRectangle(m_unk_114, getColor(EGUIDC_3_DDARK_SHADOW), rect, cl);

	rect.UpperLeftCorner.X -= 1;
	rect.LowerRightCorner.X -= 1;
	rect.UpperLeftCorner.Y += 1;
	rect.LowerRightCorner.Y -= 1;
	video::C2DDriver::draw2DRectangle(m_unk_114, getColor(EGUIDC_3_DSHADOW), rect, cl);

	rect.UpperLeftCorner.X = r.UpperLeftCorner.X;
	rect.UpperLeftCorner.Y = r.LowerRightCorner.Y - 1;
	rect.LowerRightCorner.Y = r.LowerRightCorner.Y;
	rect.LowerRightCorner.X = r.LowerRightCorner.X;
	video::C2DDriver::draw2DRectangle(m_unk_114, getColor(EGUIDC_3_DDARK_SHADOW), rect, cl);

	rect.UpperLeftCorner.X += 1;
	rect.LowerRightCorner.X -= 1;
	rect.UpperLeftCorner.Y -= 1;
	rect.LowerRightCorner.Y -= 1;
	video::C2DDriver::draw2DRectangle(m_unk_114, getColor(EGUIDC_3_DSHADOW), rect, cl);

	rect = r;
	rect.UpperLeftCorner.X +=1;
	rect.UpperLeftCorner.Y +=1;
	rect.LowerRightCorner.X -= 2;
	rect.LowerRightCorner.Y -= 2;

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
	rect.UpperLeftCorner.X += 2;
	rect.UpperLeftCorner.Y += 2;
	rect.LowerRightCorner.X -= 2;
	rect.LowerRightCorner.Y = rect.UpperLeftCorner.Y + getSize(EGUIDS_WINDOW_BUTTON_WIDTH) + 2;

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
		rect.UpperLeftCorner.Y -= 3;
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

	rect.LowerRightCorner.Y = rect.UpperLeftCorner.Y + 1;
	video::C2DDriver::draw2DRectangle(m_unk_114, getColor(EGUIDC_3_DHIGHLIGHT), rect, clip);

	rect.LowerRightCorner.Y = r.LowerRightCorner.Y;
	rect.LowerRightCorner.X = rect.UpperLeftCorner.X + 1;
	video::C2DDriver::draw2DRectangle(m_unk_114, getColor(EGUIDC_3_DHIGHLIGHT), rect, clip);

	rect.UpperLeftCorner.X = r.LowerRightCorner.X - 1;
	rect.LowerRightCorner.X = r.LowerRightCorner.X;
	rect.UpperLeftCorner.Y = r.UpperLeftCorner.Y;
	rect.LowerRightCorner.Y = r.LowerRightCorner.Y;
	video::C2DDriver::draw2DRectangle(m_unk_114, getColor(EGUIDC_3_DDARK_SHADOW), rect, clip);

	rect.UpperLeftCorner.X -= 1;
	rect.LowerRightCorner.X -= 1;
	rect.UpperLeftCorner.Y += 1;
	rect.LowerRightCorner.Y -= 1;
	video::C2DDriver::draw2DRectangle(m_unk_114, getColor(EGUIDC_3_DSHADOW), rect, clip);

	rect.UpperLeftCorner.X = r.UpperLeftCorner.X;
	rect.UpperLeftCorner.Y = r.LowerRightCorner.Y - 1;
	rect.LowerRightCorner.Y = r.LowerRightCorner.Y;
	rect.LowerRightCorner.X = r.LowerRightCorner.X;
	video::C2DDriver::draw2DRectangle(m_unk_114, getColor(EGUIDC_3_DDARK_SHADOW), rect, clip);

	rect.UpperLeftCorner.X += 1;
	rect.LowerRightCorner.X -= 1;
	rect.UpperLeftCorner.Y -= 1;
	rect.LowerRightCorner.Y -= 1;
	video::C2DDriver::draw2DRectangle(m_unk_114, getColor(EGUIDC_3_DSHADOW), rect, clip);

	rect = r;
	rect.UpperLeftCorner.X +=1;
	rect.UpperLeftCorner.Y +=1;
	rect.LowerRightCorner.X -= 2;
	rect.LowerRightCorner.Y -= 2;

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
		tr.LowerRightCorner.X -= 2;
		tr.LowerRightCorner.Y = tr.UpperLeftCorner.Y + 1;
		tr.UpperLeftCorner.X += 1;
		video::C2DDriver::draw2DRectangle(m_unk_114, getColor(EGUIDC_3_DHIGHLIGHT), tr, clip);
		
		// draw left highlight
		tr = frameRect;
		tr.LowerRightCorner.X = tr.UpperLeftCorner.X + 1;
		tr.UpperLeftCorner.Y += 1;
		video::C2DDriver::draw2DRectangle(m_unk_114, getColor(EGUIDC_3_DHIGHLIGHT), tr, clip);

		// draw grey background
		tr = frameRect;
		tr.UpperLeftCorner.X += 1;
		tr.UpperLeftCorner.Y += 1;
		tr.LowerRightCorner.X -= 2;
		video::C2DDriver::draw2DRectangle(m_unk_114, getColor(EGUIDC_3_DFACE), tr, clip);

		
		// draw right middle gray shadow
		tr.LowerRightCorner.X += 1;
		tr.UpperLeftCorner.X = tr.LowerRightCorner.X - 1;
		video::C2DDriver::draw2DRectangle(m_unk_114, getColor(EGUIDC_3_DSHADOW), tr, clip);

		
		tr.LowerRightCorner.X += 1;
		tr.UpperLeftCorner.X += 1;
		tr.UpperLeftCorner.Y += 1;
		video::C2DDriver::draw2DRectangle(m_unk_114, getColor(EGUIDC_3_DDARK_SHADOW), tr, clip);		
	}
	else
	{
		tr.LowerRightCorner.X -= 2;
		tr.UpperLeftCorner.Y = tr.LowerRightCorner.Y - 1;
		tr.UpperLeftCorner.X += 1;
		video::C2DDriver::draw2DRectangle(m_unk_114, getColor(EGUIDC_3_DHIGHLIGHT), tr, clip);
		
		// draw left highlight
		tr = frameRect;
		tr.LowerRightCorner.X = tr.UpperLeftCorner.X + 1;
		tr.LowerRightCorner.Y -= 1;
		video::C2DDriver::draw2DRectangle(m_unk_114, getColor(EGUIDC_3_DHIGHLIGHT), tr, clip);

		// draw grey background
		tr = frameRect;
		tr.UpperLeftCorner.X += 1;
		tr.UpperLeftCorner.Y -= 1;
		tr.LowerRightCorner.X -= 2;
		tr.LowerRightCorner.Y -= 1;
		video::C2DDriver::draw2DRectangle(m_unk_114, getColor(EGUIDC_3_DFACE), tr, clip);
		
		// draw right middle gray shadow
		tr.LowerRightCorner.X += 1;
		tr.UpperLeftCorner.X = tr.LowerRightCorner.X - 1;
		//tr.LowerRightCorner.Y -= 1;
		video::C2DDriver::draw2DRectangle(m_unk_114, getColor(EGUIDC_3_DSHADOW), tr, clip);

		
		tr.LowerRightCorner.X += 1;
		tr.UpperLeftCorner.X += 1;
		tr.LowerRightCorner.Y -= 1;
		video::C2DDriver::draw2DRectangle(m_unk_114, getColor(EGUIDC_3_DDARK_SHADOW), tr, clip);		
	}

}

void CGUISkin::draw3DButtonPaneStandard(glitch::gui::IGUIElement *element, const glitch::core::recti &r, const glitch::core::recti *clip)
{
	if (!m_unk_114)
		return;

	core::recti rect;
	rect.UpperLeftCorner.X = r.UpperLeftCorner.X;
	rect.UpperLeftCorner.Y = r.UpperLeftCorner.Y;
	rect.LowerRightCorner.X = r.LowerRightCorner.X;
	rect.LowerRightCorner.Y = r.LowerRightCorner.Y;

	if ( m_type == EGUIST_BURNING )
	{
		rect.UpperLeftCorner.X -= 1;
		rect.UpperLeftCorner.Y -= 1;
		rect.LowerRightCorner.X += 1;
		rect.LowerRightCorner.Y += 1;
		draw3DSunkenPane(element,
					getColor( EGUIDC_WINDOW ).getInterpolated( video::SColor(255, 255, 255, 255), 0.9f )
					,false, true, rect, clip);
		return;
	}

	video::C2DDriver::draw2DRectangle(m_unk_114, getColor(EGUIDC_3_DDARK_SHADOW), rect, clip);

	rect.LowerRightCorner.X -= 1;
	rect.LowerRightCorner.Y -= 1;
	video::C2DDriver::draw2DRectangle(m_unk_114, getColor(EGUIDC_3_DHIGHLIGHT), rect, clip);

	rect.UpperLeftCorner.X += 1;
	rect.UpperLeftCorner.Y += 1;
	video::C2DDriver::draw2DRectangle(m_unk_114, getColor(EGUIDC_3_DSHADOW), rect, clip);

	rect.LowerRightCorner.X -= 1;
	rect.LowerRightCorner.Y -= 1;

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
			tr.UpperLeftCorner.Y += tabHeight + 2;
			tr.LowerRightCorner.X = tr.UpperLeftCorner.X + 1;
			video::C2DDriver::draw2DRectangle(m_unk_114, getColor(EGUIDC_3_DHIGHLIGHT), tr, clip);

			
			// draw right shadow
			tr.UpperLeftCorner.X = rect.LowerRightCorner.X - 1;
			tr.LowerRightCorner.X = tr.UpperLeftCorner.X + 1;
			video::C2DDriver::draw2DRectangle(m_unk_114, getColor(EGUIDC_3_DSHADOW), tr, clip);

			// draw lower shadow
			tr = rect;
			tr.UpperLeftCorner.Y = tr.LowerRightCorner.Y - 1;
			video::C2DDriver::draw2DRectangle(m_unk_114, getColor(EGUIDC_3_DSHADOW), tr, clip);
			
		}
		else
		{
			// draw left hightlight
			tr.LowerRightCorner.Y -= tabHeight + 2;
			tr.LowerRightCorner.X = tr.UpperLeftCorner.X + 1;
			video::C2DDriver::draw2DRectangle(m_unk_114, getColor(EGUIDC_3_DHIGHLIGHT), tr, clip);
			
			// draw right shadow
			tr.UpperLeftCorner.X = rect.LowerRightCorner.X - 1;
			tr.LowerRightCorner.X = tr.UpperLeftCorner.X + 1;
			video::C2DDriver::draw2DRectangle(m_unk_114, getColor(EGUIDC_3_DSHADOW), tr, clip);
			
			// draw lower shadow
			tr = rect;
			tr.LowerRightCorner.Y = tr.UpperLeftCorner.Y + 1;
			video::C2DDriver::draw2DRectangle(m_unk_114, getColor(EGUIDC_3_DHIGHLIGHT), tr, clip);
			
		}
	}

	if (background)
	{
		
		if ( alignment == EGUIA_UPPER_LEFT )
		{
			tr = rect;
			tr.UpperLeftCorner.Y += tabHeight + 2;
			tr.LowerRightCorner.X -= 1;
			tr.UpperLeftCorner.X += 1;
			tr.LowerRightCorner.Y -= 1;
		}
		else
		{
			tr = rect;
			tr.UpperLeftCorner.X += 1;
			tr.UpperLeftCorner.Y -= 1;
			tr.LowerRightCorner.X -= 1;
			tr.LowerRightCorner.Y -= tabHeight + 2;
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

void CGUISkin::draw3DToolBar(glitch::gui::IGUIElement *element, const glitch::core::recti &r, const glitch::core::recti *clip)
{
	if (!m_unk_114)
		return;

	core::recti rect = r;

	rect.UpperLeftCorner.X = r.UpperLeftCorner.X;
	rect.UpperLeftCorner.Y = r.LowerRightCorner.Y - 1;
	rect.LowerRightCorner.Y = r.LowerRightCorner.Y;
	rect.LowerRightCorner.X = r.LowerRightCorner.X;
	video::C2DDriver::draw2DRectangle(m_unk_114, getColor(EGUIDC_3_DSHADOW), rect, clip);

	rect = r;
	rect.LowerRightCorner.Y -= 1;

	if (!m_unk_118)
	{
		video::C2DDriver::draw2DRectangle(m_unk_114, getColor(EGUIDC_3_DFACE), rect, clip);
	}
	else
	if ( m_type == EGUIST_BURNING )
	{
		video::SColor c1 = getColor(EGUIDC_3_DFACE);
		video::SColor c2 = getColor(EGUIDC_3_DSHADOW);
		c1.Alpha |= 0xF0;
		c2.Alpha |= 0xF0;

		rect.LowerRightCorner.Y += 1;
		video::C2DDriver::draw2DRectangle(m_unk_114, rect, c1, c2, c1, c2, clip);
	}
	else
	{
		const video::SColor c1 = getColor(EGUIDC_3_DFACE);
		const video::SColor c2 = getColor(EGUIDC_3_DSHADOW);
		video::C2DDriver::draw2DRectangle(m_unk_114, rect, c1, c1, c2, c2, clip);
	}
}

CGUISkin::CGUISkin(glitch::gui::EGUI_SKIN_TYPE type, glitch::video::IVideoDriver *driver)
: m_spriteBank(0), m_unk_114(driver), m_type(type)
{

	if (	(m_type == EGUIST_WINDOWS_CLASSIC) |
			(m_type == EGUIST_WINDOWS_METALLIC)
		)
	{
		m_unk_4[EGUIDC_3_DDARK_SHADOW]   = video::SColor(101,50,50,50);
		m_unk_4[EGUIDC_3_DSHADOW]        = video::SColor(101,130,130,130);
		m_unk_4[EGUIDC_3_DFACE]          = video::SColor(101,210,210,210);
		m_unk_4[EGUIDC_3_DHIGHLIGHT]    = video::SColor(101,255,255,255);
		m_unk_4[EGUIDC_3_DLIGHT]         =	video::SColor(101,210,210,210);
		m_unk_4[EGUIDC_ACTIVE_BORDER]    = video::SColor(101,16,14,115);
		m_unk_4[EGUIDC_ACTIVE_CAPTION]   = video::SColor(200,255,255,255);
		m_unk_4[EGUIDC_APP_WORKSPACE]    = video::SColor(101,100,100,100);
		m_unk_4[EGUIDC_BUTTON_TEXT]      = video::SColor(240,10,10,10);
		m_unk_4[EGUIDC_GRAY_TEXT]        = video::SColor(240,130,130,130);
		m_unk_4[EGUIDC_HIGHLIGHT]       = video::SColor(101,8,36,107);
		m_unk_4[EGUIDC_HIGHLIGHT_TEXT]  = video::SColor(240,255,255,255);
		m_unk_4[EGUIDC_INACTIVE_BORDER]  = video::SColor(101,165,165,165);
		m_unk_4[EGUIDC_INACTIVE_CAPTION] = video::SColor(101,210,210,210);
		m_unk_4[EGUIDC_TOOL_TIP]          = video::SColor(200,0,0,0);
		m_unk_4[EGUIDC_TOOL_TIP_BACKGROUND]= video::SColor(200,255,255,225);
		m_unk_4[EGUIDC_SCROLL_BAR]        = video::SColor(101,230,230,230);
		m_unk_4[EGUIDC_WINDOW]           = video::SColor(101,255,255,255);
		m_unk_4[EGUIDC_WINDOW_SYMBOL]    = video::SColor(200,10,10,10);
		m_unk_4[EGUIDC_ICON]             = video::SColor(200,255,255,255);
		m_unk_4[EGUIDC_ICON_HIGHLIGHT]  = video::SColor(200,8,36,107);

		m_unk_58[EGUIDS_SCROLL_BAR_SIZE] = 14;
		m_unk_58[EGUIDS_MENU_HEIGHT] = 30;
		m_unk_58[EGUIDS_WINDOW_BUTTON_WIDTH] = 15;
		m_unk_58[EGUIDS_CHECK_BOX_WIDTH] = 18;
		m_unk_58[EGUIDS_MESSAGE_BOX_WIDTH] = 500;
		m_unk_58[EGUIDS_MESSAGE_BOX_HEIGHT] = 200;
		m_unk_58[EGUIDS_BUTTON_WIDTH] = 80;
		m_unk_58[EGUIDS_BUTTON_HEIGHT] = 30;
	
		m_unk_58[EGUIDS_TEXT_DISTANCE_X] = 2;
		m_unk_58[EGUIDS_TEXT_DISTANCE_Y] = 0;
	}
	else
	{
		//0x80a6a8af
		m_unk_4[EGUIDC_3_DDARK_SHADOW] =	video::SColor(0x60, 0x76, 0x79, 0x82);
		//Colors[EGDC_3D_FACE]		=	0xc0c9ccd4;		// tab background
		m_unk_4[EGUIDC_3_DFACE]		=	video::SColor(0xc0, 0xcb, 0xd2, 0xd9);		// tab background
		m_unk_4[EGUIDC_3_DSHADOW]		=	video::SColor(0x50, 0xe4, 0xe8, 0xf1);		// tab background, and left-top highlight
		m_unk_4[EGUIDC_3_DHIGHLIGHT]	=	video::SColor(0x40, 0xc7, 0xcc, 0xdc);	
		m_unk_4[EGUIDC_3_DLIGHT]		=	video::SColor(0x80, 0x2e, 0x31, 0x3a);
		m_unk_4[EGUIDC_ACTIVE_BORDER]	=	video::SColor(0x80, 0x40, 0x40, 0x40);		// window title
		m_unk_4[EGUIDC_ACTIVE_CAPTION] =	video::SColor(0xf0, 0xd0, 0xd0, 0xd0);
		m_unk_4[EGUIDC_APP_WORKSPACE]	=	video::SColor(0xc0, 0x64, 0x64, 0x64);		// unused
		m_unk_4[EGUIDC_BUTTON_TEXT]	=	video::SColor(0xd0, 0x16, 0x16, 0x16);
		m_unk_4[EGUIDC_GRAY_TEXT]		=	video::SColor(0x3c, 0x14, 0x14, 0x14);
		m_unk_4[EGUIDC_HIGHLIGHT]		=	video::SColor(0x6c, 0x60, 0x60, 0x60);
		m_unk_4[EGUIDC_HIGHLIGHT_TEXT]=	video::SColor(0xd0, 0xe0, 0xe0, 0xe0);
		m_unk_4[EGUIDC_INACTIVE_BORDER]=	video::SColor(0xf0, 0xa5, 0xa5, 0xa5);
		m_unk_4[EGUIDC_INACTIVE_CAPTION]=	video::SColor(0xf0, 0xd2, 0xd2, 0xd2);
		m_unk_4[EGUIDC_TOOL_TIP]		=	video::SColor(0xf0, 0x0f, 0x20, 0x33);
		m_unk_4[EGUIDC_TOOL_TIP_BACKGROUND]=video::SColor(192, 203, 210, 217);
		m_unk_4[EGUIDC_SCROLL_BAR]		=	video::SColor(0xf0, 0xe0, 0xe0, 0xe0);
		m_unk_4[EGUIDC_WINDOW]			=	video::SColor(0xf0, 0xf0, 0xf0, 0xf0);
		m_unk_4[EGUIDC_WINDOW_SYMBOL]	=	video::SColor(0xd0, 0x16, 0x16, 0x16);
		m_unk_4[EGUIDC_ICON]			=	video::SColor(0xd0, 0x16, 0x16, 0x16);
		m_unk_4[EGUIDC_ICON_HIGHLIGHT]=	video::SColor(0xd0, 0x60, 0x60, 0x60);

		m_unk_58[EGUIDS_SCROLL_BAR_SIZE] = 14;
		m_unk_58[EGUIDS_MENU_HEIGHT] = 48;
		m_unk_58[EGUIDS_WINDOW_BUTTON_WIDTH] = 15;
		m_unk_58[EGUIDS_CHECK_BOX_WIDTH] = 18;
		m_unk_58[EGUIDS_MESSAGE_BOX_WIDTH] = 500;
		m_unk_58[EGUIDS_MESSAGE_BOX_HEIGHT] = 200;
		m_unk_58[EGUIDS_BUTTON_WIDTH] = 80;
		m_unk_58[EGUIDS_BUTTON_HEIGHT] = 30;

		m_unk_58[EGUIDS_TEXT_DISTANCE_X] = 3;
		m_unk_58[EGUIDS_TEXT_DISTANCE_Y] = 2;
	}

	m_unk_F4[EGUIDT_MESSAGE_BOX_OKAY] = L"OK";
	m_unk_F4[EGUIDT_MESSAGE_BOX_CANCEL] = L"Cancel";
	m_unk_F4[EGUIDT_MESSAGE_BOX_YES] = L"Yes";
	m_unk_F4[EGUIDT_MESSAGE_BOX_NO] = L"No";
	m_unk_F4[EGUIDT_WINDOW_BUTTON_CLOSE] = L"Close";
	m_unk_F4[EGUIDT_WINDOW_BUTTON_RESTORE] = L"Restore";
	m_unk_F4[EGUIDT_WINDOW_BUTTON_MINIMIZE] = L"Minimize";
	m_unk_F4[EGUIDT_WINDOW_BUTTON_MAXIMIZE] = L"Maximize";

	m_unk_80[EGUIDI_WINDOW_MAXIMIZE] = 225;
	m_unk_80[EGUIDI_WINDOW_RESTORE] = 226;
	m_unk_80[EGUIDI_WINDOW_CLOSE] = 227;
	m_unk_80[EGUIDI_WINDOW_MINIMIZE] = 228;
	m_unk_80[EGUIDI_CURSOR_UP] = 229;
	m_unk_80[EGUIDI_CURSOR_DOWN] = 230;
	m_unk_80[EGUIDI_CURSOR_LEFT] = 231;
	m_unk_80[EGUIDI_CURSOR_RIGHT] = 232;
	m_unk_80[EGUIDI_MENU_MORE] = 232;
	m_unk_80[EGUIDI_CHECK_BOX_CHECKED] = 233;
	m_unk_80[EGUIDI_DROP_DOWN] = 234;
	m_unk_80[EGUIDI_SMALL_CURSOR_UP] = 235;
	m_unk_80[EGUIDI_SMALL_CURSOR_DOWN] = 236;
	m_unk_80[EGUIDI_RADIO_BUTTON_CHECKED] = 237;
	m_unk_80[EGUIDI_MORE_LEFT] = 238;
	m_unk_80[EGUIDI_MORE_RIGHT] = 239;
	m_unk_80[EGUIDI_MORE_UP] = 240;
	m_unk_80[EGUIDI_MORE_DOWN] = 241;
	m_unk_80[EGUIDI_WINDOW_RESIZE] = 242;
	m_unk_80[EGUIDI_EXPAND] = 243;
	m_unk_80[EGUIDI_COLLAPSE] = 244;

	m_unk_80[EGUIDI_FILE] = 245;
	m_unk_80[EGUIDI_DIRECTORY] = 246;

	for (unsigned int i=0; i<EGDF_COUNT; ++i)
		m_unk_DC[i] = 0;

	m_unk_118 = (m_type == EGUIST_WINDOWS_METALLIC) ||
				  (m_type == EGUIST_BURNING) ;
}

EGUI_SKIN_TYPE IGUISkin::getType() const
{
    return EGUIST_UNKNOWN;
}

IGUISkin::~IGUISkin()
{
}

}}
