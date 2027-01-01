#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/video/IBuffer.h"

namespace glitch { namespace video {
// the size of one index of the type; only inlined in the original
inline unsigned int getIndexTypeSize(unsigned int type)
{
    static unsigned int sizes[] = { 1, 2, 4 };
    return sizes[type];
}

// size about 0x18 (never allocated alone)
struct CPrimitiveStream {
    template<typename T0> struct SMapBuffer;
    // size about 0x8 (never allocated alone), from glitch::video::CPrimitiveStream::SMapBuffer<const unsigned short>
    template<typename T0> struct SMapBuffer {
        FORCE_INLINE SMapBuffer(const CPrimitiveStream &stream, glitch::video::E_BUFFER_READ_MAP_ACCESS access)
            : m_primitiveStream(&stream), m_unk_4(reinterpret_cast<T0 *>(reinterpret_cast<const char *>(static_cast<const IBuffer *>(stream.m_buffer.get())->map(access)) + stream.m_unk_4)) {}
        FORCE_INLINE SMapBuffer(const CPrimitiveStream &stream, glitch::video::E_BUFFER_MAP_ACCESS access)
            : m_primitiveStream(&stream), m_unk_4(reinterpret_cast<T0 *>(reinterpret_cast<char *>(const_cast<Vertex *>(stream.m_buffer->map(access))) + stream.m_unk_4)) {}
        FORCE_INLINE ~SMapBuffer()
        {
            if (m_unk_4)
                m_primitiveStream->m_buffer->unmap();
        }
        T0 &operator[](unsigned int index) const { return m_unk_4[index]; }

        const CPrimitiveStream *m_primitiveStream; // +0x0
        T0 *m_unk_4; // +0x4, the first index
    };
    CPrimitiveStream() : m_unk_4(0), m_unk_8(0), m_unk_C(0), m_unk_10(0), m_unk_14(0xff), m_unk_16(6) {} // no index type, triangles
    CPrimitiveStream(int offset, unsigned long indexCount, int minVertex, unsigned long vertexCount, unsigned short indexType, unsigned short primitiveType) // without an index buffer
        : m_unk_4(offset), m_unk_8(indexCount), m_unk_C(minVertex), m_unk_10(vertexCount), m_unk_14(indexType), m_unk_16(primitiveType) {}
    CPrimitiveStream(const boost::intrusive_ptr<glitch::video::IBuffer> &indexBuffer, int offset, unsigned long indexCount, int minVertex, unsigned long vertexCount, unsigned short indexType, unsigned short primitiveType)
        : m_buffer(indexBuffer), m_unk_4(offset), m_unk_8(indexCount), m_unk_C(minVertex), m_unk_10(vertexCount), m_unk_14(indexType), m_unk_16(primitiveType) {}
    unsigned int getVertexCount() const { return m_unk_10 - m_unk_C; } // only inlined in the original
    glitch::video::E_PRIMITIVE_TYPE getPrimitiveType() const { return static_cast<glitch::video::E_PRIMITIVE_TYPE>(m_unk_16); } // only inlined in the original
    void setShortIndices(unsigned long indexCount, int minVertex, unsigned long vertexCount) // only inlined in the original
    {
        m_unk_14 = 1;
        setRange(indexCount, minVertex, vertexCount);
    }
    void setRange(unsigned long indexCount, int minVertex, unsigned long vertexCount) // only inlined in the original
    {
        m_unk_8 = indexCount;
        m_unk_C = minVertex;
        m_unk_10 = vertexCount;
    }
    unsigned long getPrimitiveCount() const; // 0x387e2c

    boost::intrusive_ptr<glitch::video::IBuffer> m_buffer; // +0x0
    int m_unk_4; // +0x4
    unsigned long m_unk_8; // +0x8
    int m_unk_C; // +0xC
    unsigned long m_unk_10; // +0x10
    unsigned short m_unk_14; // +0x14
    unsigned short m_unk_16; // +0x16
};
}}
SIZE_IS(glitch::video::CPrimitiveStream, 0x18); // estimated
AT(glitch::video::CPrimitiveStream, m_buffer, 0x0);
AT(glitch::video::CPrimitiveStream, m_unk_C, 0xC);
AT(glitch::video::CPrimitiveStream, m_unk_16, 0x16);
