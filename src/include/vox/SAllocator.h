#pragma once
// Allocator of every vox container. All members were inlined in the original; they end in VoxAlloc(size,hint) and VoxFree(p).
#include "fwd.h"
void* VoxAlloc(unsigned long size, vox::VoxMemHint hint);
void VoxFree(void* p);
namespace vox {
template<typename T, VoxMemHint HINT> struct SAllocator {
    typedef T value_type; typedef T* pointer; typedef const T* const_pointer; typedef T& reference; typedef const T& const_reference;
    typedef unsigned long size_type; typedef int difference_type;
    template<typename U> struct rebind { typedef SAllocator<U, HINT> other; };
    SAllocator() {}
    SAllocator(const SAllocator&) {}
    template<typename U> SAllocator(const SAllocator<U, HINT>&) {}
    ~SAllocator() {}
    pointer address(reference x) const { return &x; }
    const_pointer address(const_reference x) const { return &x; }
    pointer allocate(size_type n, const void* = 0) { return (pointer)VoxAlloc(n * sizeof(T), HINT); }
    void deallocate(pointer p, size_type) { VoxFree(p); }
    size_type max_size() const { return size_type(-1) / sizeof(T); }
    void construct(pointer p, const T& v) { ::new ((void*)p) T(v); }
    void destroy(pointer p) { p->~T(); }
};
template<typename T, typename U, VoxMemHint H> inline bool operator==(const SAllocator<T, H>&, const SAllocator<U, H>&) { return true; }
template<typename T, typename U, VoxMemHint H> inline bool operator!=(const SAllocator<T, H>&, const SAllocator<U, H>&) { return false; }
}
