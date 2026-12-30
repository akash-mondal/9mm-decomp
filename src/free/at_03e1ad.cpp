#include "functions.h"
#include "globals.h"

void *VoxAlloc(unsigned long unsignedlong, vox::VoxMemHint voxMemHint)
{
    GlitchAlloc(unsignedlong, static_cast<glitch::memory::E_MEMORY_HINT>(0));
}

void *VoxAlloc(unsigned long unsignedlong)
{
    return GlitchAlloc(unsignedlong, static_cast<glitch::memory::E_MEMORY_HINT>(0));
}

void GlitchFree(void *data)
{
    free(data);
}

void *GlitchAlloc(unsigned long unsignedlong, glitch::memory::E_MEMORY_HINT e_MEMORY_HINT)
{
    void *p = malloc(unsignedlong);
    memset(p, 0, unsignedlong);
    return p;
}

int VoxAlloc(unsigned long unsignedlong, const char *text, const char *text2, int value)
{
    return GlitchAlloc(unsignedlong, static_cast<glitch::memory::E_MEMORY_HINT>(0), 0, text, value);
}

int GlitchAlloc(unsigned long unsignedlong, glitch::memory::E_MEMORY_HINT e_MEMORY_HINT, int value, const char *text, int value2)
{
    void *p = malloc(unsignedlong);
    memset(p, 0, unsignedlong);
    return reinterpret_cast<int>(p);
}
