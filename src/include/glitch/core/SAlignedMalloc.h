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
    // the address of the real block is kept in front of the aligned one
    static char *malloc(const size_type bytes)
    {
        void *const block = GlitchAlloc(bytes + sizeof(void *) + ALIGN - 1, memory::EMH_0);
        char *const aligned = reinterpret_cast<char *>((reinterpret_cast<size_type>(block) + sizeof(void *) + ALIGN - 1) & ~(ALIGN - 1));
        reinterpret_cast<void **>(aligned)[-1] = block;
        return aligned;
    }
    static void free(char *const block) { GlitchFree(reinterpret_cast<void **>(block)[-1]); }
};
}}

namespace glitch { namespace memory {
extern boost::pool<core::SAlignedMalloc<4> > Matrix4Pool; // 0x599038 all matrices of parameters and transformation sources
}}

// new (memory::Matrix4Pool) core::matrix4(...)
inline void *operator new(std::size_t, boost::pool<glitch::core::SAlignedMalloc<4> > &pool) { return pool.malloc(); }
