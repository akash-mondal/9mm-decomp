#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/video/IBuffer.h"

namespace glitch { namespace video {
// size about 0x10 (never allocated alone)
struct SVertexStream {
    template<typename T0> struct SMapBuffer;
    // a mapped stream without a type, used where nobody reads or writes the elements; the name is a guess
    struct SMappedStream {
        SMappedStream() : m_vertexStream(0), m_unk_4(0) {}
        SMappedStream(glitch::video::SVertexStream *stream, void *data) : m_vertexStream(stream), m_unk_4(static_cast<unsigned char *>(data)) {}
        ~SMappedStream()
        {
            if (hasData()) {
                m_vertexStream->unmap();
                m_vertexStream = 0;
                m_unk_4 = 0;
            }
        }
        void release()
        {
            if (hasData()) {
                m_vertexStream->unmap();
                m_vertexStream = 0;
                m_unk_4 = 0;
            }
        }

        bool hasData() const { return m_unk_4 != 0; }

        // reads the pointer as void *: the compiler then does not merge it with the typed reads, as in the original
        bool isMapped() const { return *reinterpret_cast<void *const *>(&m_unk_4) != 0; }

        glitch::video::SVertexStream *m_vertexStream; // +0x0
        unsigned char *m_unk_4; // +0x4, the first element
    };
    // size about 0x8 (never allocated alone), from glitch::video::SVertexStream::SMapBuffer<void>
    template<typename T0> struct SMapBuffer {
        SMapBuffer() : m_vertexStream(0), m_unk_4(0) {}
        SMapBuffer(glitch::video::SVertexStream &stream, glitch::video::E_BUFFER_MAP_ACCESS access)
        {
            void *const data = stream.map(access);
            m_vertexStream = &stream;
            m_unk_4 = static_cast<unsigned char *>(data);
        }
        SMapBuffer(const glitch::video::SVertexStream &stream, glitch::video::E_BUFFER_READ_MAP_ACCESS access)
        {
            const void *const data = stream.map(access);
            m_vertexStream = const_cast<glitch::video::SVertexStream *>(&stream);
            m_unk_4 = static_cast<unsigned char *>(const_cast<void *>(data));
        }
        ~SMapBuffer() { release(); }
        void release()
        {
            if (isMapped()) {
                m_vertexStream->unmap();
                m_vertexStream = 0;
                m_unk_4 = 0;
            }
        }
        bool hasData() const { return m_unk_4 != 0; }

        // reads the pointer as void *: the compiler then does not merge it with the typed reads, as in the original
        bool isMapped() const { return *reinterpret_cast<void *const *>(&m_unk_4) != 0; }

        typename boost::add_reference<T0>::type operator[](unsigned int index) const { const unsigned int offset = index * m_vertexStream->m_unk_E; return *reinterpret_cast<T0 *>(m_unk_4 + offset); }
        HEADER_INLINE void reset(glitch::video::SVertexStream &stream, glitch::video::E_BUFFER_MAP_ACCESS access) // 0x3ae2a8
        {
            this->release();
            this->m_vertexStream = &stream;
            this->m_unk_4 = static_cast<unsigned char *>(stream.map(access));
        }
        HEADER_INLINE void reset(const glitch::video::SVertexStream &stream, glitch::video::E_BUFFER_READ_MAP_ACCESS access) // 0x2dd620
        {
            this->release();
            this->m_vertexStream = const_cast<glitch::video::SVertexStream *>(&stream);
            this->m_unk_4 = static_cast<unsigned char *>(const_cast<void *>(stream.map(access)));
        }

        glitch::video::SVertexStream *m_vertexStream; // +0x0
        unsigned char *m_unk_4; // +0x4, the first element
    };
    void unmap() const { m_unk_0->unmap(); }
    void *map(glitch::video::E_BUFFER_MAP_ACCESS access) { return reinterpret_cast<unsigned char *>(const_cast<Vertex *>(m_unk_0->map(access))) + m_unk_4; }
    const void *map(glitch::video::E_BUFFER_READ_MAP_ACCESS access) const { return reinterpret_cast<const unsigned char *>(static_cast<const IBuffer *>(m_unk_0.get())->map(access)) + m_unk_4; }
    SVertexStream() {}
    ~SVertexStream() {}
    explicit SVertexStream(unsigned short attribute) : m_unk_4(0), m_unk_8(attribute), m_unk_A(0xff), m_unk_C(0), m_unk_E(0) {}
    HEADER_INLINE glitch::video::SVertexStream &operator=(const glitch::video::SVertexStreamData &); // 0x38b9ea
    void copyStream(const glitch::video::SVertexStream &, unsigned int, unsigned int, int); // 0x3af028

    boost::intrusive_ptr<glitch::video::IBuffer> m_unk_0; // +0x0
    int m_unk_4; // +0x4
    unsigned short m_unk_8; // +0x8
    unsigned short m_unk_A; // +0xA
    unsigned short m_unk_C; // +0xC
    unsigned short m_unk_E; // +0xE
};
}}
SIZE_IS(glitch::video::SVertexStream, 0x10); // estimated
AT(glitch::video::SVertexStream, m_unk_0, 0x0);
AT(glitch::video::SVertexStream, m_unk_C, 0xC);
