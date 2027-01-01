#pragma once
#include "std.h"

namespace gameswf {
// from gameswf (base/utility.h)
template<typename T0> FORCE_INLINE void swap(T0 *a, T0 *b)
{
    T0 temp(*a);
    *a = *b;
    *b = temp;
}
}
