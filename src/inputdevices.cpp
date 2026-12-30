#include "game/inputdevices.h"
#include <new>
extern inputdevices *g_005141a0;
extern unsigned char *g_005141a4;
extern void *g_005146d0;
extern void fn_001b9ee8(void *);

extern "C" int __cxa_guard_acquire(unsigned char *);
extern "C" void __cxa_guard_release(unsigned char *);
extern "C" int __cxa_atexit(void (*)(void *), void *, void *);

DEFINED_IN_HEADER(inputdevices::~inputdevices() {})

inputdevices *inputdevices::inst()
{
    if (!*g_005141a4 && __cxa_guard_acquire(g_005141a4))
    {
        new (g_005141a0) inputdevices;
        __cxa_guard_release(g_005141a4);
        __cxa_atexit(fn_001b9ee8, 0, g_005146d0);
    }
    return g_005141a0;
}
