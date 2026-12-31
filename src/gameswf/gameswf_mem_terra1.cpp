// 9mm decompilation
#include "functions.h"

void *operator new(unsigned long size, swf::MemHint)
{
    return reinterpret_cast<void *>(SwfAlloc(size, static_cast<swf::MemHint>(0)));
}

void *operator new[](unsigned long size, swf::MemHint)
{
    return reinterpret_cast<void *>(SwfAlloc(size, static_cast<swf::MemHint>(0)));
}

namespace gameswf {

int free_internal(void *ptr, unsigned long)
{
    SwfFree(ptr);
    return 0;
}

const char *malloc_internal(unsigned long size, swf::MemHint)
{
    return reinterpret_cast<const char *>(SwfAlloc(size, static_cast<swf::MemHint>(0)));
}

}
