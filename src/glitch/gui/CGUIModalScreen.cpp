#include "glitch/ps/PSConstants.h"
#include "glitch/gui/CGUIModalScreen.h"
#include "glitch/io/IAttributes.h"
#include "glitch/gui/IGUIElement.h"
#include "glitch/gui/IGUIEnvironment.h"
#include "glitch/gui/IGUIFont.h"
#include "glitch/gui/IGUISkin.h"
#include "glitch/core/SAllocator.h"
#include "glitch/io/SAttributeReadWriteOptions.h"
#include "glitch/video/SColor.h"
#include "glitch/SEvent.h"
#include "glitch/os/Timer.h"
#include "glitch/irrEnums.h"
#include "glitch/irrNames.h"
#include "glitch/irrString.h"



glitch::gui::CGUIModalScreen::~CGUIModalScreen()
{
}

namespace glitch {
namespace gui {
void CGUIModalScreen::updateAbsolutePosition()
{
	core::recti parentRect(0,0,0,0);

	if (m_iguiElement)
	{
		parentRect = m_iguiElement->getAbsolutePosition();
		m_unk_14.UpperLeftCorner.X = 0;
		m_unk_14.UpperLeftCorner.Y = 0;
		m_unk_14.LowerRightCorner.X = parentRect.getWidth();
		m_unk_14.LowerRightCorner.Y = parentRect.getHeight();
	}

	IGUIElement::updateAbsolutePosition();
}
}
}

namespace glitch {
namespace gui {
CGUIModalScreen::CGUIModalScreen(glitch::gui::IGUIEnvironment *environment, glitch::gui::IGUIElement *parent, int id)
: IGUIElement(EGUIET_MODAL_SCREEN, environment, parent, id, parent->getAbsolutePosition()),
	m_unk_BC(0)
{
	setAlignment(EGUIA_UPPER_LEFT, EGUIA_LOWER_RIGHT, EGUIA_UPPER_LEFT, EGUIA_LOWER_RIGHT);
	
	// this element is a tab group
	setTabGroup(true);
}
}
}

namespace glitch {
namespace gui {
void CGUIModalScreen::draw()
{
	IGUISkin *skin = m_cguiEnvironment->getSkin();

	if (!skin)
		return;

	unsigned int now = os::Timer::getTime();
	if (now - m_unk_BC < 300 && (now / 70)%2)
	{
		std::list<IGUIElement*, glitch::core::SAllocator<IGUIElement*> >::iterator it = m_children.begin();
		core::recti r;
		video::SColor c = m_cguiEnvironment->getSkin()->getColor(gui::EGUIDC_3_DHIGHLIGHT);

		for (; it != m_children.end(); ++it)
		{
			if ((*it)->isVisible())
			{
				r = (*it)->getAbsolutePosition();
				r.LowerRightCorner.X += 1;
				r.LowerRightCorner.Y += 1;
				r.UpperLeftCorner.X -= 1;
				r.UpperLeftCorner.Y -= 1;

				skin->draw2DRectangle(this, c, r, &m_unk_34);
			}
		}
	}

	IGUIElement::draw();
}
}
}

namespace glitch {
namespace gui {
void CGUIModalScreen::addChild(glitch::gui::IGUIElement *child)
{
	IGUIElement::addChild(child);
	m_cguiEnvironment->setFocus(child);
}
}
}

namespace glitch {
namespace gui {
void CGUIModalScreen::removeChild(glitch::gui::IGUIElement *child)
{
	IGUIElement::removeChild(child);

	if (m_children.empty())
		remove();
}
}
}

namespace glitch {
namespace gui {
void CGUIModalScreen::deserializeAttributes(glitch::io::IAttributes *in, glitch::io::SAttributeReadWriteOptions *options)
{
	// these don't get deserialized. children create them if required
}
}
}

namespace glitch {
namespace gui {
void CGUIModalScreen::serializeAttributes(glitch::io::IAttributes *out, glitch::io::SAttributeReadWriteOptions *options) const
{
	// these don't get serialized, their status is added to their children.
}
}
}

// place unknown
namespace glitch {
namespace gui {
bool CGUIModalScreen::onEvent(const glitch::SEvent &event)
{
    switch(event.m_unk_0)
	{
	case EET_GUI_EVENT:
		switch(event.m_unk_10)
		{
		case EGET_ELEMENT_FOCUSED:
			// only children are allowed the focus
			if (event.m_iguiElement != this && !isMyChild(event.m_iguiElement))
				m_cguiEnvironment->setFocus(this);
			return false;
		case EGET_ELEMENT_FOCUS_LOST:
			// only children are allowed the focus
			if (!(isMyChild(event.m_cguiModalScreen) || event.m_cguiModalScreen == this))
			{
				m_unk_BC = os::Timer::getTime();
				return true;
			}
			else
			{
				return IGUIElement::onEvent(event);
			}
		case EGET_ELEMENT_CLOSED:
			// do not interfere with children being removed
			return IGUIElement::onEvent(event);
		default:
			break;
		}
		break;
	case EET_MOUSE_INPUT_EVENT:
		if (event.m_mouseEvent == EMIE_LMOUSE_PRESSED_DOWN)
		{
			m_unk_BC = os::Timer::getTime();
        }
	default:
		break;
	}
	
	IGUIElement::onEvent(event);

	return true; // absorb everything else
}
}
}
