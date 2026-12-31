// the engine replaces the global operator new[]
#include <cstddef>
#include "functions.h"

void *operator new[](std::size_t size)
{
    return GlitchAlloc(size, static_cast<glitch::memory::E_MEMORY_HINT>(0));
}
