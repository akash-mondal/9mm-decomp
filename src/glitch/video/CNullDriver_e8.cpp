#include "glitch/video/CNullDriver.h"
#include "functions.h"
#include "globals.h"
#include "glitch/video/IRenderBuffer.h"
#include "glitch/os/Timer.h"

void glitch::video::CNullDriver::commitCurrentMaterial(bool enabled)
{
}

boost::intrusive_ptr<glitch::video::IRenderBuffer> glitch::video::CNullDriver::createRenderBuffer(const glitch::core::dimension2di &dimension2di2, glitch::video::E_PIXEL_FORMAT e_PIXEL_FORMAT)
{
    boost::intrusive_ptr<glitch::video::IRenderBuffer> result;
    *&result = 0;
    return result;
}

glitch::video::CNullDriver::~CNullDriver()
{
}

bool glitch::video::CNullDriver::endScene()
{
    unsigned int number = m_unk_5C;
    unsigned int number2 = m_unk_58;
    unsigned int number3 = m_unk_54;
    unsigned int number4 = m_unk_50;
    m_cfpsCounter.registerFrame(glitch::os::Timer::getRealTime(), number4, number3, number2, number);
    return 1;
}
