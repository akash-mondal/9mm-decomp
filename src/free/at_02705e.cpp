#include "functions.h"
#include "globals.h"
#include "glitch/IReferenceCounted.h"

int SwfAlloc(unsigned long unsignedlong, swf::MemHint memHint)
{
    GlitchAlloc(unsignedlong, static_cast<glitch::memory::E_MEMORY_HINT>(0));
}

void SwfFree(void *data)
{
    GlitchFree(data);
}

bool fs_close_func(void *data)
{
    if (!data) {
        printf("assert %s failed(%d) %s\n", "appdata", 0x6c, "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/gameswf_impl.cpp");
    }
    reinterpret_cast<glitch::IReferenceCounted *>(data)->drop();
    return 0;
}
