#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/video/IBuffer.h"

namespace glitch { namespace video { namespace detail {
// size about 0x4 (never allocated alone), from glitch::video::detail::SNewBufferAllocator<glitch::video::IVideoDriver>
template<typename T0> struct SNewBufferAllocator {
    HEADER_INLINE SNewBufferAllocator(T0 *, const boost::intrusive_ptr<glitch::video::IBuffer> &); // 0x3988b4
    HEADER_INLINE boost::intrusive_ptr<glitch::video::IBuffer> allocate(unsigned int) const; // 0x3989ec

    boost::intrusive_ptr<glitch::video::IBuffer> m_buffer; // +0x0
};
}}}
