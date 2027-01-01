// project settings of gameswf
#pragma once
#define NDEBUG 1
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>
#include <new>
#define TU_CONFIG_LINK_TO_JPEGLIB 0
#define TU_CONFIG_LINK_TO_LIBPNG 0
#define TU_CONFIG_LINK_TO_FREETYPE 1
#define TU_CONFIG_VERBOSE 0
#define TU_USES_FLOAT_AS_COORDINATE_COMPONENT 1
namespace swf { enum MemHint { MEM_HINT_0 = 0 }; }
void *operator new(size_t, swf::MemHint);
void *operator new[](size_t, swf::MemHint);
namespace gameswf {
void *malloc_internal(size_t, swf::MemHint);
void *realloc_internal(void *, size_t, size_t, swf::MemHint);
void free_internal(void *, size_t);
template<class T> void destruct(const T *p) { if (p) { p->~T(); free_internal((void *)p, 0); } }
template<class T> void destructa(const T *p, size_t n) { if (p) { for (int i = (int) n - 1; i >= 0; i--) p[i].~T(); free_internal((void *)p, 0); } }
template<class T> void destructa(const T *p) { if (p) free_internal((void *)p, 0); }	// plain data
}
#define tu_malloc(size) gameswf::malloc_internal(size, swf::MEM_HINT_0)
#define tu_realloc(p, size, old) gameswf::realloc_internal(p, size, old, swf::MEM_HINT_0)
#define tu_free(p, size) gameswf::free_internal(p, size)
