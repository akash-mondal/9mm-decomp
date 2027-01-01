#include "glitch/ps/PSConstants.h"
#include "glitch/gui/CGUIMessageBox.h"
#include "glitch/gui/CGUIWindow.h"
#include "glitch/io/IAttributes.h"
#include "glitch/gui/IGUIElement.h"
#include "glitch/gui/IGUIEnvironment.h"
#include "glitch/gui/IGUISkin.h"
#include "glitch/io/SAttributeReadWriteOptions.h"
#include "glitch/SEvent.h"
#include "glitch/irrEnums.h"
#include "glitch/irrNames.h"
#include "glitch/irrString.h"
#include "glitch/gui/IGUIStaticText.h"
#include "glitch/gui/IGUIButton.h"



namespace glitch {
namespace gui {
CGUIMessageBox::~CGUIMessageBox()
{
	if (m_cguiStaticText)
		m_cguiStaticText->drop();

	if (m_okButton)
		m_okButton->drop();

	if (m_cancelButton)
		m_cancelButton->drop();

	if (m_yesButton)
		m_yesButton->drop();

	if (m_cguiButton)
		m_cguiButton->drop();
}
}
}

namespace glitch {
namespace gui {
void CGUIMessageBox::deserializeAttributes(glitch::io::IAttributes *in, glitch::io::SAttributeReadWriteOptions *options)
{
	m_unk_E8 = 0;

	m_unk_E8  = in->getBool("OkayButton")  ? EMBF_OK     : 0;
	m_unk_E8 |= in->getBool("CancelButton")? EMBF_CANCEL : 0;
	m_unk_E8 |= in->getBool("YesButton")   ? EMBF_YES    : 0;
	m_unk_E8 |= in->getBool("NoButton")    ? EMBF_NO     : 0;

	m_messageText = in->getStringW("MessageText").c_str();

	CGUIWindow::deserializeAttributes(in,options);

	refreshControls();
}
}
}

namespace glitch {
namespace gui {
CGUIMessageBox::CGUIMessageBox(glitch::gui::IGUIEnvironment *environment, const wchar_t *caption, const wchar_t *text, int flags, glitch::gui::IGUIElement *parent, int id, glitch::core::recti rectangle)
: CGUIWindow(environment, parent, id, rectangle),
	m_okButton(0), m_cancelButton(0), m_yesButton(0), m_cguiButton(0), m_cguiStaticText(0),
	m_unk_E8(flags), m_messageText(text), m_unk_F0(false)
{

	// set element type
	m_unk_B8 = EGUIET_MESSAGE_BOX;

	// remove focus
	m_cguiEnvironment->setFocus(0);

	// remove buttons

	getMaximizeButton()->remove();
	getMinimizeButton()->remove();

	if (caption)
		setText(caption);

	m_cguiEnvironment->setFocus(this);

	refreshControls();
}
}
}

namespace glitch {
namespace gui {
void CGUIMessageBox::serializeAttributes(glitch::io::IAttributes *out, glitch::io::SAttributeReadWriteOptions *options) const
{
	CGUIWindow::serializeAttributes(out,options);

	out->addBool	("OkayButton",		(m_unk_E8 & EMBF_OK)	!= 0 );
	out->addBool	("CancelButton",	(m_unk_E8 & EMBF_CANCEL)	!= 0 );
	out->addBool	("YesButton",		(m_unk_E8 & EMBF_YES)	!= 0 );
	out->addBool	("NoButton",		(m_unk_E8 & EMBF_NO)	!= 0 );

	out->addString	("MessageText",		m_messageText.c_str());
}
}
}

namespace glitch {
namespace gui {
void CGUIMessageBox::refreshControls()
{
	const IGUISkin* skin = m_cguiEnvironment->getSkin();
	IGUIElement* focusMe = 0;

	const int buttonHeight = skin->getSize(EGUIDS_BUTTON_HEIGHT);
	const int buttonWidth = skin->getSize(EGUIDS_BUTTON_WIDTH);
	const int titleHeight = skin->getSize(EGUIDS_WINDOW_BUTTON_WIDTH)+2;
	const int buttonDistance = skin->getSize(EGUIDS_WINDOW_BUTTON_WIDTH);

	// add static multiline text

	core::dimension2d<int> dim(m_unk_34.getWidth() - buttonWidth,
		m_unk_34.getHeight() - (buttonHeight * 3));
	const core::position2d<int> pos((m_unk_34.getWidth() - dim.Width) / 2,
		buttonHeight / 2 + titleHeight);

	if (!m_cguiStaticText)
	{
		m_cguiStaticText = m_cguiEnvironment->addStaticText(m_messageText.c_str(),
						core::recti(pos, dim), false, false, this);
		m_cguiStaticText->setWordWrap(true);
		m_cguiStaticText->setSubElement(true);
		m_cguiStaticText->grab();
	}
	else
	{
		m_cguiStaticText->setRelativePosition(core::recti(pos, dim));
		m_cguiStaticText->setText(m_messageText.c_str());
	}

	// adjust static text height

	const int textHeight = m_cguiStaticText->getTextHeight();
	core::recti tmp = m_cguiStaticText->getRelativePosition();
	tmp.LowerRightCorner.Y = tmp.UpperLeftCorner.Y + textHeight;
	m_cguiStaticText->setRelativePosition(tmp);
	dim.Height = textHeight;

	// adjust message box height

	tmp = getRelativePosition();
	int msgBoxHeight = textHeight +	core::floor32(2.5f * buttonHeight) + titleHeight;

	// adjust message box position

	tmp.UpperLeftCorner.Y = (m_iguiElement->getAbsolutePosition().getHeight() - msgBoxHeight) / 2;
	tmp.LowerRightCorner.Y = tmp.UpperLeftCorner.Y + msgBoxHeight;
	setRelativePosition(tmp);

	// add buttons

	int countButtons = 0;
	if (m_unk_E8 & EMBF_OK)
		++countButtons;
	if (m_unk_E8 & EMBF_CANCEL)
		++countButtons;
	if (m_unk_E8 & EMBF_YES)
		++countButtons;
	if (m_unk_E8 & EMBF_NO)
		++countButtons;

	core::recti btnRect;
	btnRect.UpperLeftCorner.Y = pos.Y + dim.Height + buttonHeight / 2;
	btnRect.LowerRightCorner.Y = btnRect.UpperLeftCorner.Y + buttonHeight;
	btnRect.UpperLeftCorner.X = (m_unk_34.getWidth() -
		((buttonWidth + buttonDistance)*countButtons)) / 2;
	btnRect.LowerRightCorner.X = btnRect.UpperLeftCorner.X + buttonWidth;

	// add/remove ok button
	if (m_unk_E8 & EMBF_OK)
	{
		if (!m_okButton)
		{
			m_okButton = m_cguiEnvironment->addButton(btnRect, this);
			m_okButton->setSubElement(true);
			m_okButton->grab();
		}
		else
			m_okButton->setRelativePosition(btnRect);

		m_okButton->setText(skin->getDefaultText(EGUIDT_MESSAGE_BOX_OKAY));

		btnRect.LowerRightCorner.X += buttonWidth + buttonDistance;
		btnRect.UpperLeftCorner.X += buttonWidth + buttonDistance;

		focusMe = m_okButton;
	}
	else if (m_okButton)
	{
		m_okButton->drop();
		m_okButton->remove();
		m_okButton = 0;
	}

	// add cancel button
	if (m_unk_E8 & EMBF_CANCEL)
	{
		if (!m_cancelButton)
		{
			m_cancelButton = m_cguiEnvironment->addButton(btnRect, this);
			m_cancelButton->setSubElement(true);
			m_cancelButton->grab();
		}
		else
			m_cancelButton->setRelativePosition(btnRect);

		m_cancelButton->setText(skin->getDefaultText(EGUIDT_MESSAGE_BOX_CANCEL));

		btnRect.LowerRightCorner.X += buttonWidth + buttonDistance;
		btnRect.UpperLeftCorner.X += buttonWidth + buttonDistance;

		if (!focusMe)
			focusMe = m_cancelButton;

	}
	else if (m_cancelButton)
	{
		m_cancelButton->drop();
		m_cancelButton->remove();
		m_cancelButton = 0;
	}


	// add/remove yes button
	if (m_unk_E8 & EMBF_YES)
	{
		if (!m_yesButton)
		{
			m_yesButton = m_cguiEnvironment->addButton(btnRect, this);
			m_yesButton->setSubElement(true);
			m_yesButton->grab();
		}
		else
			m_yesButton->setRelativePosition(btnRect);

		m_yesButton->setText(skin->getDefaultText(EGUIDT_MESSAGE_BOX_YES));

		btnRect.LowerRightCorner.X += buttonWidth + buttonDistance;
		btnRect.UpperLeftCorner.X += buttonWidth + buttonDistance;

		if (!focusMe)
			focusMe = m_yesButton;
	}
	else if (m_yesButton)
	{
		m_yesButton->drop();
		m_yesButton->remove();
		m_yesButton = 0;
	}

	// add no button
	if (m_unk_E8 & EMBF_NO)
	{
		if (!m_cguiButton)
		{
			m_cguiButton = m_cguiEnvironment->addButton(btnRect, this);
			m_cguiButton->setSubElement(true);
			m_cguiButton->grab();
		}
		else
			m_cguiButton->setRelativePosition(btnRect);

		m_cguiButton->setText(skin->getDefaultText(EGUIDT_MESSAGE_BOX_NO));

		btnRect.LowerRightCorner.X += buttonWidth + buttonDistance;
		btnRect.UpperLeftCorner.X += buttonWidth + buttonDistance;

		if (!focusMe)
			focusMe = m_cguiButton;

	}
	else if (m_cguiButton)
	{
		m_cguiButton->drop();
		m_cguiButton->remove();
		m_cguiButton = 0;
	}

	if (m_cguiEnvironment->hasFocus(this) && focusMe)
		m_cguiEnvironment->setFocus(focusMe);
}
}
}

namespace glitch {
namespace gui {
bool CGUIMessageBox::onEvent(const glitch::SEvent &event)
{
	if (m_enabled)
	{
		SEvent outevent;
		outevent.m_unk_0 = EET_GUI_EVENT;
		outevent.m_iguiElement = this;
		outevent.m_cguiModalScreen = 0;

		switch(event.m_unk_0)
		{
		case EET_KEY_INPUT_EVENT:

			if (event.m_isKeyPressed)
			{
				switch (event.m_key)
				{
				case KEY_RETURN:
					if (m_okButton)
					{
						m_okButton->setPressed(true);
						m_unk_F0 = true;
					}
					break;
				case KEY_KEY_Y:
					if (m_yesButton)
					{
						m_yesButton->setPressed(true);
						m_unk_F0 = true;
					}
					break;
				case KEY_KEY_N:
					if (m_cguiButton)
					{
						m_cguiButton->setPressed(true);
						m_unk_F0 = true;
					}
					break;
				case KEY_ESCAPE:
					if (m_unk_F0)
					{
						// cancel press
						if (m_okButton) m_okButton->setPressed(false);
						if (m_yesButton) m_okButton->setPressed(false);
						if (m_cguiButton) m_okButton->setPressed(false);
						m_unk_F0 = false;
					}
					else
					if (m_cancelButton)
					{
						m_cancelButton->setPressed(true);
						m_unk_F0 = true;
					}
					else
					if (m_closeButton && m_closeButton->isVisible())
					{
						m_closeButton->setPressed(true);
						m_unk_F0 = true;
					}
					break;
				default: // no other key is handled here
					break;
				}
			}
			else
			if (m_unk_F0)
			{
				if (m_okButton && event.m_key == KEY_RETURN)
				{
					outevent.m_unk_10 = EGET_MESSAGEBOX_OK;
					m_iguiElement->onEvent(outevent);
					remove();
					return true;
				}
				else
				if ((m_cancelButton || m_closeButton) && event.m_key == KEY_ESCAPE)
				{
					outevent.m_unk_10 = EGET_MESSAGEBOX_CANCEL;
					m_iguiElement->onEvent(outevent);
					remove();
					return true;
				}
				else
				if (m_yesButton && event.m_key == KEY_KEY_Y)
				{
					outevent.m_unk_10 = EGET_MESSAGEBOX_YES;
					m_iguiElement->onEvent(outevent);
					remove();
					return true;
				}
				else
				if (m_cguiButton && event.m_key == KEY_KEY_N)
				{
					outevent.m_unk_10 = EGET_MESSAGEBOX_NO;
					m_iguiElement->onEvent(outevent);
					remove();
					return true;
				}
			}
			break;
		case EET_GUI_EVENT:
			if (event.m_unk_10 == EGET_BUTTON_CLICKED)
			{
				if (event.m_iguiElement == m_okButton)
				{
					outevent.m_unk_10 = EGET_MESSAGEBOX_OK;
					m_iguiElement->onEvent(outevent);
					remove();
					return true;
				}
				else
				if (event.m_iguiElement == m_cancelButton ||
					event.m_iguiElement == m_closeButton)
				{
					outevent.m_unk_10 = EGET_MESSAGEBOX_CANCEL;
					m_iguiElement->onEvent(outevent);
					remove();
					return true;
				}
				else
				if (event.m_iguiElement == m_yesButton)
				{
					outevent.m_unk_10 = EGET_MESSAGEBOX_YES;
					m_iguiElement->onEvent(outevent);
					remove();
					return true;
				}
				else
				if (event.m_iguiElement == m_cguiButton)
				{
					outevent.m_unk_10 = EGET_MESSAGEBOX_NO;
					m_iguiElement->onEvent(outevent);
					remove();
					return true;
				}
			}
			break;
		default:
			break;
		}
	}

	return CGUIWindow::onEvent(event);
}
}
}
