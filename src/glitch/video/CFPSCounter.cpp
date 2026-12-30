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

unsigned int glitch::video::CFPSCounter::getDrawCalls2D() const
{
    return m_drawCalls2D;
}

unsigned int glitch::video::CFPSCounter::getDrawCalls() const
{
    return m_drawCalls;
}

unsigned int glitch::video::CFPSCounter::getPrimitiveAverage() const
{
    return m_primitiveAverage;
}

unsigned int glitch::video::CFPSCounter::getPrimitive() const
{
    return m_primitive;
}

glitch::video::CFPSCounter::CFPSCounter()
{
    m_fps = 0x3c;
    m_primitive = 0;
    m_unk_8 = 0;
    m_unk_C = 0;
    m_unk_10 = 0;
    m_primitiveAverage = 0;
    m_primitiveTotal = 0;
}
