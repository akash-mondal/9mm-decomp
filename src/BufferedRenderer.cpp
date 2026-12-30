#include "game/BufferedRenderer.h"
#include "glitch/video/IBuffer.h"
#include "functions.h"
#include "globals.h"

void BufferedRenderer::ensureBufferCapacity(int value)
{
    if (m_unk_C < value) {
        m_unk_3C.resize(value);
        reinterpret_cast<glitch::video::IBuffer **>(m_vertexStreams.get())[5]->reset(value * 0x18, m_unk_3C.m_unk_0, 0);
        m_unk_4C.resize(value * 2);
        m_unk_C = value;
    }
}

BufferedRenderer::~BufferedRenderer()
{
}
