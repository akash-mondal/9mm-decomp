#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/video/IBuffer.h"
#include "glitch/video/SVertexStream.h"

namespace glitch { namespace video { namespace detail {
// size about 0x8 (never allocated alone), from glitch::video::detail::SMapBufferBase<glitch::video::E_BUFFER_MAP_ACCESS, (glitch::video::E_BUFFER_MAP_ACCESS)4>
template<typename T0, T0 T1> struct SMapBufferBase {
    SMapBufferBase(const boost::intrusive_ptr<glitch::video::IBuffer> &buffer, T0 access) : m_buffer(buffer), m_vertex(const_cast<Vertex *>(buffer->map(access))) {} // 0x117422
    SMapBufferBase(glitch::video::IBuffer *buffer, T0 access) : m_buffer(buffer), m_vertex(const_cast<Vertex *>(buffer->map(access))) {} // only inlined in the original
    SMapBufferBase(const glitch::video::SVertexStream &stream, T0 access) : m_buffer(stream.m_unk_0), m_vertex(const_cast<Vertex *>(stream.m_unk_0->map(access))) {} // only inlined in the original
    SMapBufferBase(const boost::intrusive_ptr<const glitch::video::IBuffer> &buffer, T0 access)
        : m_buffer(const_cast<glitch::video::IBuffer *>(buffer.get())), m_vertex(const_cast<Vertex *>(buffer->map(access))) {}
    ~SMapBufferBase() // 0x117474
    {
        if (m_vertex)
            m_buffer->unmap();
    }
    void reset(const boost::intrusive_ptr<glitch::video::IBuffer> &buffer, T0 access) // 0x1173a8
    {
        if (m_buffer == buffer)
            return;
        if (m_vertex)
            m_buffer->unmap();
        if (buffer) {
            m_buffer = buffer;
            m_vertex = const_cast<Vertex *>(buffer->map(access));
        } else {
            m_buffer = 0;
            m_vertex = 0;
        }
    }

    boost::intrusive_ptr<glitch::video::IBuffer> m_buffer; // +0x0
    void *m_vertex; // +0x4, the mapped memory
};
}}}
