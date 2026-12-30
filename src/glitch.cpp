#include "glitch/CMacOSXDevice.h"
#include "glitch/SCreationParameters.h"
#include "functions.h"
#include "globals.h"

glitch::CMacOSXDevice *glitch::createDeviceEx(const glitch::SCreationParameters &creationParameters)
{
    glitch::CMacOSXDevice *object = new glitch::CMacOSXDevice(creationParameters);
    if (object != 0 && !object->m_nullDriver && creationParameters.m_unk_0) {
        object->drop();
        object = 0;
    }
    return object;
}
