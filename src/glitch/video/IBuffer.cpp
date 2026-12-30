#include "glitch/video/IBuffer.h"
#include "functions.h"
#include "globals.h"

glitch::video::IBuffer::~IBuffer()
{
    reset(0, 0, 1);
}
