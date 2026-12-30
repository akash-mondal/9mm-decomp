#include "functions.h"
#include "globals.h"
#include "game/Vertex.h"
#include "glitch/video/CNullDriver.h"

void glitch::video::CNullDriver::CBuffer::unmapImpl() const
{
}

int glitch::video::CNullDriver::CBuffer::getMappedPtr() const
{
    return 0;
}

const Vertex *glitch::video::CNullDriver::CBuffer::mapImpl(unsigned int value) const
{
    return 0;
}

void glitch::video::CNullDriver::CBuffer::unbindImpl()
{
}

void glitch::video::CNullDriver::CBuffer::bindImpl(bool enabled)
{
}

glitch::video::CNullDriver::CBuffer::~CBuffer()
{
}
