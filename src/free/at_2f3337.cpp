#include "functions.h"
#include "globals.h"

void operator delete(void *data)
{
    GlitchFree(data);
}

void *operator new(unsigned long unsignedlong)
{
    return GlitchAlloc(unsignedlong, static_cast<glitch::memory::E_MEMORY_HINT>(0));
}
