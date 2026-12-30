#include "functions.h"
#include "globals.h"

int SwfAlloc(unsigned long unsignedlong, swf::MemHint memHint)
{
    GlitchAlloc(unsignedlong, static_cast<glitch::memory::E_MEMORY_HINT>(0));
}

void SwfFree(void *data)
{
    GlitchFree(data);
}
