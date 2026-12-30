#include "glitch/scene/CAppendMeshBuffer.h"
#include "functions.h"
#include "globals.h"
#include "glitch/video/IBuffer.h"
#include "game/Vertex.h"

void glitch::scene::CAppendMeshBuffer::clear()
{
    m_unk_30 = 0;
    m_unk_38 = 0;
}

void glitch::scene::CAppendMeshBuffer::adjustStride(unsigned short value)
{
    unsigned int i;
    unsigned char *items;
    for (i = 0; items = &*m_unk_58.begin(), i < static_cast<unsigned int>(&*m_unk_58.end() - items); i = i + 1) {
        (&m_unk_8.get()->m_unk_14)[items[i]].m_unk_E = value;
    }
    m_unk_3C = static_cast<unsigned int>(value);
}

void glitch::scene::CAppendMeshBuffer::endAppend()
{
    if (m_unk_44) {
        m_unk_4C.get()->unmap();
        m_unk_50.get()->unmap();
        m_unk_44 = 0;
        m_unk_48 = 0;
    }
}

void glitch::scene::CAppendMeshBuffer::beginAppend()
{
    if (!m_unk_44) {
        glitch::video::IBuffer *buffer = m_unk_4C.get();
        m_unk_44 = buffer->map(static_cast<glitch::video::E_BUFFER_MAP_ACCESS>(4));
        buffer = m_unk_50.get();
        m_unk_48 = buffer->map(static_cast<glitch::video::E_BUFFER_MAP_ACCESS>(4));
    }
}

void glitch::scene::CAppendMeshBuffer::copyVertexData(void *data) const
{
    Vertex *src = m_unk_4C.get()->map(static_cast<glitch::video::E_BUFFER_READ_MAP_ACCESS>(1));
    memcpy(data, src, m_unk_30);
    m_unk_4C.get()->unmap();
}

void glitch::scene::CAppendMeshBuffer::copyIndexData(void *data) const
{
    Vertex *src = m_unk_50.get()->map(static_cast<glitch::video::E_BUFFER_READ_MAP_ACCESS>(1));
    memcpy(data, src, m_unk_38);
    m_unk_50.get()->unmap();
}

bool glitch::scene::CAppendMeshBuffer::hasEnoughSpace(unsigned int value, unsigned int value2) const
{
    return !(((m_unk_2C - m_unk_30) / m_unk_3C) >= (value) && ((m_unk_34 - m_unk_38) / m_unk_40) >= value2) ? 0 : ((value) + m_unk_30 / m_unk_3C) <= 0xffff;
}
