#include "glitch/ps/PSConstants.h"
#include "glitch/gui/CGUIInOutFader.h"
#include "glitch/video/C2DDriver.h"
#include "glitch/io/IAttributes.h"
#include "glitch/gui/IGUIElement.h"
#include "glitch/gui/IGUIEnvironment.h"
#include "glitch/gui/IGUIInOutFader.h"
#include "glitch/video/IVideoDriver.h"
#include "glitch/io/SAttributeReadWriteOptions.h"
#include "glitch/video/SColor.h"
#include "glitch/os/Timer.h"
#include "glitch/irrEnums.h"
#include "glitch/irrNames.h"
#include "glitch/irrString.h"



namespace glitch {
namespace gui {
CGUIInOutFader::~CGUIInOutFader()
{
}
}
}

namespace glitch {
namespace gui {
HEADER_INLINE IGUIInOutFader::~IGUIInOutFader()
{
}
}
}

namespace glitch {
namespace gui {
HEADER_INLINE IGUIInOutFader::IGUIInOutFader(IGUIEnvironment *environment, IGUIElement *parent, int id, core::recti rectangle)
	: IGUIElement(EGUIET_IN_OUT_FADER, environment, parent, id, rectangle)
{
}
}
}

namespace glitch {
namespace gui {
void CGUIInOutFader::deserializeAttributes(glitch::io::IAttributes *in, glitch::io::SAttributeReadWriteOptions *options)
{
	IGUIInOutFader::deserializeAttributes(in,options);

	m_fullColor  = in->getColor("FullColor");
	m_transColor = in->getColor("TransColor");
}
}
}

namespace glitch {
namespace gui {
void CGUIInOutFader::serializeAttributes(glitch::io::IAttributes *out, glitch::io::SAttributeReadWriteOptions *options) const
{
	IGUIInOutFader::serializeAttributes(out,options);

	out->addColor	("FullColor",		m_fullColor);
	out->addColor	("TransColor",		m_transColor);

}
}
}

namespace glitch {
namespace gui {
void CGUIInOutFader::draw()
{
	if (!m_visible || !m_unk_C4)
		return;

	unsigned int now = os::Timer::getTime();
	if (now > m_unk_C0 && m_unk_C4 == EFA_FADE_IN)
	{
		m_unk_C4 = EFA_NOTHING;
		return;
	}

	video::IVideoDriver* driver = m_cguiEnvironment->getVideoDriver();

	if (driver)
	{
		float d;

		if (now > m_unk_C0)
			d = 0.0f;
		else
			d = (m_unk_C0 - now) / (float)(m_unk_C0 - m_unk_BC);

		video::SColor newCol = m_fullColor.getInterpolated(m_transColor, d);
		video::C2DDriver::draw2DRectangle(driver, newCol, m_unk_24, &m_unk_34);
	}

	IGUIElement::draw();
}
}
}

namespace glitch {
namespace gui {
bool CGUIInOutFader::isReady() const
{
	unsigned int now = os::Timer::getTime();
	bool ret = (now > m_unk_C0);
		return ret;
}
}
}

namespace glitch {
namespace gui {
void CGUIInOutFader::fadeIn(unsigned int time)
{
	m_unk_BC = os::Timer::getTime();
	m_unk_C0 = m_unk_BC + time;
	m_unk_C4 = EFA_FADE_IN;
	setColor(m_unk_C8[0],m_unk_C8[1]);
}
}
}

namespace glitch {
namespace gui {
void CGUIInOutFader::fadeOut(unsigned int time)
{
	m_unk_BC = os::Timer::getTime();
	m_unk_C0 = m_unk_BC + time;
	m_unk_C4 = EFA_FADE_OUT;
	setColor(m_unk_C8[0],m_unk_C8[1]);
}
}
}

namespace glitch {
namespace gui {
void CGUIInOutFader::setColor(glitch::video::SColor color)
{
	video::SColor s = color;
	video::SColor d = color;

	s.setAlpha ( 255 );
	d.setAlpha ( 0 );
	setColor ( s,d );

/*
	Color[0] = color;

	FullColor = Color[0];
	TransColor = Color[0];

	if (Action == EFA_FADE_OUT)
	{
		FullColor.setAlpha(0);	
		TransColor.setAlpha(255);
	}
	else
	if (Action == EFA_FADE_IN)
	{
		FullColor.setAlpha(255);
		TransColor.setAlpha(0);
	}
*/
}
}
}

namespace glitch {
namespace gui {
void CGUIInOutFader::setColor(glitch::video::SColor source, glitch::video::SColor dest)
{
	m_unk_C8[0] = source;
	m_unk_C8[1] = dest;

	if (m_unk_C4 == EFA_FADE_OUT)
	{
		m_fullColor = m_unk_C8[1];
		m_transColor = m_unk_C8[0];
	}
	else
	if (m_unk_C4 == EFA_FADE_IN)
	{
		m_fullColor = m_unk_C8[0];
		m_transColor = m_unk_C8[1];
	}

}
}
}

namespace glitch {
namespace gui {
glitch::video::SColor CGUIInOutFader::getColor() const
{
	return m_unk_C8[1];
}
}
}

// place unknown
namespace glitch {
namespace gui {
CGUIInOutFader::CGUIInOutFader(glitch::gui::IGUIEnvironment *environment, glitch::gui::IGUIElement *parent, int id, glitch::core::recti rectangle)
: IGUIInOutFader(environment, parent, id, rectangle)
{

	m_unk_C4 = EFA_NOTHING;
	m_unk_BC = 0;
	m_unk_C0 = 0;

	setColor(video::SColor(0,0,0,0));
}
}
}
