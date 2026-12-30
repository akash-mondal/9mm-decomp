#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace video { namespace detail {
// size about 0x8 (never allocated alone), from glitch::video::detail::SMapBufferBase<glitch::video::E_BUFFER_MAP_ACCESS, (glitch::video::E_BUFFER_MAP_ACCESS)4>
template<typename T0, T0 T1> struct SMapBufferBase {
    HEADER_INLINE SMapBufferBase(const boost::intrusive_ptr<glitch::video::IBuffer> &, T0); // 0x117422
    ~SMapBufferBase();
    HEADER_INLINE void reset(const boost::intrusive_ptr<glitch::video::IBuffer> &, T0); // 0x1173a8

    glitch::video::IBuffer *m_buffer; // +0x0
    int m_vertex; // +0x4
};
}}}
