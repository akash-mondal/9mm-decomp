#include <string.h>
#include "glitch/video/IBuffer.h"
#include "functions.h"
#include "globals.h"

glitch::video::IBuffer::IBuffer(E_BUFFER_TYPE type, E_BUFFER_USAGE usage, unsigned int size, void *data, unsigned char flags)
    : IReferenceCounted(0)
    , m_vertex(static_cast<const Vertex *>(data))
    , m_unk_C(size)
    , m_unk_10(type)
    , m_unk_11(usage)
    , m_unk_12(flags)
    , m_unk_13(0)
{
    if (size)
        markChanged();
}

glitch::video::IBuffer::~IBuffer()
{
    reset(0, 0, 1);
}

void glitch::video::IBuffer::unmap() const
{
    unsigned char count = m_unk_13 & 0x1f;
    if (count > 1) {
        const_cast<unsigned char &>(m_unk_13) = static_cast<unsigned char>((count - 1) | (m_unk_13 & 0xe0));
        return;
    }
    if (m_unk_12 & 0x20) {
        unmapImpl();
    }
    const_cast<unsigned char &>(m_unk_13) = 0;
}

void glitch::video::IBuffer::bind(bool flag)
{
    if (m_unk_12 & 8) {
        if (!(m_unk_12 & 2))
            return;
    }
    if (m_unk_11 != 4)
        bindImpl(flag);
}

namespace glitch { namespace video {

void IBuffer::reset(unsigned int size, void *data, bool owned)
{
    if (size == 0) {
        if ((m_unk_12 & 1) && m_vertex) {
            delete[] reinterpret_cast<char *>(const_cast<Vertex *>(m_vertex));
            markChanged();
        }
        m_unk_C = 0;
        m_vertex = 0;
    } else {
        if (m_vertex != data) {
            if (m_vertex && (m_unk_12 & 1))
                delete[] reinterpret_cast<char *>(const_cast<Vertex *>(m_vertex));
            m_vertex = static_cast<const Vertex *>(data);
            const unsigned int changed = (m_unk_C != size) << 1;
            if (m_unk_11 != 4) {
                if (!m_vertex)
                    m_unk_12 |= changed;
                else
                    m_unk_12 |= 2;
            }
        }
        m_unk_C = size;
        const bool hasData = data != 0;
        const bool isFlag23 = owned && hasData;
        if (isFlag23) {
            m_unk_12 |= 1;
            return;
        }
        if (hasData) {
            m_unk_12 &= ~1;
            return;
        }
    }
    m_unk_12 |= 1;
    m_unk_12 &= ~4;
}

const Vertex *IBuffer::map(glitch::video::E_BUFFER_MAP_ACCESS access)
{
    if (m_unk_13) {
        m_unk_13 = ((m_unk_13 & 0x1f) + 1) | (m_unk_13 & 0xe0);
        if (m_unk_12 & 0x20)
            return reinterpret_cast<const Vertex *>(getMappedPtr());
        return m_vertex;
    }
    const bool useImpl = (m_unk_12 & 8) && (access <= 3 || !m_vertex);
    if (useImpl)
        return mapImpl((access & 1) | 2);
    if (m_vertex) {
        const unsigned int a = access;
        m_unk_13 = (a << 5) | 1;
        markChanged();
    }
    return m_vertex;
}

const Vertex *IBuffer::map(glitch::video::E_BUFFER_READ_MAP_ACCESS access) const
{
    if (m_unk_13) {
        m_unk_13 = ((m_unk_13 & 0x1f) + 1) | (m_unk_13 & 0xe0);
        if (m_unk_12 & 0x20)
            return reinterpret_cast<const Vertex *>(getMappedPtr());
        return m_vertex;
    }
    if (access == 1 && m_vertex) {
        if (m_unk_12 & 4) {
            const Vertex *src = mapImpl(0);
            memcpy(const_cast<Vertex *>(m_vertex), src, m_unk_C);
            m_unk_12 &= ~4;
            unmapImpl();
        }
        m_unk_13 = 0x21;
        return m_vertex;
    }
    if (!(m_unk_12 & 2)) {
        if (m_unk_12 & 8)
            return mapImpl(0);
    }
    if (m_vertex)
        m_unk_13 = (access << 5) | 1;
    return m_vertex;
}

}}
