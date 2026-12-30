#include "functions.h"
#include "globals.h"
#include "glitch/video/CNullDriver.h"

void glitch::video::CNullDriver::CFramebuffer::unbind()
{
}

void glitch::video::CNullDriver::CFramebuffer::bind()
{
}

DEFINED_IN_HEADER(glitch::video::CNullDriver::CFramebuffer::~CFramebuffer() {})
