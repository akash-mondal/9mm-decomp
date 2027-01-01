// Copyright (C) 2002-2008 Nikolaus Gebhardt
// This file is part of the "Irrlicht Engine", version 1.5. It is altered: changed as in the engine of the game.
// For conditions of distribution and use, see copyright notice in irrlicht.h

#include "glitch/gui/CGUIColorSelectDialog.h"
#include "glitch/video/pixel_format/detail.h"
#include "glitch/video/CTextureManager.h"
#include "glitch/video/CImage.h"
#include "glitch/gui/IGUIColorSelectDialog.h"
#include "glitch/gui/IGUIElement.h"
#include "glitch/gui/IGUIEnvironment.h"
#include "glitch/gui/IGUIFont.h"
#include "glitch/gui/IGUISkin.h"
#include "glitch/video/IVideoDriver.h"
#include "glitch/video/SColor.h"
#include "glitch/video/SColorHSL.h"
#include "glitch/SEvent.h"
#include "glitch/irrEnums.h"
#include "glitch/irrNames.h"
#include "glitch/irrString.h"
#include "functions.h"
#include "globals.h"

namespace glitch { namespace gui {

namespace {

const unsigned int CREATE_MIP_MAPS = 0x10; // option of the video driver

inline unsigned int toA8R8G8B8(const video::SColor &color)
{
	unsigned char bytes[4];
	bytes[0] = color.Alpha;
	bytes[1] = color.Red;
	bytes[2] = color.Green;
	bytes[3] = color.Blue;
	return *reinterpret_cast<const unsigned int *>(bytes);
}

}

// inline in the headers of the original
HEADER_INLINE IGUIColorSelectDialog::IGUIColorSelectDialog(IGUIEnvironment *environment, IGUIElement *parent, int id, core::recti rectangle)
	: IGUIElement(EGUIET_COLOR_SELECT_DIALOG, environment, parent, id, rectangle)
{
}

HEADER_INLINE IGUIColorSelectDialog::~IGUIColorSelectDialog()
{
}

const int CSD_WIDTH = 350;
const int CSD_HEIGHT = 300;
struct sTemplate
{
	const wchar_t *pre;
	const wchar_t *init;
	const wchar_t *pos;
	int x, y;
	int range_down ,range_up;
};
static const sTemplate Template [] =
{
	{ L"A:", L"0", 0,20,165, 0, 255 },
	{ L"R:", L"0", 0,20,205, 0, 255 },
	{ L"G:", L"0", 0,20,230, 0, 255 },
	{ L"B:", L"0", 0,20,255, 0, 255 },
	{ L"H:", L"0", L"Â°",180,205, 0, 360 },
	{ L"S:", L"0", L"%",180,230, 0, 100 },
	{ L"L:", L"0", L"%",180,255, 0, 100 },
};

FORCE_INLINE void CGUIColorSelectDialog::sendSelectedEvent()
{
	SEvent event;
	event.m_unk_0 = EET_GUI_EVENT;
	event.m_iguiElement = this;
	event.m_cguiModalScreen = 0;
	event.m_unk_10 = EGET_FILE_SELECTED;
	m_iguiElement->onEvent(event);
}

FORCE_INLINE void CGUIColorSelectDialog::sendCancelEvent()
{
	SEvent event;
	event.m_unk_0 = EET_GUI_EVENT;
	event.m_iguiElement = this;
	event.m_cguiModalScreen = 0;
	event.m_unk_10 = EGET_FILE_CHOOSE_DIALOG_CANCELLED;
	m_iguiElement->onEvent(event);
}

CGUIColorSelectDialog::~CGUIColorSelectDialog()
{
	if (m_unk_C8)
		m_unk_C8->drop();

	if (m_unk_CC)
		m_unk_CC->drop();

	if (m_unk_D0)
		m_unk_D0->drop();

	for ( unsigned int i = 0; i != m_unk_D4.size ();++i )
	{
		m_unk_D4[i].m_edit->drop();
		m_unk_D4[i].m_scrollbar->drop();
	}

	if (m_cguiImage)
		m_cguiImage->drop();
}

void CGUIColorSelectDialog::draw()
{
	if (!m_visible)
		return;

	IGUISkin* skin = m_cguiEnvironment->getSkin();
	core::recti rect = m_unk_24;
	rect = skin->draw3DWindowBackground(this, true, skin->getColor(EGUIDC_ACTIVE_BORDER),
		rect, &m_unk_34);

	if (m_text.size())
	{
		rect.UpperLeftCorner.X += 2;
		rect.LowerRightCorner.X -= skin->getSize(EGUIDS_WINDOW_BUTTON_WIDTH) + 5;

		IGUIFont* font = skin->getFont(EGDF_WINDOW);
		if (font)
			font->draw(m_text.c_str(), rect, skin->getColor(EGUIDC_ACTIVE_CAPTION), false, true,
			&m_unk_34);
	}
	IGUIElement::draw();
}

void CGUIColorSelectDialog::buildColorRing(const glitch::core::dimension2di &dim, int supersample, glitch::video::SColor borderColor)
{
	boost::intrusive_ptr<video::CImage> RawTexture;
	core::dimension2d<int> d __attribute__((aligned(8)));
	d.Width = dim.Width * supersample;
	d.Height = dim.Height * supersample;
	RawTexture = new video::CImage(video::EPF_A8_R8_G8_B8, d);

	RawTexture->fill ( video::SColor(0, 128, 128, 128) );

	unsigned char *data = reinterpret_cast<unsigned char *>(RawTexture->m_unk_8);
	const unsigned int pitch = RawTexture->m_unk_18;

	const int radiusOut = ( d.Width / 2 ) - 4;
	const int fullR2 = radiusOut * radiusOut;

	video::SColorHSL hsl;
	video::SColor rgb;
	rgb.setAlpha(255);
	rgb.setRed(0);
	rgb.setGreen(0);
	rgb.setBlue(0);
	hsl.m_unk_8 = 0.5f;
	hsl.m_unk_4 = 1.f;

	const video::pixel_format::detail::SPixelFormatDescription &format = video::pixel_format::detail::PFDTable[video::EPF_A8_R8_G8_B8];
	const unsigned int alphaMask = format.Masks[3];
	const unsigned int alphaShift = format.Shifts[3];

	core::position2d<int> p;
	unsigned int *dst;
	for ( p.Y = -radiusOut;  p.Y <= radiusOut;  p.Y += 1  )
	{
		int y2 = p.Y * p.Y;

		dst = (unsigned int*) ( (unsigned char* ) data + ( ( 4 + p.Y + radiusOut ) * pitch ) + (4 << 2 ) );

		for (	p.X = -radiusOut; p.X <= radiusOut; p.X += 1, dst += 1 )
		{
			int r2 = y2 + ( p.X * p.X );

			int testa = r2 - fullR2;

			if ( testa < 0 )
			{
				const float r = sqrtf((float) r2);
				const float xn = -p.X * core::reciprocal(r);

				hsl.m_unk_0 = acosf(xn);
				if ( p.Y > 0 )
					hsl.m_unk_0 = (2.f * core::PI ) - hsl.m_unk_0;

				hsl.m_unk_0 -= core::PI / 2.f;

				const float rTest = r / radiusOut;
				if ( rTest >= 0.5f )
				{
					hsl.m_unk_8 = 0.5f;
					hsl.m_unk_4 = 1.f;
					hsl.toRGB(rgb);
					*dst = toA8R8G8B8(rgb);
				}

				if ( rTest >= 0.5f && rTest <= 0.55f )
				{
					unsigned int alpha = (int) ( (rTest - 0.5f ) * ( 255.f / 0.05f ) );
					*dst = (*dst & ~alphaMask) | (alpha << alphaShift);
				}

				if ( rTest >= 0.95f )
				{
					unsigned int alpha = (int) ( (rTest - 0.95f ) * ( 255.f / 0.05f ) );
					alpha = 255 - alpha;
					*dst = (*dst & ~alphaMask) | (alpha << alphaShift);
				}
			}
		}
	}

	boost::intrusive_ptr<video::CImage> filter(supersample > 1 ? new video::CImage(video::EPF_A8_R8_G8_B8, dim) : 0);
	if ( supersample > 1 )
	{
		RawTexture->copyToScalingBoxFilter(filter, 0);
		RawTexture = filter;
	}

	video::IVideoDriver* driver = m_cguiEnvironment->getVideoDriver();

	const bool generateMipLevels = (driver->m_unk_60 & CREATE_MIP_MAPS) != 0;
	driver->setOption(CREATE_MIP_MAPS, false);

	m_unk_E4 = driver->m_textureManager->addTexture("#colorring", RawTexture, true, static_cast<video::E_TEXTURE_LAYOUT>(0));

	driver->setOption(CREATE_MIP_MAPS, generateMipLevels);
}

CGUIColorSelectDialog::CGUIColorSelectDialog(const wchar_t *title, glitch::gui::IGUIEnvironment *environment, glitch::gui::IGUIElement *parent, int id)
: IGUIColorSelectDialog(environment, parent, id,
		core::recti((parent->getAbsolutePosition().getWidth()-CSD_WIDTH)/2,
			(parent->getAbsolutePosition().getHeight()-CSD_HEIGHT)/2,
			(parent->getAbsolutePosition().getWidth()-CSD_WIDTH)/2+CSD_WIDTH,
			(parent->getAbsolutePosition().getHeight()-CSD_HEIGHT)/2+CSD_HEIGHT)),
	m_unk_C4(false)
{

	m_text = title;

	IGUISkin* skin = m_cguiEnvironment->getSkin();

	const int buttonw = environment->getSkin()->getSize(EGUIDS_WINDOW_BUTTON_WIDTH);
	const int posx = m_unk_14.getWidth() - buttonw - 4;

	m_unk_C8 = m_cguiEnvironment->addButton(core::recti(posx, 3, posx + buttonw, 3 + buttonw),
		this, -1, L"", skin ? skin->getDefaultText(EGUIDT_WINDOW_BUTTON_CLOSE) : L"Close");
	if (skin && skin->getSpriteBank())
	{
		m_unk_C8->setSpriteBank(skin->getSpriteBank());
		m_unk_C8->setSprite(EGUIBS_0, skin->getIcon(EGUIDI_WINDOW_CLOSE), skin->getColor(EGUIDC_WINDOW_SYMBOL));
		m_unk_C8->setSprite(static_cast<EGUI_BUTTON_STATE>(1), skin->getIcon(EGUIDI_WINDOW_CLOSE), skin->getColor(EGUIDC_WINDOW_SYMBOL));
	}
	m_unk_C8->setSubElement(true);
	m_unk_C8->setTabStop(false);
	m_unk_C8->setAlignment(EGUIA_LOWER_RIGHT, EGUIA_LOWER_RIGHT, EGUIA_UPPER_LEFT, EGUIA_UPPER_LEFT);
	m_unk_C8->grab();

	m_unk_CC = m_cguiEnvironment->addButton(
		core::recti(m_unk_14.getWidth()-80, 30, m_unk_14.getWidth()-10, 50),
		this, -1, skin ? skin->getDefaultText(EGUIDT_MESSAGE_BOX_OKAY) : L"OK");
	m_unk_CC->setSubElement(true);
	m_unk_CC->setAlignment(EGUIA_LOWER_RIGHT, EGUIA_LOWER_RIGHT, EGUIA_UPPER_LEFT, EGUIA_UPPER_LEFT);
	m_unk_CC->grab();

	m_unk_D0 = m_cguiEnvironment->addButton(
		core::recti(m_unk_14.getWidth()-80, 55, m_unk_14.getWidth()-10, 75),
		this, -1, skin ? skin->getDefaultText(EGUIDT_MESSAGE_BOX_CANCEL) : L"Cancel");
	m_unk_D0->setSubElement(true);
	m_unk_D0->setAlignment(EGUIA_LOWER_RIGHT, EGUIA_LOWER_RIGHT, EGUIA_UPPER_LEFT, EGUIA_UPPER_LEFT);
	m_unk_D0->grab();

	core::recti r;

	video::IVideoDriver* driver = m_cguiEnvironment->getVideoDriver();
	m_unk_E4 = driver->m_textureManager->getTexture("#colorring", static_cast<const char *>(0));
	if ( 0 == m_unk_E4 )
	{
		buildColorRing(core::dimension2d<int>(128, 128), 1,
			m_cguiEnvironment->getSkin()->getColor(EGUIDC_3_DSHADOW));
	}

	r.UpperLeftCorner.X = 20;
	r.UpperLeftCorner.Y = 20;

	m_cguiImage = m_cguiEnvironment->addImage(m_unk_E4, core::position2d<int>(r.UpperLeftCorner.X, r.UpperLeftCorner.Y), true, this);
	m_cguiImage->setSubElement(true);
	m_cguiImage->grab();

	for ( unsigned int i = 0; i != sizeof (Template) / sizeof ( sTemplate ); ++i )
	{
		if ( Template[i].pre )
		{
			r.UpperLeftCorner.X = Template[i].x;
			r.UpperLeftCorner.Y = Template[i].y;
			r.LowerRightCorner.X = r.UpperLeftCorner.X + 15;
			r.LowerRightCorner.Y = r.UpperLeftCorner.Y + 20;
			IGUIElement *t = m_cguiEnvironment->addStaticText(Template[i].pre, r, false, false, this);
			t->setSubElement(true);
		}

		if ( Template[i].pos )
		{
			r.UpperLeftCorner.X = Template[i].x + 52;
			r.UpperLeftCorner.Y = Template[i].y;
			r.LowerRightCorner.X = r.UpperLeftCorner.X + 15;
			r.LowerRightCorner.Y = r.UpperLeftCorner.Y + 20;
			IGUIElement *t = m_cguiEnvironment->addStaticText( Template[i].pos, r, false, false, this);
			t->setSubElement(true);
		}

		SBatteryItem item;

		r.UpperLeftCorner.X = Template[i].x + 15;
		r.UpperLeftCorner.Y = Template[i].y;
		r.LowerRightCorner.X = r.UpperLeftCorner.X + 35;
		r.LowerRightCorner.Y = r.UpperLeftCorner.Y + 20;

		item.m_edit = m_cguiEnvironment->addEditBox( Template[i].init, r, true, this);
		item.m_edit->setSubElement(true);
		item.m_edit->grab();

		r.UpperLeftCorner.X = Template[i].x + 70;
		r.UpperLeftCorner.Y = Template[i].y + 4;
		r.LowerRightCorner.X = r.UpperLeftCorner.X + 60;
		r.LowerRightCorner.Y = r.UpperLeftCorner.Y + 12;

		item.m_scrollbar = m_cguiEnvironment->addScrollBar(true, r, this);
		item.m_scrollbar->grab ();
		item.m_scrollbar->setSubElement(true);
		item.m_scrollbar->setMax ( Template[i].range_up - Template[i].range_down );
		item.m_scrollbar->setSmallStep ( 1 );

		m_unk_D4.push_back ( item );
	}

	bringToFront(m_unk_D0);
	bringToFront(m_unk_CC);
}

bool CGUIColorSelectDialog::onEvent(const glitch::SEvent &event)
{
	if (m_enabled)
	{
		switch(event.m_unk_0)
		{
			case EET_GUI_EVENT:
			switch(event.m_unk_10)
			{
				case EGET_SCROLL_BAR_CHANGED:
				{
					
					for ( unsigned int i = 0; i != m_unk_D4.size(); ++i )
					{
						SBatteryItem &item = m_unk_D4[i];
						if ( event.m_iguiElement == item.m_scrollbar )
						{
							const int value = item.m_scrollbar->getPos() + Template[i].range_down;
							const core::stringw text = core::int2stringw(value);
							m_unk_D4[i].m_edit->setText(text.c_str());
						}
					}
					return true;
				}

			case EGET_ELEMENT_FOCUS_LOST:
				m_unk_C4 = false;
				break;
			case EGET_BUTTON_CLICKED:
				if (event.m_iguiElement == m_unk_C8 ||
					event.m_iguiElement == m_unk_D0)
				{
					sendCancelEvent();
					remove();
					return true;
				}
				else
				if (event.m_iguiElement == m_unk_CC)
				{
					sendSelectedEvent();
					remove();
					return true;
				}
				break;

			case EGET_LISTBOX_CHANGED:
			case EGET_LISTBOX_SELECTED_AGAIN:
			default:
				break;
			}
			break;
		case EET_MOUSE_INPUT_EVENT:
			switch(event.m_mouseEvent)
			{
			case EMIE_LMOUSE_PRESSED_DOWN:
				DragStart.X = event.m_mouseX;
				DragStart.Y = event.m_mouseY;
				m_unk_C4 = true;
				m_cguiEnvironment->setFocus(this);
				return true;
			case EMIE_LMOUSE_LEFT_UP:
				m_unk_C4 = false;
				m_cguiEnvironment->removeFocus(this);
				return true;
			case EMIE_MOUSE_MOVED:
				if (m_unk_C4)
				{
					if (m_iguiElement)
						if (event.m_mouseX < m_iguiElement->getAbsolutePosition().UpperLeftCorner.X +1 ||
							event.m_mouseY < m_iguiElement->getAbsolutePosition().UpperLeftCorner.Y +1 ||
							event.m_mouseX > m_iguiElement->getAbsolutePosition().LowerRightCorner.X -1 ||
							event.m_mouseY > m_iguiElement->getAbsolutePosition().LowerRightCorner.Y -1)

							return true;

					move(core::position2d<int>(event.m_mouseX - DragStart.X, event.m_mouseY - DragStart.Y));
					DragStart.X = event.m_mouseX;
					DragStart.Y = event.m_mouseY;
					return true;
				}
			default:
				break;
			}
		default:
			break;
		}
	}

	return IGUIElement::onEvent(event);
}

}}
