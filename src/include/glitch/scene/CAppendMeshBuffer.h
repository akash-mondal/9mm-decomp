#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/scene/CMeshBuffer.h"

namespace glitch { namespace scene {
// size 0x64
struct CAppendMeshBuffer : glitch::scene::CMeshBuffer {
    HEADER_INLINE virtual ~CAppendMeshBuffer() HEADER_BODY({ endAppend(); }) // slot +0x00 0x3af6da

    CAppendMeshBuffer(unsigned int, unsigned int, glitch::video::IVideoDriver *, glitch::video::E_BUFFER_USAGE, unsigned int); // 0x3af2c0
    HEADER_INLINE glitch::video::CPrimitiveStream getConfiguredPrimitiveStream(const boost::intrusive_ptr<glitch::video::IBuffer> &) const; // 0x352b54
    BODY_INLINE void copyIndexData(void *data) const // 0x35391c
    {
        const Vertex *src = m_unk_50.get()->map(static_cast<glitch::video::E_BUFFER_READ_MAP_ACCESS>(1));
        memcpy(data, src, m_unk_38);
        m_unk_50.get()->unmap();
    }
    BODY_INLINE void copyVertexData(void *data) const // 0x353966
    {
        const Vertex *src = m_unk_4C.get()->map(static_cast<glitch::video::E_BUFFER_READ_MAP_ACCESS>(1));
        memcpy(data, src, m_unk_30);
        m_unk_4C.get()->unmap();
    }
    HEADER_INLINE boost::intrusive_ptr<glitch::video::CVertexStreams> allocateConfiguredVertexStreams(const boost::intrusive_ptr<glitch::video::IBuffer> &) const; // 0x354d4c
    HEADER_INLINE void setup(); // 0x39872c
    HEADER_INLINE void endAppend(); // 0x39877c
    HEADER_INLINE bool compareUsedStreams(const glitch::scene::CAppendMeshBuffer *) const; // 0x3987b8
    HEADER_INLINE bool hasEnoughSpace(unsigned int, unsigned int) const; // 0x3987f8
    HEADER_INLINE void beginAppend(); // 0x39890a
    unsigned int getVertexCount() const { return m_unk_30 / m_unk_3C; } // only inlined in the original
    unsigned int getIndexCount() const { return m_unk_38 / m_unk_40; } // only inlined in the original
    unsigned int getMaxVertexCount() const { return m_unk_2C / m_unk_3C; } // only inlined in the original
    unsigned int getMaxIndexCount() const { return m_unk_34 / m_unk_40; } // only inlined in the original
    void setVertexCount(unsigned int count) // only inlined in the original
    {
        m_unk_30 = std::max<unsigned long>(count * m_unk_3C, m_unk_30);
        m_unk_8->m_data = m_unk_30;
    }
    void setTriangleCount(unsigned int count) // only inlined in the original
    {
        m_unk_38 = std::max<unsigned long>(count * 3 * m_unk_40, m_unk_38);
        m_primitiveStream.m_unk_8 = m_unk_38;
        m_primitiveStream.m_unk_C = 0;
        m_primitiveStream.m_unk_10 = m_unk_30;
    }
    void setIndexCount(unsigned int count) // only inlined in the original
    {
        m_unk_38 = std::max<unsigned long>(count * m_unk_40, m_unk_38);
        const unsigned long usedVertices = m_unk_30;
        m_primitiveStream.m_unk_8 = m_unk_38;
        m_primitiveStream.m_unk_C = 0;
        m_primitiveStream.m_unk_10 = usedVertices;
    }
    void clear(); // 0x3af172
    void adjustStride(unsigned short); // 0x3af188
    void reset(); // 0x3af1be
    void configureStream(unsigned char, int, glitch::video::E_VERTEX_ATTRIBUTE_VALUE_TYPE, unsigned short); // 0x3af23a

    unsigned int m_unk_2C; // +0x2C
    unsigned long m_unk_30; // +0x30
    unsigned int m_unk_34; // +0x34
    unsigned long m_unk_38; // +0x38
    unsigned int m_unk_3C; // +0x3C
    unsigned int m_unk_40; // +0x40
    const Vertex *m_unk_44; // +0x44
    const Vertex *m_unk_48; // +0x48
    boost::intrusive_ptr<glitch::video::IBuffer> m_unk_4C; // +0x4C
    boost::intrusive_ptr<glitch::video::IBuffer> m_unk_50; // +0x50
    bool m_unk_54; // +0x54
    std::vector<unsigned char, glitch::core::SAllocator<unsigned char> > m_unk_58; // +0x58
};
}}
SIZE_IS(glitch::scene::CAppendMeshBuffer, 0x64);
AT(glitch::scene::CAppendMeshBuffer, m_unk_2C, 0x2C);
AT(glitch::scene::CAppendMeshBuffer, m_unk_44, 0x44);
AT(glitch::scene::CAppendMeshBuffer, m_unk_58, 0x58);
