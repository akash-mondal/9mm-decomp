#include "glitch/scene/CAppendMeshBuffer.h"
#include "functions.h"
#include "globals.h"
#include "glitch/video/IBuffer.h"
#include "glitch/video/CVertexStreams.h"
#include "game/Vertex.h"
#include <algorithm>

void glitch::scene::CAppendMeshBuffer::clear()
{
    m_unk_30 = 0;
    m_unk_38 = 0;
}

void glitch::scene::CAppendMeshBuffer::adjustStride(unsigned short value)
{
    for (unsigned int i = 0; i < m_unk_58.size(); ++i)
        m_unk_8->getStreams()[m_unk_58[i]].m_unk_E = value;
    m_unk_3C = value;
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
    const Vertex *src = m_unk_4C.get()->map(static_cast<glitch::video::E_BUFFER_READ_MAP_ACCESS>(1));
    memcpy(data, src, m_unk_30);
    m_unk_4C.get()->unmap();
}

void glitch::scene::CAppendMeshBuffer::copyIndexData(void *data) const
{
    const Vertex *src = m_unk_50.get()->map(static_cast<glitch::video::E_BUFFER_READ_MAP_ACCESS>(1));
    memcpy(data, src, m_unk_38);
    m_unk_50.get()->unmap();
}

bool glitch::scene::CAppendMeshBuffer::hasEnoughSpace(unsigned int value, unsigned int value2) const
{
    return !(((m_unk_2C - m_unk_30) / m_unk_3C) >= (value) && ((m_unk_34 - m_unk_38) / m_unk_40) >= value2) ? 0 : ((value) + m_unk_30 / m_unk_3C) <= 0xffff;
}

bool glitch::scene::CAppendMeshBuffer::compareUsedStreams(const glitch::scene::CAppendMeshBuffer *other) const
{
    return std::equal(m_unk_58.begin(), m_unk_58.end(), other->m_unk_58.begin());
}

void glitch::scene::CAppendMeshBuffer::setup()
{
    const unsigned int vertexCount = getVertexCount();
    m_primitiveStream.setShortIndices(getIndexCount(), 0, vertexCount);
    m_unk_8->setVertexCount(vertexCount);
}
