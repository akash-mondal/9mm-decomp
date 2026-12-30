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
