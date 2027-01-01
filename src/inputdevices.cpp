#include "game/inputdevices.h"
#include <new>


DEFINED_IN_HEADER(inputdevices::~inputdevices() {})

template <class T> inline void *operator new(size_t, T *p) { return p; }

inputdevices *inputdevices::inst()
{
    static inputdevices rw;
    return &rw;
}
