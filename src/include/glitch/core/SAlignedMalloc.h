#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include <boost/pool/pool.hpp>

namespace glitch { namespace core {
// user allocator of the boost pools
template<unsigned char ALIGN> struct SAlignedMalloc {
    typedef std::size_t size_type;
    typedef std::ptrdiff_t difference_type;
    static char *malloc(const size_type bytes) { return static_cast<char *>(GlitchAlloc(bytes, memory::EMH_0)); }
    static void free(char *const block) { GlitchFree(block); }
};
}}

namespace glitch { namespace memory {
extern boost::pool<core::SAlignedMalloc<4> > Matrix4Pool; // 0x599038 all matrices of parameters and transformation sources
}}

// new (memory::Matrix4Pool) core::matrix4(...)
inline void *operator new(std::size_t, boost::pool<glitch::core::SAlignedMalloc<4> > &pool) { return pool.malloc(); }
