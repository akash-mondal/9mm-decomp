#pragma once
// Allocator of every glitch container. All members were inlined in the original; they end in GlitchAlloc(size,hint) and GlitchFree(p).
#include "fwd.h"
void* GlitchAlloc(unsigned long size, glitch::memory::E_MEMORY_HINT hint);
void GlitchFree(void* p);
namespace glitch { namespace core {
template<typename T, memory::E_MEMORY_HINT HINT> struct SAllocator {
    typedef T value_type; typedef T* pointer; typedef const T* const_pointer; typedef T& reference; typedef const T& const_reference;
    typedef unsigned long size_type; typedef int difference_type;
    template<typename U> struct rebind { typedef SAllocator<U, HINT> other; };
    SAllocator() {}
    template<typename U> SAllocator(const SAllocator<U, HINT>&) {}
    pointer address(reference x) const { return &x; }
    const_pointer address(const_reference x) const { return &x; }
    pointer allocate(size_type n, const void* = 0) { return (pointer)GlitchAlloc(n * sizeof(T), HINT); }
    void deallocate(pointer p, size_type) { GlitchFree(p); }
    size_type max_size() const { return size_type(-1) / sizeof(T); }
    void construct(pointer p, const T& v) { ::new ((void*)p) T(v); }
    void destroy(pointer p) { p->~T(); }
    // as user allocator of a boost pool
    static char *malloc(size_type bytes) { return static_cast<char *>(GlitchAlloc(bytes, HINT)); }
    static void free(char *block) { GlitchFree(block); }
};
template<typename T, typename U, memory::E_MEMORY_HINT H> inline bool operator==(const SAllocator<T, H>&, const SAllocator<U, H>&) { return true; }
template<typename T, typename U, memory::E_MEMORY_HINT H> inline bool operator!=(const SAllocator<T, H>&, const SAllocator<U, H>&) { return false; }
} }
namespace glitch { namespace core {
// Same interface, other memory. Only their names are certain; the bodies were inlined into the containers.
void *allocProcessBuffer(int);
void releaseProcessBuffer(void *);
template<typename T> struct SProcessBufferAllocator {
    typedef T value_type; typedef T* pointer; typedef const T* const_pointer; typedef T& reference; typedef const T& const_reference;
    typedef unsigned long size_type; typedef int difference_type;
    template<typename U> struct rebind { typedef SProcessBufferAllocator<U> other; };
    SProcessBufferAllocator() {}
    template<typename U> SProcessBufferAllocator(const SProcessBufferAllocator<U>&) {}
    pointer allocate(size_type n, const void* = 0) { return static_cast<pointer>(allocProcessBuffer(n * sizeof(T))); }
    void deallocate(pointer p, size_type) { releaseProcessBuffer(p); }
    size_type max_size() const { return size_type(-1) / sizeof(T); }
    void construct(pointer p, const T& v) { ::new ((void*)p) T(v); }
    void destroy(pointer p) { p->~T(); }
};
template<typename T, unsigned char ALIGN> struct SAlignedAllocator {
    typedef T value_type; typedef T* pointer; typedef const T* const_pointer; typedef T& reference; typedef const T& const_reference;
    typedef unsigned long size_type; typedef int difference_type;
    template<typename U> struct rebind { typedef SAlignedAllocator<U, ALIGN> other; };
    SAlignedAllocator() {}
    template<typename U> SAlignedAllocator(const SAlignedAllocator<U, ALIGN>&) {}
    // the address of the real block stands in front of the aligned one
    pointer allocate(size_type n, const void* = 0)
    {
        void* block = GlitchAlloc(n * sizeof(T) + sizeof(void*) + ALIGN - 1, memory::EMH_0);
        void* aligned = reinterpret_cast<void*>((reinterpret_cast<unsigned long>(block) + sizeof(void*) + ALIGN - 1) & ~static_cast<unsigned long>(ALIGN - 1));
        static_cast<void**>(aligned)[-1] = block;
        return static_cast<pointer>(aligned);
    }
    void deallocate(pointer p, size_type) { GlitchFree(reinterpret_cast<void**>(p)[-1]); }
    size_type max_size() const { return size_type(-1) / sizeof(T); }
    void construct(pointer p, const T& v) { ::new ((void*)p) T(v); }
    void destroy(pointer p) { p->~T(); }
};
} }
