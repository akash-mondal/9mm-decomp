#include "functions.h"
#include "globals.h"

void *LuaAllocator(void *data, void *data2, unsigned long unsignedlong, unsigned long unsignedlong2)
{
    if (!unsignedlong2) {
        free(data2);
        return 0;
    }
    if (!unsignedlong) {
        return malloc(unsignedlong2);
    }
    return realloc(data2, unsignedlong2);
}
