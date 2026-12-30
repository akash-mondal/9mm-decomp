#include "glitch/IDevice.h"
#include "glitch/video/CNullDriver.h"
#include "functions.h"
#include "globals.h"

glitch::video::CNullDriver *glitch::video::createNullDriver(glitch::IDevice *device)
{
    glitch::video::CNullDriver *object = new glitch::video::CNullDriver(device);
    return object;
}
