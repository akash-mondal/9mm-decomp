#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/video/IBuffer.h"

namespace glitch { namespace video { namespace detail {
// size about 0x4 (never allocated alone)
struct SProcessBufferHeapBufferAllocator {
    explicit SProcessBufferHeapBufferAllocator(const boost::intrusive_ptr<glitch::video::IBuffer> &buffer = boost::intrusive_ptr<glitch::video::IBuffer>()) : m_buffer(buffer) {} // only inlined in the original
    HEADER_INLINE const boost::intrusive_ptr<glitch::video::IBuffer> &allocate(unsigned int) const; // 0x3989ae
    HEADER_INLINE void release(const boost::intrusive_ptr<glitch::video::IBuffer> &) const; // 0x3996f6

    boost::intrusive_ptr<glitch::video::IBuffer> m_buffer; // +0x0
};
}}}
SIZE_IS(glitch::video::detail::SProcessBufferHeapBufferAllocator, 0x4); // estimated
AT(glitch::video::detail::SProcessBufferHeapBufferAllocator, m_buffer, 0x0);
