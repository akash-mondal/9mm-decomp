// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "glitch/scene/CAppendMeshBuffer.h"
#include "functions.h"
#include "globals.h"
#include "glitch/video/IBuffer.h"
#include "glitch/video/IVideoDriver.h"
#include "glitch/video/CVertexStreams.h"
#include "glitch/video/SVertexStreamData.h"
#include "game/Vertex.h"
#include <algorithm>

glitch::scene::CAppendMeshBuffer::CAppendMeshBuffer(unsigned int vertexBytes, unsigned int indexBytes, glitch::video::IVideoDriver *driver, glitch::video::E_BUFFER_USAGE usage, unsigned int streams)
    : CMeshBuffer(streams, glitch::video::CPrimitiveStream(), true), m_unk_2C(vertexBytes), m_unk_30(0), m_unk_34(indexBytes), m_unk_38(0), m_unk_3C(1), m_unk_40(sizeof(unsigned short)), m_unk_44(0), m_unk_48(0)
{
    m_unk_4C = driver->createBuffer(static_cast<glitch::video::E_BUFFER_TYPE>(0), usage, vertexBytes, 0, true);
    m_unk_50 = driver->createBuffer(static_cast<glitch::video::E_BUFFER_TYPE>(1), usage, indexBytes, 0, true);

    // without a buffer object of the driver the data stay in our own memory
    m_unk_4C->bind(false);
    if (!(m_unk_4C->m_unk_12 & 8)) {
        m_unk_4C->reset(vertexBytes, new char[vertexBytes], true);
        m_unk_4C->bind(false);
        m_unk_54 = true;
    }
    m_unk_50->bind(false);
    if (!(m_unk_50->m_unk_12 & 8)) {
        m_unk_50->reset(indexBytes, new char[indexBytes], true);
        m_unk_50->bind(false);
        m_unk_54 = true;
    }

    m_primitiveStream.m_buffer = m_unk_50;
    m_primitiveStream.setShortIndices(0, 0, 0);
}

void glitch::scene::CAppendMeshBuffer::configureStream(unsigned char stream, int offset, glitch::video::E_VERTEX_ATTRIBUTE_VALUE_TYPE type, unsigned short componentCount)
{
    const glitch::video::SVertexStreamData data(m_unk_4C, offset, type, componentCount, 0);
    m_unk_8->setStream(m_unk_8->getStreams() + stream, data, false);
    m_unk_58.push_back(stream);
}

void glitch::scene::CAppendMeshBuffer::reset()
{
    endAppend();
    clear();
    for (unsigned int i = 0; i < m_unk_58.size(); ++i)
        m_unk_8->setStreamBuffer(m_unk_8->getStreams() + i, 0, false);
    m_unk_58.clear();
}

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

DEFINED_IN_HEADER(
glitch::scene::CAppendMeshBuffer::~CAppendMeshBuffer()
{
    endAppend();
}
)
