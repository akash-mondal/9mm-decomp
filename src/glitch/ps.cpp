#include "functions.h"
#include "globals.h"

glitch::core::stringw *glitch::ps::PS_NEW(unsigned long unsignedlong)
{
    return GlitchAlloc(unsignedlong, static_cast<glitch::memory::E_MEMORY_HINT>(0));
}
