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
    HEADER_INLINE SMapBufferBase(const boost::intrusive_ptr<glitch::video::IBuffer> &, T0); // 0x117422
    SMapBufferBase(glitch::video::IBuffer *buffer, T0 access) : m_buffer(buffer) // only inlined in the original
    {
        if (m_buffer)
            m_buffer->grab();
        m_vertex = reinterpret_cast<int>(buffer->map(access));
    }
    SMapBufferBase(const glitch::video::SVertexStream &stream, T0 access) : m_buffer(stream.m_unk_0.get()) // only inlined in the original
    {
        if (m_buffer)
            m_buffer->grab();
        m_vertex = reinterpret_cast<int>(stream.m_unk_0->map(access));
    }
    SMapBufferBase(const boost::intrusive_ptr<const glitch::video::IBuffer> &buffer, T0 access) : m_buffer(const_cast<glitch::video::IBuffer *>(buffer.get()))
    {
        if (m_buffer)
            m_buffer->grab();
        m_vertex = reinterpret_cast<int>(buffer->map(access));
    }
    ~SMapBufferBase();
    HEADER_INLINE void reset(const boost::intrusive_ptr<glitch::video::IBuffer> &, T0); // 0x1173a8

    glitch::video::IBuffer *m_buffer; // +0x0
    int m_vertex; // +0x4
};
}}}
