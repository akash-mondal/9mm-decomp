#include "glitch/video/CFPSCounter.h"
#include "functions.h"
#include "globals.h"

int glitch::video::CFPSCounter::getFPS() const
{
    return m_fps;
}

unsigned int glitch::video::CFPSCounter::getTextureBindings() const
{
    return m_textureBindings;
}

unsigned int glitch::video::CFPSCounter::getPrimitiveTotal() const
{
    return m_primitiveTotal;
}
