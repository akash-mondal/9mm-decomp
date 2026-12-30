#include "glitch/gui/CGUIInOutFader.h"
#include "glitch/os/Timer.h"
#include "functions.h"
#include "globals.h"

bool glitch::gui::CGUIInOutFader::isReady() const
{
    unsigned int number = glitch::os::Timer::getTime();
    return static_cast<unsigned int>(m_unk_C0) < number;
}
