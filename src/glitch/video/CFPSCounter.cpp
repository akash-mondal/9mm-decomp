#include "glitch/ps/PSConstants.h"
#include "glitch/video/CFPSCounter.h"
#include "functions.h"
#include "glitch/core/irrMath.h"
#include "globals.h"



void glitch::video::CFPSCounter::registerFrame(unsigned int now, unsigned int primitivesDrawn, unsigned int drawCalls, unsigned int drawCalls2D, unsigned int textureBindings)
{
    ++m_unk_C;
    m_primitiveTotal += primitivesDrawn;
    m_unk_10 += primitivesDrawn;
    m_primitive = primitivesDrawn;
    m_drawCalls = drawCalls;
    m_drawCalls2D = drawCalls2D;
    m_textureBindings = textureBindings;

    const unsigned int milliseconds = now - m_unk_8;

    if (milliseconds >= 1500) {
        const float invMilli = glitch::core::reciprocal((float)milliseconds);

        m_fps = glitch::core::ceil32((1000 * m_unk_C) * invMilli);
        m_primitiveAverage = glitch::core::ceil32((1000 * m_unk_10) * invMilli);

        m_unk_C = 0;
        m_unk_10 = 0;
        m_unk_8 = now;
    }
}

unsigned int glitch::video::CFPSCounter::getTextureBindings() const
{
    return m_textureBindings;
}

unsigned int glitch::video::CFPSCounter::getDrawCalls2D() const
{
    return m_drawCalls2D;
}

unsigned int glitch::video::CFPSCounter::getDrawCalls() const
{
    return m_drawCalls;
}

unsigned int glitch::video::CFPSCounter::getPrimitiveTotal() const
{
    return m_primitiveTotal;
}

unsigned int glitch::video::CFPSCounter::getPrimitiveAverage() const
{
    return m_primitiveAverage;
}

unsigned int glitch::video::CFPSCounter::getPrimitive() const
{
    return m_primitive;
}

int glitch::video::CFPSCounter::getFPS() const
{
    return m_fps;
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
